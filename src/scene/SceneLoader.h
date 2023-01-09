#ifndef PT_SCENE_LOADER_H
#define PT_SCENE_LOADER_H

#pragma once

#include <memory> // std::shared_ptr
#include <Scene.h>

#include "check.h"

namespace PT
{
	class SceneLoader
	{
	public:
		SceneLoader() = default;
		std::shared_ptr<Scene> LoadScene(const char* path);
	};
} // namespace PT

#endif