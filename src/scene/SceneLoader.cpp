#define NOMINMAX
#include <windows.h>
#include <assimp/Importer.hpp>      // C++ importer interface
#include <assimp/scene.h>           // Output data structure
#include <assimp/postprocess.h>     // Post processing flags

#include <vector>

#include "scene/SceneLoader.h"
#include "shapes/Triangle.h"

using namespace PT;

std::shared_ptr<Scene> PT::SceneLoader::LoadScene(const char* path) const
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

    std::shared_ptr<SceneNode> root_node = LoadSceneNode(assimp_scene, assimp_scene->mRootNode);

    std::vector<Camera> cameras{};
    if (!assimp_scene->HasCameras() || root_node == nullptr)
    {
        // TODO : generate default camera
    }
    else
    {
        
        for (unsigned int i = 0; i < assimp_scene->mNumCameras; i++)
        {
            aiCamera *camera = assimp_scene->mCameras[i];
            cameras.push_back(LoadCamera(camera, root_node));
        }
    }

    if (root_node != nullptr)
    {
        root_node->UpdateGlobalTransformDownwards();
    }

    std::shared_ptr<Scene> scene = std::make_shared<Scene>(name, root_node, cameras);
	return scene;
}

std::shared_ptr<SceneNode> PT::SceneLoader::LoadSceneNode(const aiScene* scene, const aiNode* node, std::shared_ptr<SceneNode> parent) const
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

    std::shared_ptr<SceneNode> scene_node = std::make_shared<SceneNode>(name, nullptr, ConvertAssimpMatrix(node->mTransformation), parent);

    std::shared_ptr<Shape> shape = nullptr;

    if (node->mNumMeshes > 0)
    {
        std::vector<std::shared_ptr<Shape>> meshes{};
        meshes.resize(node->mNumMeshes);
        for (unsigned int i = 0; i < node->mNumMeshes; i++)
        {
            const unsigned int mesh_index = node->mMeshes[i];
            CHECK(mesh_index < scene->mNumMeshes, "Invalid mesh index.");
            const aiMesh* const mesh = scene->mMeshes[mesh_index];
            meshes[i] = LoadMesh(mesh);
        }

        shape = std::make_shared<CompoundShape>(meshes);
    }
    
    scene_node->shape = shape;

    std::vector<std::shared_ptr<SceneNode>> children{};
    children.resize(node->mNumChildren);
    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        children[i] = LoadSceneNode(scene, node->mChildren[i], scene_node);
    }

    scene_node->children = children;

    return scene_node;
}

Camera SceneLoader::LoadCamera(const aiCamera* camera, const std::shared_ptr<SceneNode>& rootNode) const
{
    std::string camera_node_name = camera->mName.C_Str();
    std::shared_ptr<SceneNode> camera_node = rootNode->FindNodeByName(camera_node_name);
    CHECK(camera_node != nullptr, "Missing node in scene graph corresponding to camera name.");
    aiMatrix4x4 camera_matrix;
    // This is an additional matrix that specifies a look-at transformation
    camera->GetCameraMatrix(camera_matrix);
    Matrix4x4<Real> camera_matrix_converted = ConvertAssimpMatrix(camera_matrix);
    camera_node->localTransform *= camera_matrix_converted;
    return Camera{ camera_node, Matrix4x4<Real>::CreatePerspectiveMatrix(0.1f, 1000.0f, 90.0f) };
}

Matrix4x4<Real> SceneLoader::ConvertAssimpMatrix(const aiMatrix4x4& matrix) const
{
    return Matrix4x4<Real>{
        {matrix.a1, matrix.b1, matrix.c1, matrix.d1}, // First column
        {matrix.a2, matrix.b2, matrix.c2, matrix.d2}, // Second column
        {matrix.a3, matrix.b3, matrix.c3, matrix.d3}, // Third column
        {matrix.a4, matrix.b4, matrix.c4, matrix.d4}, // Fourth column
    };
}

std::shared_ptr<CompoundShape> SceneLoader::LoadMesh(const aiMesh* mesh) const
{
    CHECK((mesh->mPrimitiveTypes & aiPrimitiveType::aiPrimitiveType_TRIANGLE) != 0, "The mesh should only contain triangle primitives.");
    std::vector<std::shared_ptr<Shape>> triangles{};
    triangles.resize(mesh->mNumFaces);
    for (unsigned int i = 0; i < mesh->mNumFaces; i++)
    {
        aiFace face = mesh->mFaces[i];
        CHECK(face.mNumIndices == 3, "The face should be a triangle.");
        unsigned int index0 = face.mIndices[0];
        CHECK(index0 < mesh->mNumVertices, "The vertex index for vertex 0 should be < mNumVertices.");
        unsigned int index1 = face.mIndices[1];
        CHECK(index1 < mesh->mNumVertices, "The vertex index for vertex 1 should be < mNumVertices.");
        unsigned int index2 = face.mIndices[2];
        CHECK(index2 < mesh->mNumVertices, "The vertex index for vertex 2 should be < mNumVertices.");

        aiVector3D vertex0 = mesh->mVertices[index0];
        aiVector3D vertex1 = mesh->mVertices[index1];
        aiVector3D vertex2 = mesh->mVertices[index2];

        // Computes normal from cross product of edge vectors
        triangles[i] = std::make_shared<Triangle>(Vector3<Real>{vertex0.x, vertex0.y, vertex0.z}, Vector3<Real>{vertex1.x, vertex1.y, vertex1.z}, Vector3<Real>{vertex2.x, vertex2.y, vertex2.z});
    }
    return std::make_shared<CompoundShape>(triangles);
}
