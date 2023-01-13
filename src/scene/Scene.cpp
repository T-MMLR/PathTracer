#include "Scene.h"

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

std::ostream& PT::operator<<(std::ostream& os, const Scene& m)
{
	os << "Scene : " << m.GetName() << "\n";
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
