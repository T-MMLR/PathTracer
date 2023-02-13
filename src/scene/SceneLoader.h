#ifndef PT_SCENE_LOADER_H
#define PT_SCENE_LOADER_H

#pragma once

#include <memory> // std::shared_ptr
#include <assimp/Importer.hpp>      // C++ importer interface
#include <assimp/scene.h>           // Output data structure
#include <assimp/postprocess.h>     // Post processing flags

#include "scene/Scene.h"
#include "scene/SceneNode.h"
#include "TriangleMesh.h"
#include "math/matrix4.h"
#include "camera/Camera.h"
#include "shapes/Triangle.h"
#include "material/Material.h"

#include "check.h"

namespace PT
{
	class SceneNode;
	class Scene;
	class TriangleMesh;
	class Shape;

	class SceneLoader
	{
	public:
		SceneLoader() = default;
		explicit SceneLoader(RGBSpectrumConversionMethod rgbConversionMethod);
		std::shared_ptr<Scene> LoadScene(const char* path) const;
		/// <summary>
		/// Loads a mesh comprised of triangles from an aiMesh instance.
		/// This method checks that the mesh only contains triangles primitives.
		/// The face normals are computed automatically using the cross product of the edge vectors.
		/// </summary>
		/// <param name="mesh">The mesh to convert.</param>
		/// <returns>A shared_ptr to a TriangleMesh instance, containing all triangle faces.</returns>
		std::shared_ptr<TriangleMesh> LoadMesh(const aiMesh* mesh, std::shared_ptr<SceneNode> holderNode) const;
	private:
		std::shared_ptr<SceneNode> LoadSceneNode(const aiScene* assimpScene, std::shared_ptr<Scene> scene, const aiNode* node, std::shared_ptr<SceneNode> parent=nullptr) const;
		Camera LoadCamera(const aiCamera* camera, const std::shared_ptr<SceneNode>& rootNode) const;
		Material LoadMaterial(const aiMaterial* material) const;
		Matrix4x4<Real> ConvertAssimpMatrix(const aiMatrix4x4& matrix) const;
	private:
		RGBSpectrumConversionMethod rgbConversionMethod{RGBSpectrumConversionMethod::SCOTT_BURNS};
	};
} // namespace PT

#endif