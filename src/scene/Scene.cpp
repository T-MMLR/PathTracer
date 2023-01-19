#include <iostream>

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
			// TODO : add GetXYZ() to Vector4, GetXY() to Vector3
			// TODO : add GetColumn(size_t index_column) and GetRow(size_t index_row) to Matrix2x2, Matrix3x3 and Matrix4x4
			// TODO : add GetPosition() to SceneNode

			Vector4<Real> viewport_position{ ndc_x, ndc_y, 1, 1};
			// Pixel position in view/camera space
			Vector4<Real> view_position = camera.GetProjectionMatrix().Inverse() * viewport_position;
			view_position /= view_position.GetW();
			Vector3<Real> world_position = camera.GetNode()->GetGlobalTransform().Transform(Vector3<Real>{ view_position.GetX(), view_position.GetY(), view_position.GetZ() });
			Vector3<Real> camera_world_position = camera.GetNode()->GetGlobalTransform().Transform(Vector3<Real>{0});
			Vector3<Real> ray_direction = (world_position - camera_world_position).AsNormalized();
			if (x == 5 && y == 5)
			{
				std::cout << camera.GetNode()->GetGlobalTransform() << ", " << camera.GetProjectionMatrix().Inverse() << ", " << camera.GetProjectionMatrix() << ", Determinant : " << camera.GetProjectionMatrix().Determinant() << std::endl;
			}
			/*if (x % 50 == 0 && y % 50 == 0)
			{
				std::cout << world_position.GetX() << "," << world_position.GetY() << "," << world_position.GetZ() << "," << ray_direction.GetX() << "," << ray_direction.GetY() << "," << ray_direction.GetZ() << std::endl;
			}*/
			// std::cout << x << ", " << y << ", " << ray_direction << std::endl;
			Ray<Real> ray{ camera_world_position,  ray_direction };

			Vector3<Real> received_luminance{ 0 };
			if (rootNode != nullptr)
			{
				// Trace ray
				RayHit hit = RayHit::NoHit();// rootNode->TraceNode(ray);
				if (hit)
				{
					std::cout << "HIT at : " << x << ", " << y << ", Node : " << hit.HitNode->GetName() << std::endl;
					received_luminance = Vector3<Real>{ 255, 255, 255 };
				}
			}
			
			film->AddSample({ x, y }, Vector3<Real>(ray_direction * 255));
		}
	}
}



std::ostream& PT::operator<<(std::ostream& os, const Scene& m)
{
	os << "Scene : " << m.GetName() << "\n";
	if (m.HasCameras())
	{
		os << m.GetNumCameras() << " camera(s).\n";
		for (size_t i = 0; i < m.GetNumCameras(); i++)
		{
			const Camera& camera = m.GetCamera(i);
			os << " [" << i << "] Camera (" << camera.GetNode()->GetName() << ") " << camera.GetProjectionMatrix() << "\n";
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
