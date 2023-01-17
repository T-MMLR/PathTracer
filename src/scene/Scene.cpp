#include "scene/Scene.h"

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
