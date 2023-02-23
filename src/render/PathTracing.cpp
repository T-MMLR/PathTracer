#include "render/PathTracing.h"

#include <random>


using namespace PT;


PathTracing::PathTracing(size_t pathDepth, Real russianRouletteThreshold) : pathDepth{ pathDepth }, russianRouletteThreshold{russianRouletteThreshold}
{
	CHECK(pathDepth > 0, "The number of rays in a path must be at least 1.");
	CHECK(russianRouletteThreshold >= 0 && russianRouletteThreshold <= 1, "The russian roulette threshold should be within [0 ; 1].");
}

/**
 * \brief Multiple importance sampling power heuristic. See Veach 19997.
 * \param nf Number of samples for function f.
 * \param fPdf PDF of function f.
 * \param ng Number of samples for function g.
 * \param gPdf PDF for function g.
 * \return A weight factor.
 */
static Real PowerHeuristic(size_t nf, Real fPdf, size_t ng, Real gPdf) {
	Real f = nf * fPdf;
	Real g = ng * gPdf;
	return (f * f) / (f * f + g * g);
}

/**
 * \brief Sample the light's surface, and return the emitted light at the sampled position.
 * \param hit The surface element.
 * \param scene The scene.
 * \param light The light source. Must have a shape with an emissive material.
 * \param sample A 2D [0 ; 1]² sample.
 * \param outSampledPointPDF Returned value of the PDF of the sampled position on the surface.
 * \param outSurfaceLightIncomingDirection Returned value of the normalized vector from surface element point to light source sampled position (omega_i)
 * \param outSampledPositionOnLight Returned value of the sampled position on the light source.
 * \return The emitted light at the sampled position on the light source.
 */
static Spectrum<Real, NUM_SPECTRAL_SAMPLES> SampleLi(RayHit& hit, Scene& scene, SceneNode *light, Vector2<Real> sample, _Out_ Real* outSampledPointPDF, _Out_ Vector3<Real>* outSurfaceLightIncomingDirection, _Out_ RayHit* outSampledPositionOnLight, std::mt19937_64&)
{
	//SampleLi does not take occlusion into account, this is handled outside of this function, which is why we need to return the sampled point on the surface of the light
	*outSampledPositionOnLight = light->GetShape()->Sample(hit, sample, outSampledPointPDF);

	if (Equals(*outSampledPointPDF, static_cast<Real>(0)) || Equals((outSampledPositionOnLight->HitPosition - hit.HitPosition).SqrLength(), static_cast<Real>(0))) {
		*outSampledPointPDF = 0;
		return Spectrum<Real, NUM_SPECTRAL_SAMPLES>{static_cast<Real>(0), SpectrumUsage::ILLUMINANT};
	}

	// omega_i : incoming direction from the point on the surface being shaded to the position on the surface of the light
	*outSurfaceLightIncomingDirection = (outSampledPositionOnLight->HitPosition - hit.HitPosition).AsNormalized();

	constexpr bool two_sided = true;
	return (two_sided || hit.HitNormal.Dot(-*outSurfaceLightIncomingDirection) > 0) ? scene.GetMaterial(light->GetShape()->GetMaterialIndex()).GetEmissive() : Spectrum<Real, NUM_SPECTRAL_SAMPLES>{0, SpectrumUsage::ILLUMINANT};
}

/**
 * \brief Estimate direct lighting irradiance from a light source on a surface element.
 * \param hit The surface element.
 * \param rayDirection The direction of the outgoing ray that hit the surface element.
 * \param scene The scene.
 * \param light The light source. Must have a shape with an emissive material.
 * \param rand A pseudo-random number generator engine.
 * \return The irradiance.
 */
