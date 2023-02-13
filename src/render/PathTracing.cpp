#include "render/PathTracing.h"
#include "scene/SceneLoader.h"

#include <random>


using namespace PT;


static Spectrum<Real, NUM_SPECTRAL_SAMPLES> TransparentChecker(size_t tileX, size_t tileY)
{
	return Spectrum<Real, NUM_SPECTRAL_SAMPLES>{ static_cast<Real>((tileX % 2 == 0) ^ (tileY % 2 == 0) ? 0.1 : 0.5), SpectrumUsage::ILLUMINANT };
}

PathTracing::PathTracing(size_t pathDepth) : pathDepth{ pathDepth }
{
	CHECK(pathDepth > 0, "The number of rays in a path must be at least 1.");
}

static Spectrum<Real, NUM_SPECTRAL_SAMPLES> SampleOneLight(Scene& scene, std::mt19937_64& rand)
{
	/*
	if (scene.GetNumLights() == 0)
	{
		return Spectrum<Real, NUM_SPECTRAL_SAMPLES>{0, SpectrumUsage::ILLUMINANT};
	}
	std::uniform_int_distribution dis{ 0, scene.GetNumLights() - 1};
	size_t random_light_index = dis(rand);


	return direct_light_estimate / static_cast<Real>(scene.GetNumLights());
	*/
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
					/*any_hit = true;

					// Direct lighting
					// specular is always false in EstimateDirect
					li += throughput * SampleOneLight();


					Vector3<Real> wo = -ray.GetNormalizedDirection();
					Vector3<Real> wi{ -1 };
					Real pdf;

					Spectrum<Real, NUM_SPECTRAL_SAMPLES> f = hit.Material.BRDF.Sample_f(wo, &wi, &pdf);
					if (Equals(pdf, static_cast<Real>(0)) || f.IsZero())
					{
						break;
					}
					throughput *= f * std::abs(wi.Dot(hit.HitNormal)) / pdf;

					ray = // new ray towards wi;

					// Apply russian roulette
					*/
					
				}
				else
				{
					// https://github.com/mmp/pbrt-v3/blob/aaa552a4b9cbf9dccb71450f47b268e0ed6370e2/src/integrators/path.cpp
					// Terminate path because no intersection was found
					break;
				}
			}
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
