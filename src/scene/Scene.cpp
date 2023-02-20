#include <iostream>
#include <random>
#include <ranges>
#include <execution>
#include <vector>

#include "scene/Scene.h"

#include "scene/SceneNode.h"
#include "math/ray.h"
#include "film/Film.h"

using namespace PT;

const std::string Scene::DEFAULT_SCENE_NAME = "Scene";

std::shared_ptr<SceneNode> PT::Scene::GetRootNode() const
{
	return rootNode;
}

const std::string& PT::Scene::GetName() const
{
	return name;
}

size_t Scene::GetNumCameras() const
{
	return cameras.size();
}

Camera& Scene::GetCamera(size_t index)
{
	CHECK(index < cameras.size(), "The camera index should be < cameras.size().");
	return cameras[index];
}

const Camera& Scene::GetCamera(size_t index) const
{
	CHECK(index < cameras.size(), "The camera index should be < cameras.size().");
	return cameras[index];
}

size_t Scene::GetMainCameraIndex() const
{
	return mainCameraIndex;
}

bool Scene::HasCameras() const
{
	return !cameras.empty();
}

bool Scene::HasMaterials() const
{
	return !materials.empty();
}

size_t Scene::GetNumMaterials() const
{
	return materials.size();
}

Material& Scene::GetMaterial(size_t index)
{
	CHECK(index < materials.size(), "The material index should be < materials.size().");
	return materials[index];
}

const Material& Scene::GetMaterial(size_t index) const
{
	CHECK(index < materials.size(), "The material index should be < materials.size().");
	return materials[index];
}

bool Scene::HasLights() const
{
	return !lights.empty();
}

size_t Scene::GetNumLights() const
{
	return lights.size();
}

SceneNode* Scene::GetLight(size_t index)
{
	CHECK(index < lights.size(), "The light index should be < lights.size().");
	return lights[index];
}

const SceneNode* Scene::GetLight(size_t index) const
{
	CHECK(index < lights.size(), "The light index should be < lights.size().");
	return lights[index];
}