static Spectrum<Real, NUM_SPECTRAL_SAMPLES> EstimateDirectLight(RayHit& hit, const Vector3<Real>& rayDirection, Scene& scene, SceneNode *light, std::mt19937_64& rand)
{
	CHECK(light->HasShape(), "The randomly selected light doesn't have a Shape.");
	CHECK(light->GetShape()->HasMaterial(), "The randomly selected light's shape doesn't have a material.");
	Material& light_material = scene.GetMaterial(light->GetShape()->GetMaterialIndex());
	CHECK(light_material.HasEmissive(), "The randomly selected light's material is not emissive.");
	Material& surface_material = scene.GetMaterial(hit.HitShape->GetMaterialIndex());

	std::uniform_real_distribution<Real> dis{ static_cast<Real>(0), static_cast<Real>(1) };

	Spectrum<Real, NUM_SPECTRAL_SAMPLES> direct{ 0, SpectrumUsage::ILLUMINANT };

	// Generate random 2D sample, for sampling a position on the light
	Vector2<Real> sample{ dis(rand), dis(rand) };

	// Source wo : https://github.com/mmp/pbrt-v3/blob/aaa552a4b9cbf9dccb71450f47b268e0ed6370e2/src/shapes/triangle.cpp#L341
	Vector3<Real> wo = -rayDirection;

	// Sample light

	Real light_pdf{ 0 };
	Real brdf_pdf{ 0 };
	Vector3<Real> sampled_wi{ 0 };
	RayHit sampled_position_light_surface = RayHit::NoHit();
	// light_pdf = PDF of the sampled incoming direction, from light source to surface
	Spectrum<Real, NUM_SPECTRAL_SAMPLES> incoming_at_surface = SampleLi(hit, scene, light, sample, &light_pdf, &sampled_wi, &sampled_position_light_surface, rand);

	if (light_pdf > 0 && !incoming_at_surface.IsZero())
	{
		Spectrum<Real, NUM_SPECTRAL_SAMPLES> refl = surface_material.f(hit, wo, sampled_wi, MaterialFlags::DIFFUSE_REFL) * std::max(static_cast<Real>(0), sampled_wi.Dot(hit.HitNormal));
		brdf_pdf = surface_material.PDF(hit, wo, sampled_wi, MaterialFlags::DIFFUSE_REFL);

		if (!refl.IsZero())
		{
			Ray shadow_ray = hit.RayTo(sampled_position_light_surface);
			RayHit shadow_occlusion = scene.TraceScene(shadow_ray);
			if (shadow_occlusion.HasHit() && shadow_occlusion.HitNode != light)
			{
				incoming_at_surface = Spectrum<Real, NUM_SPECTRAL_SAMPLES>{ static_cast<Real>(0), SpectrumUsage::ILLUMINANT };
			}

			if (!incoming_at_surface.IsZero())
			{
				Real weight = PowerHeuristic(1, light_pdf, 1, brdf_pdf);
				direct += refl * incoming_at_surface * weight / light_pdf;
			}
		}
	}

	// Sample BRDF

	// Sampled incoming direction, from the surface normal towards the exterior
	Vector3<Real> brdf_sampled_wi{ 0 };
	bool sampled_specular{ false };
	sample = Vector2<Real>{ dis(rand), dis(rand) };
	// TODO : check if abs is needed
	Spectrum<Real, NUM_SPECTRAL_SAMPLES> refl = surface_material.Sample_f(hit, wo, sample, &brdf_sampled_wi, &brdf_pdf, &sampled_specular, MaterialFlags::DIFFUSE_REFL)/* * std::abs(brdf_sampled_wi.Dot(wo))*/;
	refl *= std::max(static_cast<Real>(0), brdf_sampled_wi.Dot(hit.HitNormal));
	
	incoming_at_surface = Spectrum<Real, NUM_SPECTRAL_SAMPLES>{ static_cast<Real>(0), SpectrumUsage::ILLUMINANT };
	if (!refl.IsZero() && brdf_pdf > 0)
	{
		Real weight{ 1 };
		if (!sampled_specular) {
			// Get the PDF of the incoming direction from the light to the surface
			light_pdf = light->GetShape()->PDF(hit, brdf_sampled_wi);
			if (Equals(light_pdf, static_cast<Real>(0)))
			{
				return direct;
			}
			weight = PowerHeuristic(1, brdf_pdf, 1, light_pdf);
		}

		Ray towards_light = hit.RayTowards(brdf_sampled_wi);
		RayHit shadow_occlusion = scene.TraceScene(towards_light);

		if (shadow_occlusion.HasHit())
		{
			if (shadow_occlusion.HitShape == hit.HitShape)
			{
				// Add emitted light
				constexpr bool two_sided = true;
				incoming_at_surface = (two_sided || shadow_occlusion.HitNormal.Dot(-brdf_sampled_wi) > 0) ? light_material.GetEmissive() : Spectrum<Real, NUM_SPECTRAL_SAMPLES>{ 0, SpectrumUsage::ILLUMINANT };
			}
		}
		else
		{
			// Add Le from infinite area lights
		}


		if (!incoming_at_surface.IsZero())
		{
			direct += refl * incoming_at_surface * weight / brdf_pdf;
		}
	}
	return direct;
}

