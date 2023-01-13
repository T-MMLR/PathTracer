#ifndef PT_SCENE_H
#define PT_SCENE_H

#pragma once

#include <string> // std::string
#include <vector>

#include "SceneNode.h"

namespace PT
{
	class SceneNode;

	class Scene
	{
	public:
		Scene(const std::string& name, std::shared_ptr<SceneNode> rootNode) : name{ name }, rootNode{ rootNode } {};

		std::shared_ptr<SceneNode> GetRootNode() const;
		std::string GetName() const;

		static const std::string DEFAULT_SCENE_NAME;

		friend std::ostream& operator<<(std::ostream& os, const Scene& m);
	private:
		std::string name;
		std::shared_ptr<SceneNode> rootNode;
	};
} // namespace PT

#endif