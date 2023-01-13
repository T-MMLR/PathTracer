#define NOMINMAX
#include <windows.h>
#include <assimp/Importer.hpp>      // C++ importer interface
#include <assimp/scene.h>           // Output data structure
#include <assimp/postprocess.h>     // Post processing flags

#include <vector>

#include "SceneLoader.h"

using namespace PT;

std::shared_ptr<Scene> PT::SceneLoader::LoadScene(const char* path)
{
    Assimp::Importer importer;
    // And have it read the given file with some example postprocessing
    // Usually - if speed is not the most important aspect for you - you'll 
    // propably to request more postprocessing than we do in this example.
    const aiScene* assimp_scene = importer.ReadFile(path,
        aiProcess_CalcTangentSpace |
        aiProcess_Triangulate |
        aiProcess_JoinIdenticalVertices |
        aiProcess_SortByPType);

    // If the import failed, report it
    if (!assimp_scene)
    {
        OutputDebugString(importer.GetErrorString());
        return nullptr;
    }

    std::string name = Scene::DEFAULT_SCENE_NAME;
    if (assimp_scene->mRootNode != nullptr)
    {
        const aiString& root_node_name = assimp_scene->mRootNode->mName;
        if (root_node_name.length > 0)
        {
            name = root_node_name.C_Str();
        }
    }

    std::shared_ptr<Scene> scene = std::make_shared<Scene>(name, LoadSceneNode(assimp_scene, assimp_scene->mRootNode));
	return scene;
}

std::shared_ptr<SceneNode> PT::SceneLoader::LoadSceneNode(const aiScene* scene, const aiNode* node, std::shared_ptr<SceneNode> parent)
{
    if (node == nullptr)
    {
        return nullptr;
    }

    std::string name = SceneNode::DEFAULT_NODE_NAME;
    if (node->mName.length > 0)
    {
        name = node->mName.C_Str();
    }


    std::shared_ptr<SceneNode> scene_node = std::make_shared<SceneNode>(name, nullptr, parent);

    std::shared_ptr<Shape> shape = nullptr;
    if (node->mNumMeshes > 0)
    {
        std::vector<Shape> meshes{};
        meshes.resize(node->mNumMeshes);
        for (unsigned int i = 0; i < node->mNumMeshes; i++)
        {
            unsigned int mesh_index = node->mMeshes[i];
            CHECK(mesh_index < scene->mNumMeshes, "Invalid mesh index.");
            aiMesh* mesh = scene->mMeshes[mesh_index];
            meshes[i] = std::move(LoadMesh(mesh));
        }

        shape = std::make_shared<CompoundShape>(meshes);
    }
    

    std::vector<std::shared_ptr<SceneNode>> children{};
    children.resize(node->mNumChildren);
    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        children[i] = LoadSceneNode(scene, node->mChildren[i], scene_node);
    }

    scene_node->children = children;

    return scene_node;
}

CompoundShape SceneLoader::LoadMesh(const aiMesh* mesh)
{
    for (unsigned int i = 0; i < mesh->mNumFaces; i++)
    {
        aiFace face = mesh->mFaces[i];
        CHECK(face.mNumIndices == 3, "The face should be a triangle.");
    }
    return CompoundShape{ {} };
}