/**
 * \brief Samples the irradiance coming from one light source.
 * \param hit The surface element.
 * \param rayDirection The direction of the outgoing ray that hit the surface element.
 * \param scene The scene.
 * \param rand A pseudo-random number generator engine.
 * \return The irradiance.
 */
static Spectrum<Real, NUM_SPECTRAL_SAMPLES> SampleOneLight(RayHit& hit, const Vector3<Real>& rayDirection, Scene& scene, std::mt19937_64& rand)
{
	if (scene.GetNumLights() == 0)
	{
		std::cout << "Warning : tried to sample lights in a scene that doesn't contain any light." << std::endl;
		return Spectrum<Real, NUM_SPECTRAL_SAMPLES>{0, SpectrumUsage::ILLUMINANT};
	}
	// Uniformly select one random light
	// Alternatively, use a probability distribution to select lights with larger areas and/or power
	std::uniform_int_distribution<size_t> dis{ 0, scene.GetNumLights() - 1};
	size_t random_light_index = dis(rand);
	// The PDF is 1/n for the light that got selected
	Real pdf_selected_light = static_cast<Real>(1) / static_cast<Real>(scene.GetNumLights());
	SceneNode* light = scene.GetLight(random_light_index);

	return EstimateDirectLight(hit, rayDirection, scene, light, rand) / pdf_selected_light;
}


