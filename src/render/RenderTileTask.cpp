#include "render/RenderTileTask.h"

#include "color/Spectrum.h"
#include "color/RGBUtil.h"
#include "scene/SceneNode.h"
#include "shapes/Shape.h"

using namespace PT;

TaskId RenderTileTask::nextTaskId{ 0 };

TaskId RenderTileTask::GetTaskId() const
{
	return taskId;
}

Vector3<Real> RenderTileTask::PerPixel(const RayHit& hit, PathTracing& pt, size_t pixel_x, size_t pixel_y, Real ndc_x, Real ndc_y) const
{
	switch (aov) {
	case AOV::BEAUTY:
	{
		Vector3<Real> linear_rgb_01 = XYZToLinearRGB(pt.Render(pixel_x, pixel_y, tileX, tileY, film->GetSamplesPerPixel(), scene, camera, film).ToXYZ());

		linear_rgb_01 = ACESTonemapRGBLinear01(linear_rgb_01);

		// Apply gamma correction to rendered pixel from beauty AOV
		return LinearToGammaCorrected(linear_rgb_01);
	}
	case AOV::ALBEDO:
		if (hit.HitShape->HasMaterial())
		{
			const Material& material = scene->GetMaterial(hit.HitShape->GetMaterialIndex());
			// Apply gamma correction to albedo color
			return LinearToGammaCorrected(XYZToLinearRGB(material.GetAlbedo().ToXYZ()));
		}
		else
		{
			return Vector3<Real> {static_cast<Real>((pixel_x % 6 < 3 ? 0 : 1)* (pixel_y % 6 < 3 ? 0 : 1)), 0, 0};
		}
		break;
	case AOV::SHAPE_UV:
		return Vector3<Real>{hit.UV.GetX(), hit.UV.GetY(), 0};
	case AOV::UV:
		return Film::ERROR_COLOR;
	case AOV::WS_NORMALS:
		return (hit.HitNormal + Vector3<Real>{1}) / 2;
	case AOV::WS_POSITION:
		return hit.HitPosition;
	case AOV::SHAPE_ID:
		return RandomRGBColor01(reinterpret_cast<size_t>(hit.HitShape.get()));
	case AOV::NODE_ID:
		return RandomRGBColor01(reinterpret_cast<size_t>(hit.HitNode));
	case AOV::MATERIAL_ID:
		return RandomRGBColor01(hit.HitShape->HasMaterial() ? hit.HitShape->GetMaterialIndex() : -1);
	case AOV::SCREEN_COORDINATES:
		return Vector3<Real>{(ndc_x + 1) / 2, (ndc_y + 1) / 2, 0};
	case AOV::DEPTH:
		return Vector3<Real>{Clamp(hit.tValue / camera.GetFarPlaneDistance(), static_cast<Real>(0), static_cast<Real>(1))};
	default:
		CHECK(false, "Invalid AOV value.");
	}

	return Film::ERROR_COLOR;
}

void RenderTileTask::operator()()
{
	FilmTile tile{ startX, startY, endX, endY };

	PathTracing pt{ 10, static_cast<Real>(0.1) };

	// Iterate over the tile's pixels
	for (size_t x = tile.GetStartCoordinateX(); x < tile.GetEndCoordinateX(); x++)
	{
		for (size_t y = tile.GetStartCoordinateY(); y < tile.GetEndCoordinateY(); y++)
		{
			// Conversion from pixel coordinates [0 ; width - 1] x [0 ; height - 1] to normalized [0 ; 1]² placing each sample at the center of the pixel
			Real normalized_x = (x + static_cast<Real>(0.5)) / static_cast<Real>(film->GetWidth());
			Real normalized_y = (y + static_cast<Real>(0.5)) / static_cast<Real>(film->GetHeight());
			// Conversion from normalized coordinates to NDC (Normalized Device Coordinates) [-1 ; 1]²
			Real ndc_x = normalized_x * 2 - 1;
			CHECK(ndc_x >= -1 && ndc_x <= 1, "NDC x coordinate should be in [-1 ; 1].");
			Real ndc_y = normalized_y * 2 - 1;
			CHECK(ndc_y >= -1 && ndc_y <= 1, "NDC y coordinate should be in [-1 ; 1].");


			Vector4<Real> viewport_position{ ndc_x * (camera.GetFarPlaneDistance() - camera.GetNearPlaneDistance()), ndc_y * (camera.GetFarPlaneDistance() - camera.GetNearPlaneDistance()), camera.GetFarPlaneDistance() + camera.GetNearPlaneDistance(), camera.GetFarPlaneDistance() - camera.GetNearPlaneDistance() };
			// Pixel position in view/camera space (relative to the camera's local coordinate system);
			Vector4<Real> view_position = camera.GetProjectionMatrix().Inverse() * viewport_position;
			// Perform homogenous to 3D coordinate transformation
			if (!Equals(view_position.GetW(), static_cast<Real>(0)))
			{
				view_position /= view_position.GetW();
			}
			// World position of the sampled pixel
			Vector3<Real> world_position = camera.GetNode()->GetGlobalTransform().Transform(Vector3<Real>{ view_position.GetX(), view_position.GetY(), view_position.GetZ() });
			// World position of the camera
			Vector3<Real> camera_world_position = camera.GetNode()->GetGlobalTransform().Transform(Vector3<Real>{0});
			Vector3<Real> ray_direction = (world_position - camera_world_position).AsNormalized();

			Ray<Real> ray{ camera_world_position,  ray_direction };

			Vector3<Real> received_luminance{ 0 };

			// Initial ray-casting : trace a single ray in the direction and check if it hits an object. If not, draw a transparent checker.
			if (scene->GetRootNode() != nullptr)
			{
				// Trace ray and get intersection result
				RayHit hit = scene->GetRootNode()->TraceNode(ray);
				if (hit)
				{
					received_luminance = PerPixel(hit, pt, x, y, ndc_x, ndc_y);
				}
				else
				{
					// Background when no hit : checkerboard
					received_luminance = Vector3<Real>{ ((tileX % 2) == 0) ^ ((tileY % 2) == 0) ? Vector3<Real>{static_cast<Real>(0.10)} : Vector3<Real>(static_cast<Real>(0.5)) };
				}
			}
			// Add the luminance to the tile at coordinates (x, y). The division in tiles allow each thread to have its own independent memory location for storing rendering results.
			tile.AddSampleFilmCoordinates(x, y, received_luminance);
		}
	}

	// When the whole tile is rendered, merge all pixel values with the film, this method synchronizes multithread accesses and is a source of bottleneck, that's why merging is only done at the end.
	film->AddRenderedTile(tile);
}
