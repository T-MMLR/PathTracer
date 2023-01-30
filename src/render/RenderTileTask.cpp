#include "render/RenderTileTask.h"

using namespace PT;

TaskId RenderTileTask::nextTaskId{ 0 };

TaskId RenderTileTask::GetTaskId() const
{
	return taskId;
}

Vector3<Real> RenderTileTask::PerPixel(const RayHit& hit, size_t pixel_x, size_t pixel_y, Real ndc_x, Real ndc_y) const
{
	switch (aov) {
	case AOV::BEAUTY:
		return Film::ERROR_COLOR;
	case AOV::SHAPE_UV:
		return Vector3<Real>{Clamp(hit.UV.GetX() * 255, static_cast<Real>(0), static_cast<Real>(255)), Clamp(hit.UV.GetY() * 255, static_cast<Real>(0), static_cast<Real>(255)), 0};
	case AOV::UV:
		return Film::ERROR_COLOR;
	case AOV::WS_NORMALS:
		return (((hit.HitNormal + Vector3<Real>{1}) / 2) * 255).Clamp(0, 255);
	case AOV::WS_POSITION: 
		return hit.HitPosition;
	case AOV::SHAPE_ID:
		return Film::ERROR_COLOR;
	case AOV::NODE_ID:
		return Film::ERROR_COLOR;
	case AOV::SCREEN_COORDINATES:
		return Vector3<Real>{Clamp(((ndc_x + 1) / 2) * 255, static_cast<Real>(0), static_cast<Real>(255)), Clamp(((ndc_y + 1) / 2) * 255, static_cast<Real>(0), static_cast<Real>(255)), 0};
	case AOV::DEPTH:
		return Vector3<Real>{Clamp(hit.tValue / camera.GetFarPlaneDistance(), static_cast<Real>(0), static_cast<Real>(1))};
	}

	return Film::ERROR_COLOR;
}

void RenderTileTask::operator()()
{
	FilmTile tile{ startX, startY, endX, endY};
	for (size_t subframe_index = 0; subframe_index < film->GetSamplesPerPixel(); subframe_index++)
	{
		// Iterate over the tile's pixels
		for (size_t x = tile.GetStartCoordinateX(); x < tile.GetEndCoordinateX(); x++)
		{
			for (size_t y = tile.GetStartCoordinateY(); y < tile.GetEndCoordinateY(); y++)
			{
				Real offsets[]{ -0.25f, 0.25f, -0.15f, 0.15f };
				Real normalized_x = (x + 0.5f + offsets[subframe_index % 4]) / static_cast<Real>(film->GetWidth());
				Real normalized_y = (y + 0.5f + offsets[(subframe_index + 1) % 4]) / static_cast<Real>(film->GetHeight());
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

				Ray<Real> ray{ camera_world_position,  ray_direction };

				Vector3<Real> received_luminance{ 0 };
				if (scene->GetRootNode() != nullptr)
				{
					// Trace ray
					RayHit hit = scene->GetRootNode()->TraceNode(ray);
					if (hit)
					{
						/*Shape* ptr = hit.HitShape.get();
						mt.seed(reinterpret_cast<uint64_t>(ptr));
						std::uniform_real_distribution<Real> dis(0, 255);
						// Screen coordinates : Vector3<Real>{ normalized_x * 255, normalized_y * 255, 0 };
						// Random color per shape :*/
						received_luminance = PerPixel(hit, x, y, ndc_x, ndc_y); // ((hit.HitNormal + Vector3<Real>{1}) / 2) * 255; // Vector3<Real>{ dis(mt), dis(mt), dis(mt) };// ((hit.HitNormal + Vector3<Real>{1}) / 2) * 255; // Vector3<Real>{ hit.UV.GetX() * 255, hit.UV.GetY() * 255, 0 };
					}
					else
					{
						// Background when no hit : checkerboard
						received_luminance = Vector3<Real>{ (tileX % 2 == 0) ^ (tileY % 2 == 0) ? Vector3<Real>{30} : Vector3<Real>(127) };
					}
				}
				tile.AddSampleFilmCoordinates(x, y, received_luminance);
			}
		}
	}
	film->AddRenderedTile(tile);
}
