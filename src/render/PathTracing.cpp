#include "render/PathTracing.h"
#include "scene/SceneLoader.h"

#include <random>


using namespace PT;


static Spectrum<Real, NUM_SPECTRAL_SAMPLES> TransparentChecker(size_t tileX, size_t tileY)
{
	return Spectrum<Real, NUM_SPECTRAL_SAMPLES>{ static_cast<Real>((tileX % 2 == 0) ^ (tileY % 2 == 0) ? 0.1 : 0.5), SpectrumUsage::ILLUMINANT };
}

PathTracing::PathTracing(size_t pathDepth, Real russianRouletteThreshold) : pathDepth{ pathDepth }, russianRouletteThreshold{russianRouletteThreshold}
{
	CHECK(pathDepth > 0, "The number of rays in a path must be at least 1.");
	CHECK(russianRouletteThreshold >= 0 && russianRouletteThreshold <= 1, "The russian roulette threshold should be within [0 ; 1].");
}

static Real BalanceHeuristic(int nf, Real fPdf, int ng, Real gPdf) {
	return (nf * fPdf) / (nf * fPdf + ng * gPdf);
}

static Real PowerHeuristic(int nf, Real fPdf, int ng, Real gPdf) {
	Real f = nf * fPdf, g = ng * gPdf;
	return (f * f) / (f * f + g * g);
}

static Spectrum<Real, NUM_SPECTRAL_SAMPLES> SampleLi(RayHit& hit, Scene& scene, SceneNode* light, Vector2<Real> sample, _Out_ Real* outSampledPointPDF, _Out_ Vector3<Real>* outSurfaceLightIncomingDirection, _Out_ RayHit* outSampledPositionOnLight, std::mt19937_64& rand)
{
	*outSampledPositionOnLight = hit.HitShape->Sample(hit, sample, outSampledPointPDF);

	if (Equals(*outSampledPointPDF, static_cast<Real>(0)) || Equals((outSampledPositionOnLight->HitPosition - hit.HitPosition).SqrLength(), static_cast<Real>(0))) {
		*outSampledPointPDF = 0;
		return Spectrum<Real, NUM_SPECTRAL_SAMPLES>{static_cast<Real>(0), SpectrumUsage::ILLUMINANT};
	}

	// omega_i
	*outSurfaceLightIncomingDirection = (outSampledPositionOnLight->HitPosition - hit.HitPosition).AsNormalized();
	// TODO :  https://github.com/mmp/pbrt-v3/blob/aaa552a4b9cbf9dccb71450f47b268e0ed6370e2/src/lights/diffuse.cpp#L79

	/*
	 *
	 * Spectrum L(const Interaction &intr, const Vector3f &w) const {
        return (twoSided || Dot(intr.n, w) > 0) ? Lemit : Spectrum(0.f);
    }
	 *
	 */
	constexpr bool two_sided = false;
	return (two_sided || hit.HitNormal.Dot(-*outSurfaceLightIncomingDirection) > 0) ? scene.GetMaterial(hit.HitShape->GetMaterialIndex()).GetEmissive() : Spectrum<Real, NUM_SPECTRAL_SAMPLES>{0, SpectrumUsage::ILLUMINANT};
}

static Spectrum<Real, NUM_SPECTRAL_SAMPLES> EstimateDirectLight(RayHit& hit, const Vector3<Real>& rayDirection, Scene& scene, SceneNode *light, std::mt19937_64& rand)
{
	CHECK(light->HasShape(), "The randomly selected light doesn't have a Shape.");
	CHECK(light->GetShape()->HasMaterial(), "The randomly selected light's shape doesn't have a material.");
	Material& material = scene.GetMaterial(light->GetShape()->GetMaterialIndex());
	CHECK(material.HasEmissive(), "The randomly selected light's material is not emissive.");

	std::uniform_real_distribution<Real> dis{ static_cast<Real>(0), static_cast<Real>(1) };

	Spectrum<Real, NUM_SPECTRAL_SAMPLES> direct{ 0, SpectrumUsage::ILLUMINANT };

	// Generate random 2D sample, for smapling a position on the light
	Vector2<Real> sample{ dis(rand), dis(rand) };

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
		BRDF surface_brdf = material.GetBRDF();
		
		Spectrum<Real, NUM_SPECTRAL_SAMPLES> refl = surface_brdf.f(wo, sampled_wi) * std::abs(sampled_wi.Dot(hit.HitNormal));
		brdf_pdf = material.PDF(wo, sampled_wi);

		if (!refl.IsZero())
		{
			Ray shadow_ray = hit.RayTo(sampled_position_light_surface);
			RayHit shadow_occlusion = scene.TraceScene(shadow_ray);
			if (shadow_occlusion.HasHit())
			{
				incoming_at_surface = Spectrum<Real, NUM_SPECTRAL_SAMPLES>{ static_cast<Real>(0), SpectrumUsage::ILLUMINANT };
			}

			if (!incoming_at_surface.IsZero())
			{
				Real weight = PowerHeuristic(1, light_pdf, 1, brdf_pdf);
				// TODO : compute weight using power heuristic for light sample https://github.com/mmp/pbrt-v3/blob/aaa552a4b9cbf9dccb71450f47b268e0ed6370e2/src/core/integrator.cpp#L159
				direct += refl * incoming_at_surface * weight / light_pdf;
			}
		}
	}

	// Sample BRDF
	BRDF surface_brdf = material.GetBRDF();
	Vector3<Real> brdf_sampled_wi{ 0 };
	bool sampled_specular{ false };
	Spectrum<Real, NUM_SPECTRAL_SAMPLES> refl = material.Sample_f(wo, &brdf_sampled_wi, &brdf_pdf, &sampled_specular) * std::abs(sampled_wi.Dot(wo));
	refl *= std::abs(brdf_sampled_wi.Dot(hit.HitNormal));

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
			// TODO : compute weight using power heuristic for BRDF sample https://github.com/mmp/pbrt-v3/blob/aaa552a4b9cbf9dccb71450f47b268e0ed6370e2/src/core/integrator.cpp#L193
			weight = PowerHeuristic(1, brdf_pdf, 1, light_pdf);
		}

		Ray towards_light = hit.RayTowards(brdf_sampled_wi);
		RayHit shadow_occlusion = scene.TraceScene(towards_light);

		if (shadow_occlusion.HasHit())
		{
			if (shadow_occlusion.HitShape == hit.HitShape)
			{
				constexpr bool two_sided = false;
				incoming_at_surface = (two_sided || shadow_occlusion.HitNormal.Dot(-brdf_sampled_wi) > 0) ? material.GetEmissive() : Spectrum<Real, NUM_SPECTRAL_SAMPLES>{ 0, SpectrumUsage::ILLUMINANT };
			}
		}
		else
		{
			// Add Le from infinite area lights
		}

		if (!incoming_at_surface.IsZero())
		{
			direct += refl * incoming_at_surface  * weight / brdf_pdf;
		}
	}
	return direct;
}

