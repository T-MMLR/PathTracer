#ifndef PT_SCENE_LOADER_H
#define PT_SCENE_LOADER_H

#pragma once

#include <memory> // std::shared_ptr
#include <assimp/Importer.hpp>      // C++ importer interface
#include <assimp/scene.h>           // Output data structure
#include <assimp/postprocess.h>     // Post processing flags

#include "Scene.h"
#include "SceneNode.h"

#include "check.h"

namespace PT
{
	class SceneLoader
	{
	public:
		SceneLoader() = default;
		std::shared_ptr<Scene> LoadScene(const char* path);
	private:
		std::shared_ptr<SceneNode> LoadSceneNode(const aiNode* node, std::shared_ptr<SceneNode> parent=nullptr);
	};
} // namespace PT

#endif