void Scene::Render(size_t cameraIndex, Film* film, AOV aov)
{
	CHECK(film != nullptr, "film shouldn't be null.");
	CHECK(aov != AOV::AOV_NUM, "Invalid AOV, AOV_NUM is the number of AOVs in the AOV enum.");
	const Camera& camera = GetCamera(cameraIndex);

	size_t num_tiles_x = film->GetNumTilesX();
	size_t num_tiles_y = film->GetNumTilesY();

#define PARALLEL 1
#if PARALLEL
	std::vector<size_t> tile_indices_x{};
	tile_indices_x.resize(num_tiles_x);
	std::vector<size_t> tile_indices_y{};
	tile_indices_y.resize(num_tiles_y);
	std::iota(std::begin(tile_indices_x), std::end(tile_indices_x), 0);
	std::iota(std::begin(tile_indices_y), std::end(tile_indices_y), 0);

	// std::for_each with parallel execution policy blocks until all threads are finished
	std::for_each(std::execution::par, std::begin(tile_indices_x), std::end(tile_indices_x), [&](size_t tile_x)
		{
#else
	// Equivalent to :
	for (size_t tile_x = 0; tile_x < num_tiles_x; tile_x++)
	{
#endif
		const size_t tile_end_x = std::min((tile_x + 1) * Film::TILE_SIZE, film->GetWidth());

#if PARALLEL
		std::for_each(std::execution::par, std::begin(tile_indices_y), std::end(tile_indices_y), [&](size_t tile_y)
			{
#else
		// Equivalent to :
		for (size_t tile_y = 0; tile_y < num_tiles_y; tile_y++)
		{
#endif
			// std::mt19937_64 mt;
			const size_t tile_end_y = std::min((tile_y + 1) * Film::TILE_SIZE, film->GetHeight());

			// TODO : https://github.com/TheCherno/RayTracing/issues/6
				
			for (size_t subframe_index = 0; subframe_index < film->GetSamplesPerPixel(); subframe_index++)
			{
				FilmTile tile{ tile_x * Film::TILE_SIZE, tile_y * Film::TILE_SIZE,  tile_end_x, tile_end_y};

				// Iterate over the tile's pixels
				for (size_t x = tile.GetStartCoordinateX(); x < tile.GetEndCoordinateX(); x++)
				{
					for (size_t y = tile.GetStartCoordinateY(); y < tile.GetEndCoordinateY(); y++)
					{
						Real offsets[]{-0.25f, 0.25f, -0.15f, 0.15f};
						Real normalized_x = (x + 0.5f + offsets[subframe_index % 4]) / static_cast<Real>(film->GetWidth());
						Real normalized_y = (y + 0.5f + offsets[(subframe_index + 1) % 4]) / static_cast<Real>(film->GetHeight());
						Real ndc_x = normalized_x * 2 - 1;
						CHECK(ndc_x >= -1 && ndc_x <= 1, "NDC x coordinate should be in [-1 ; 1].");
						Real ndc_y = normalized_y * 2 - 1;
						CHECK(ndc_y >= -1 && ndc_y <= 1, "NDC y coordinate should be in [-1 ; 1].");
						// TODO : add GetColumn(size_t index_column) and GetRow(size_t index_row) to Matrix2x2, Matrix3x3 and Matrix4x4
						// TODO : add GetPosition() to SceneNode
						// TODO : add shape ID and store in scene cache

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
						if (rootNode != nullptr)
						{
							// Trace ray
							RayHit hit = rootNode->TraceNode(ray);
							if (hit)
							{
								/*Shape* ptr = hit.HitShape.get();
								mt.seed(reinterpret_cast<uint64_t>(ptr));
								std::uniform_real_distribution<Real> dis(0, 255);
								// Screen coordinates : Vector3<Real>{ normalized_x * 255, normalized_y * 255, 0 };
								// Random color per shape :*/
								received_luminance = ((hit.HitNormal + Vector3<Real>{1}) / 2) * 255; // Vector3<Real>{ dis(mt), dis(mt), dis(mt) };// ((hit.HitNormal + Vector3<Real>{1}) / 2) * 255; // Vector3<Real>{ hit.UV.GetX() * 255, hit.UV.GetY() * 255, 0 };
							}
							else
							{
								// Background when no hit : checkerboard
								received_luminance = Vector3<Real>{ ((tile_x % 2) == 0) ^ ((tile_y % 2) == 0) ? Vector3<Real>{30} : Vector3<Real>(127) };
							}
						}
						tile.AddSampleFilmCoordinates(x, y, received_luminance);
					}
				}
				film->AddRenderedTile(tile);
			}
#if PARALLEL
		});
		});
#else
		}
	}
#endif
}



std::ostream& PT::operator<<(std::ostream& os, Scene& m)
{
	os << "Scene : " << m.GetName() << "\n";
	if (m.HasCameras())
	{
		os << m.GetNumCameras() << " camera(s).\n";
		for (size_t i = 0; i < m.GetNumCameras(); i++)
		{
			Camera& camera = m.GetCamera(i);
			os << " [" << i << "] " << camera << "\n";
		}
	}
	else
	{
		os << "No cameras.\n";
	}

	if (m.HasMaterials())
	{
		os << m.GetNumMaterials() << " material(s).\n";
		for (size_t i = 0; i < m.GetNumMaterials(); i++)
		{
			os << " [" << i << "] " << m.GetMaterial(i) << "\n";
		}
	}
	else
	{
		os << "No materials.\n";
	}

	if (m.HasLights())
	{
		os << m.GetNumLights() << " lights(s).\n";
		for (size_t i = 0; i < m.GetNumLights(); i++)
		{
			os << " [" << i << "] " << m.GetLight(i)->GetName() << "\n";
		}
	}
	else
	{
		os << "No lights.\n";
	}

	if (m.GetRootNode() != nullptr)
	{
		os << *m.GetRootNode() << "\n";
	}
	else
	{
		os << "No root node.\n";
	}
	return os;
}

RayHit Scene::TraceScene(const Ray<Real>& ray) const
{
	std::shared_ptr<SceneNode> root_node = this->GetRootNode();
	if (root_node != nullptr)
	{
		return root_node->TraceNode(ray);
	}
	else
	{
		return RayHit::NoHit();
	}
}