static Spectrum<Real, NUM_SPECTRAL_SAMPLES> SampleOneLight(Scene& scene, std::mt19937_64& rand)
{
	if (scene.GetNumLights() == 0)
	{
		return Spectrum<Real, NUM_SPECTRAL_SAMPLES>{0, SpectrumUsage::ILLUMINANT};
	}
	// Uniformly select one random light
	// Alternatively, use a probability distribution to select lights with larger areas and/or power
	std::uniform_int_distribution dis{ 0, scene.GetNumLights() - 1};
	size_t random_light_index = dis(rand);
	// The PDF is 1/n for the light that got selected
	Real pdf_selected_light = static_cast<Real>(1) / static_cast<Real>(scene.GetNumLights());
	SceneNode* light = scene.GetLight(random_light_index);
	

	return EstimateDirectLight(scene, light, rand) / pdf_selected_light;
}


// TODO : call that, and then convert to RGB, apply exposure, then tonemap and apply gamma correction (https://blog.demofox.org/2020/06/06/casual-shadertoy-path-tracing-2-image-improvement-and-glossy-reflections/)
Spectrum<Real, NUM_SPECTRAL_SAMPLES> PathTracing::Render(size_t pixelX, size_t pixelY, size_t tileX, size_t tileY, size_t samples, Scene *scene, Camera& camera, Film *film)
{
	static std::mt19937_64 rand;

	std::uniform_real_distribution<Real> dis{ static_cast<Real>(0), static_cast<Real>(1) };

	Spectrum<Real, NUM_SPECTRAL_SAMPLES> accumulated_li{ 0, SpectrumUsage::ILLUMINANT };
	bool any_hit = false;
	for (size_t sample = 0; sample < samples; sample++)
	{
		// Offset pixel sample (jittering)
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
			Spectrum<Real, NUM_SPECTRAL_SAMPLES> throughput{ 1, SpectrumUsage::REFLECTANCE };
			for (size_t path_vertex = 0; path_vertex < pathDepth; path_vertex++)
			{
				RayHit hit = scene->GetRootNode()->TraceNode(ray);
				if (hit)
				{
					any_hit = true;

					// Direct lighting
					// specular is always false in EstimateDirect
					li += throughput * SampleOneLight(*scene, rand);


					Vector3<Real> wo = -ray.GetNormalizedDirection();
					Vector3<Real> wi{ -1 };
					Real pdf{ 0 };

					Spectrum<Real, NUM_SPECTRAL_SAMPLES> f = scene->GetMaterial(hit.HitShape->GetMaterialIndex()).Sample_f(wo, &wi, &pdf);
					if (Equals(pdf, static_cast<Real>(0)) || f.IsZero())
					{
						break;
					}
					throughput *= f * std::abs(wi.Dot(hit.HitNormal)) / pdf;

					// New ray towards wi
					ray = hit.RayTowards(wi); 

					// Apply russian roulette
					if (throughput.MaxValue() < russianRouletteThreshold && path_vertex > 3)
					{
						Real q = std::max(static_cast<Real>(0.05), 1 - throughput.MaxValue());
						if (dis(rand) < q) break;
						throughput /= 1 - q;
					}
					
				}
				else
				{
					// https://github.com/mmp/pbrt-v3/blob/aaa552a4b9cbf9dccb71450f47b268e0ed6370e2/src/integrators/path.cpp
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

	if (!any_hit)
	{
		return TransparentChecker(tileX, tileY);
	}

	return accumulated_li / static_cast<Real>(samples);
}
