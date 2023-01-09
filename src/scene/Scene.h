#ifndef PT_SCENE_H
#define PT_SCENE_H

#pragma once

#include <string> // std::string
#include <vector>

#include "SceneNode.h"

namespace PT
{
	class Scene
	{
	public:
		Scene() = default;
	private:
		std::string name;
		SceneNode rootNode;
	};
} // namespace PT

#endif