Spectrum<Real, NUM_SPECTRAL_SAMPLES> PathTracing::Render(size_t pixelX, size_t pixelY, size_t, size_t, size_t samples, Scene *scene, Camera& camera, Film *film)
{
	static std::mt19937_64 rand;

	std::uniform_real_distribution<Real> dis{ static_cast<Real>(0), static_cast<Real>(1) };

	Spectrum<Real, NUM_SPECTRAL_SAMPLES> accumulated_li{ 0, SpectrumUsage::ILLUMINANT };
	bool any_hit = false;
	for (size_t sample = 0; sample < samples; sample++)
	{
		// Offset pixel sample (jittering)

		// TODO : enable
		Real pixel_x_offset = pixelX + dis(rand);
		Real pixel_y_offset = pixelY + dis(rand);


		Real normalized_x = pixel_x_offset / static_cast<Real>(film->GetWidth());
		Real normalized_y = pixel_y_offset / static_cast<Real>(film->GetHeight());
		Real ndc_x = normalized_x * 2 - 1;
		CHECK(ndc_x >= -1 && ndc_x <= 1, "NDC x coordinate should be in [-1 ; 1].");
		Real ndc_y = normalized_y * 2 - 1;
		CHECK(ndc_y >= -1 && ndc_y <= 1, "NDC y coordinate should be in [-1 ; 1].");

		Vector4<Real> viewport_position{ ndc_x * (camera.GetFarPlaneDistance() - camera.GetNearPlaneDistance()), ndc_y * (camera.GetFarPlaneDistance() - camera.GetNearPlaneDistance()), camera.GetFarPlaneDistance() + camera.GetNearPlaneDistance(), camera.GetFarPlaneDistance() - camera.GetNearPlaneDistance() };
		// Pixel position in view/camera space
		Vector4<Real> view_position = camera.GetProjectionMatrix().Inverse() * viewport_position;
		if (!Equals(view_position.GetW(), static_cast<Real>(0)))
		{
			view_position /= view_position.GetW();
		}
		Vector3<Real> world_position = camera.GetNode()->GetGlobalTransform().Transform(Vector3<Real>{ view_position.GetX(), view_position.GetY(), view_position.GetZ() });
		Vector3<Real> camera_world_position = camera.GetNode()->GetGlobalTransform().Transform(Vector3<Real>{0});
		Vector3<Real> ray_direction = (world_position - camera_world_position).AsNormalized();


		// Initial ray
		Ray<Real> ray{ camera_world_position,  ray_direction };

		if (scene->GetRootNode() != nullptr)
		{
			Spectrum<Real, NUM_SPECTRAL_SAMPLES> li{ 0, SpectrumUsage::ILLUMINANT };
			// Path throughput weight, product of BRDF reflectance values (times cos theta) for each bound (vertex) in the path so far
			Spectrum<Real, NUM_SPECTRAL_SAMPLES> throughput{ 1, SpectrumUsage::ILLUMINANT };

			bool sampled_specular{ false };
			for (size_t path_vertex = 0; path_vertex < pathDepth; path_vertex++)
			{
				RayHit hit = scene->GetRootNode()->TraceNode(ray);
				if (hit)
				{
					any_hit = true;

					// If first ray or specular bounce, add the emitted light at the surface
					// If it is a specular bounce, because a dirac delta distribution is used, a reflectance of 0 was returned. We must manually add the emission at the object.
					if (path_vertex == 0 || sampled_specular)
					{
						constexpr bool two_sided = true;
						Spectrum<Real, NUM_SPECTRAL_SAMPLES> light_emitted_at_surface = ((two_sided || hit.HitNormal.Dot(-ray.GetNormalizedDirection()) > 0) && hit.HitShape->HasMaterial() && scene->GetMaterial(hit.HitShape->GetMaterialIndex()).HasEmissive()) ? scene->GetMaterial(hit.HitShape->GetMaterialIndex()).GetEmissive() : Spectrum<Real, NUM_SPECTRAL_SAMPLES>{0, SpectrumUsage::ILLUMINANT};
						li += throughput * light_emitted_at_surface;
					}

					// Direct lighting (only for BRDFs of the surface material that are not specular)
					// specular is always false in EstimateDirect, we don't account for specular materials
					li += throughput * SampleOneLight(hit, ray.GetNormalizedDirection(), *scene, rand);

					Vector3<Real> wo = -ray.GetNormalizedDirection();

					// wo (omega outgoing) is the direction going from the surface intersection point towards the previous vertex (vertex 0 being the camera)
					Vector3<Real> wi{ -1 };
					Real pdf{ 0 };

					// Random sample 2D position [0 ; 1]²
					Vector2<Real> sample_position{ dis(rand), dis(rand) };
					// Sample the BRDF using this 2D sample position : we get a random incoming direction (wi), the reflectance of BRDF(wi, wo) and the associated PDF
					Spectrum<Real, NUM_SPECTRAL_SAMPLES> surface_refl = scene->GetMaterial(hit.HitShape->GetMaterialIndex()).Sample_f(hit, wo, sample_position, &wi, &pdf, &sampled_specular, MaterialFlags::ALL);

					// Empirically found threshold for PDF
					if (pdf < static_cast<Real>(0.1) || surface_refl.IsZero())
					{
						break;
					}
					CHECK(wi.IsNormalized(), "Sampled incoming direction (omega i) should be normalized.");
					// THIS CAUSES THE SPECKLES
					throughput *= surface_refl * std::abs(/*static_cast<Real>(0), */wi.Dot(hit.HitNormal)) / pdf;

					// New ray towards wi
					ray = hit.RayTowards(wi); 

					// Apply russian roulette for all paths longer than 4 vertices
					if (throughput.MaxValue() < russianRouletteThreshold && path_vertex > 3)
					{
						// Compute termination probability
						Real q = std::max(static_cast<Real>(0.05), 1 - throughput.MaxValue());
						if (dis(rand) < q)
						{
							break;
						}
						// If the path is not terminated weigh it by 1 - termination probability
						throughput /= 1 - q;
					}
				}
				else
				{
					// Terminate path because no intersection was found
					break;
				}
			}
			accumulated_li += li;
		}
		else
		{
			break;
		}
	}

	return accumulated_li / static_cast<Real>(samples);
}
