#ifndef PT_SCENE_LOADER_H
#define PT_SCENE_LOADER_H

#pragma once

#include <memory> // std::shared_ptr
#include <assimp/Importer.hpp>      // C++ importer interface
#include <assimp/scene.h>           // Output data structure
#include <assimp/postprocess.h>     // Post processing flags

#include "scene/Scene.h"
#include "scene/SceneNode.h"
#include "shapes/CompoundShape.h"

#include "check.h"

namespace PT
{
	class SceneNode;
	class Scene;

	class SceneLoader
	{
	public:
		SceneLoader() = default;
		std::shared_ptr<Scene> LoadScene(const char* path);
		CompoundShape LoadMesh(const aiMesh* mesh);
	private:
		std::shared_ptr<SceneNode> LoadSceneNode(const aiScene* scene, const aiNode* node, std::shared_ptr<SceneNode> parent=nullptr);
	};
} // namespace PT

#endif