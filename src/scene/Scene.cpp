#include <iostream>
#include <random>

#include "scene/Scene.h"
#include "math/ray.h"
#include "film/Film.h"

using namespace PT;

const std::string Scene::DEFAULT_SCENE_NAME = "Scene";

std::shared_ptr<SceneNode> PT::Scene::GetRootNode() const
{
	return rootNode;
}

std::string PT::Scene::GetName() const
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

void Scene::Render(size_t cameraIndex, Film* film)
{
	CHECK(film != nullptr, "film shouldn't be null.");
	const Camera& camera = GetCamera(cameraIndex);
	std::mt19937_64 mt;
	for (size_t x = 0; x < film->GetWidth(); x++)
	{
		for (size_t y = 0; y < film->GetHeight(); y++)
		{
			Real normalized_x = x / static_cast<Real>(film->GetWidth() - 1);
			Real normalized_y = y / static_cast<Real>(film->GetHeight() - 1);
			Real ndc_x = normalized_x * 2 - 1;
			CHECK(ndc_x >= -1 && ndc_x <= 1, "NDC x coordinate should be in [-1 ; 1].");
			Real ndc_y = normalized_y * 2 - 1;
			CHECK(ndc_y >= -1 && ndc_y <= 1, "NDC y coordinate should be in [-1 ; 1].");
			/*Real progress = ((x * film->GetHeight() + y) / static_cast<Real>((film->GetWidth() - 1) * (film->GetHeight() - 1))) * 100;
			// Move back at the beginning of the line
			std::cout << "\r" << progress << "%" << std::flush;*/
			// TODO : add GetColumn(size_t index_column) and GetRow(size_t index_row) to Matrix2x2, Matrix3x3 and Matrix4x4
			// TODO : add GetPosition() to SceneNode
			// TODO : add shape ID and store in scene cache

			// -1 to move forward in right-handed coordinate system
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
			/*if (x == 100 && y == 500)
			{
				std::cout << viewport_position << ", " << world_position << ", " << camera_world_position << ", " << ray_direction << std::endl;
			}*/
			/*if (x % 50 == 0 && y % 50 == 0)
			{
				std::cout << ndc_x << ", " << ndc_y << ", " << ray_direction.GetX() << ", " << ray_direction.GetY() << ", " << ray_direction.GetZ() << std::endl;
			}*/
			Ray<Real> ray{ camera_world_position,  ray_direction };

			Vector3<Real> received_luminance{ 0 };
			if (rootNode != nullptr)
			{
				// Trace ray
				RayHit hit = rootNode->TraceNode(ray);
				if (hit)
				{
					Shape *ptr = hit.HitShape.get();
					// std::cout << "HIT at : " << x << ", " << y << ", Node : " << hit.HitNode->GetName() << std::endl;
					mt.seed(reinterpret_cast<uint64_t>(ptr));
					std::uniform_real_distribution<Real> dis(0, 255);
					received_luminance = Vector3<Real>{ dis(mt), dis(mt), dis(mt) };// Vector3<Real>{ hit.UV.GetX() * 255, hit.UV.GetY() * 255, 0 };
				}
			}
			
			film->AddSample({ x, y }, /*Vector3<Real>(ray_direction * 255)*/ received_luminance);
		}
	}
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
