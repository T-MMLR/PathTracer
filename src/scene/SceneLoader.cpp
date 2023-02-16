#define NOMINMAX
#include <windows.h>
#include <assimp/Importer.hpp>      // C++ importer interface
#include <assimp/scene.h>           // Output data structure
#include <assimp/postprocess.h>     // Post processing flags

#include <vector>

#include "scene/SceneLoader.h"
#include "scene/SceneNode.h"
#include "shapes/Triangle.h"

using namespace PT;

SceneLoader::SceneLoader(RGBSpectrumConversionMethod rgbConversionMethod) : rgbConversionMethod{rgbConversionMethod} {}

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
        aiProcess_SortByPType |
        // Mesh vertices are in counter-clockwise order by default, they need to be changed to clockwise.
		aiProcess_FlipWindingOrder);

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

    std::shared_ptr<Scene> scene = std::make_shared<Scene>(name);

    std::shared_ptr<SceneNode> root_node = LoadSceneNode(assimp_scene, scene, assimp_scene->mRootNode);

    if (root_node != nullptr)
    {
        root_node->UpdateGlobalTransformDownwards();
    }

    scene->rootNode = root_node;

    std::vector<Camera> cameras{};
    if (!assimp_scene->HasCameras() || root_node == nullptr)
    {
        // TODO : check if the identity matrix is the correct orientation for a camera facing world forward (-Z)
        OutputDebugString("Warning : no camera found in the file, creating a default one.");
        std::shared_ptr<SceneNode> default_camera_node = std::make_shared<SceneNode>("DEFAULT CAMERA NODE", nullptr, scene.get(), Matrix4x4<Real>::Identity(), root_node);
        root_node->children.push_back(default_camera_node);
        cameras.emplace_back(default_camera_node, Camera::DEFAULT_NEAR_PLANE_DISTANCE, Camera::DEFAULT_FAR_PLANE_DISTANCE, Camera::DEFAULT_HORIZONTAL_FOV, 1.0f);
    }
    else
    {
        
        for (unsigned int i = 0; i < assimp_scene->mNumCameras; i++)
        {
            aiCamera *camera = assimp_scene->mCameras[i];
            cameras.push_back(LoadCamera(camera, root_node));
        }
    }

    scene->cameras = cameras;

    std::vector<Material> materials{};
    if (!assimp_scene->HasMaterials())
    {
        OutputDebugString("Warning : no materials found in the file, creating a default one.");
        materials.push_back(Material{ "DefaultMaterial", Spectrum<Real, NUM_SPECTRAL_SAMPLES>::FromLinearRGB01(Vector3<Real>{1, 0, 1}, SpectrumUsage::REFLECTANCE, rgbConversionMethod) });
    }
    else
    {
        for (unsigned int i = 0; i < assimp_scene->mNumMaterials; i++)
        {
            aiMaterial *material = assimp_scene->mMaterials[i];
            materials.push_back(LoadMaterial(material));
        }
    }

    scene->materials = materials;

    std::vector<SceneNode*> lights = scene->rootNode->GetAllNodesMatching([](const SceneNode& currentNode)
        {
            return currentNode.HasShape() && currentNode.GetShape()->HasMaterial() && currentNode.GetScene()->GetMaterial(currentNode.GetShape()->GetMaterialIndex()).HasEmissive();
        });
    scene->lights = lights;

	return scene;
}

#ifdef _DEBUG
/*
static std::ostream& operator<<(std::ostream& os, const aiMatrix4x4& m)
{
    os << "aiMatrix4x4(" << m.a1 << ", " << m.a2 << ", " << m.a3 << ", " << m.a4 << ", " << m.b1 << ", " << m.b2 << ", " << m.b3 << ", " << m.b4 << ", " << m.c1 << ", " << m.c2 << ", " << m.c3 << ", " << m.c4 << ", " << m.d1 << ", " << m.d2 << ", " << m.d3 << ", " << m.d4 << ")";
    return os;
}
*/
#endif

std::shared_ptr<SceneNode> PT::SceneLoader::LoadSceneNode(const aiScene* assimpScene, std::shared_ptr<Scene> scene, const aiNode* node, std::shared_ptr<SceneNode> parent) const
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

    Matrix4x4<Real> matrix = ConvertAssimpMatrix(node->mTransformation);
    std::shared_ptr<SceneNode> scene_node = std::make_shared<SceneNode>(name, nullptr, scene.get(), matrix, parent);

    std::shared_ptr<Shape> shape = nullptr;

    if (node->mNumMeshes > 0)
    {
        std::vector<std::shared_ptr<Shape>> meshes{};
        meshes.resize(node->mNumMeshes);
        for (unsigned int i = 0; i < node->mNumMeshes; i++)
        {
            const unsigned int mesh_index = node->mMeshes[i];
            CHECK(mesh_index < assimpScene->mNumMeshes, "Invalid mesh index.");
            const aiMesh* const mesh = assimpScene->mMeshes[mesh_index];
            meshes[i] = LoadMesh(mesh, scene_node);
        }

        if (node->mNumMeshes == 1)
        {
            shape = meshes[0];
        }
        else
        {
			shape = std::make_shared<CompoundShape>(scene_node.get(), meshes);
        }
    }
    
    scene_node->shape = shape;

    std::vector<std::shared_ptr<SceneNode>> children{};
    children.resize(node->mNumChildren);
    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        children[i] = LoadSceneNode(assimpScene, scene, node->mChildren[i], scene_node);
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
    // The FOV from Assimp is half the FOV
    return Camera{ camera_node, camera->mClipPlaneNear, camera->mClipPlaneFar, RadToDeg(camera->mHorizontalFOV * 2), 1.0f };
}


Material SceneLoader::LoadMaterial(const aiMaterial* material) const
{
    aiString name;
    std::string material_name = Material::DEFAULT_MATERIAL_NAME;
    if (material->Get(AI_MATKEY_NAME, name) == AI_SUCCESS)
    {
		material_name = name.C_Str();
    }


    aiColor3D albedo;
	Spectrum<Real, NUM_SPECTRAL_SAMPLES> material_albedo{0, SpectrumUsage::REFLECTANCE};
    if (material->Get(AI_MATKEY_COLOR_DIFFUSE, albedo) == AI_SUCCESS)
    {
        Vector3<Real> linearRGB01{ albedo.r, albedo.g, albedo.b };
        CHECK(linearRGB01.GetX() >= 0 && linearRGB01.GetX() <= 1, "The R component of the loaded colors is not within [0 ; 1].");
        CHECK(linearRGB01.GetY() >= 0 && linearRGB01.GetY() <= 1, "The G component of the loaded colors is not within [0 ; 1].");
        CHECK(linearRGB01.GetZ() >= 0 && linearRGB01.GetZ() <= 1, "The B component of the loaded colors is not within [0 ; 1].");

        Vector3<Real> xyz = LinearRGBToXYZ(linearRGB01);
        material_albedo = Spectrum<Real, NUM_SPECTRAL_SAMPLES>::FromLinearRGB01(linearRGB01, SpectrumUsage::REFLECTANCE, rgbConversionMethod);
    }

    aiColor3D emissive;
    std::optional<Spectrum<Real, NUM_SPECTRAL_SAMPLES>> material_emissive{ std::nullopt };
    if (material->Get(AI_MATKEY_COLOR_EMISSIVE, emissive) == AI_SUCCESS)
    {
        Vector3<Real> linearRGB01_emissive{ emissive.r, emissive.g, emissive.b };
        if (!linearRGB01_emissive.IsZero())
        {
	        // The material is a light
            material_emissive = Spectrum<Real, NUM_SPECTRAL_SAMPLES>::FromLinearRGB01(linearRGB01_emissive, SpectrumUsage::ILLUMINANT, rgbConversionMethod);
        }
    }

    return Material{ material_name, material_albedo, material_emissive };
}

/**
 * \brief Converts a 4x4 Assimp matrix to a Matrix4x4<Real>.
 * \param matrix The Assimp matrix, passed as a const reference.
 * \return A Matrix4x4<Real> containing the same values as the Assimp matrix.
 */
Matrix4x4<Real> SceneLoader::ConvertAssimpMatrix(const aiMatrix4x4& matrix) const
{
    /*
     * Assimp stores the matrix elements in a row-major order.
     *
     * The aN member variables (with N being either 0, 1, 2 or 3) represent the first row.
     * bN is the second row.
     * cN is the third row.
     * dN is the fourth row.
     *
     * The basis vectors i, j and k are stored in the first rows
     */
    return Matrix4x4<Real>{
        {matrix.a1, matrix.b1, matrix.c1, matrix.d1}, // First column
        {matrix.a2, matrix.b2, matrix.c2, matrix.d2}, // Second column
        {matrix.a3, matrix.b3, matrix.c3, matrix.d3}, // Third column
        {matrix.a4, matrix.b4, matrix.c4, matrix.d4}, // Fourth column
    };
}

std::shared_ptr<CompoundShape> SceneLoader::LoadMesh(const aiMesh* mesh, std::shared_ptr<SceneNode> holderNode) const
{
    CHECK((mesh->mPrimitiveTypes & aiPrimitiveType::aiPrimitiveType_TRIANGLE) != 0, "The mesh should only contain triangle primitives.");
    std::vector<std::shared_ptr<Shape>> triangles{};
    triangles.resize(mesh->mNumFaces);
    for (unsigned int i = 0; i < mesh->mNumFaces; i++)
    {
        aiFace face = mesh->mFaces[i];
        // Assimp loads vertices in counter-clockwise order by default, but the import flag aiProcess_FlipWindingOrder ensures they are in clockwise order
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
        aiVector3D normal0 = mesh->mNormals[index0];
        aiVector3D normal1 = mesh->mNormals[index1];
        aiVector3D normal2 = mesh->mNormals[index2];

        // Computes normal from cross product of edge vectors
        triangles[i] = std::make_shared<Triangle>(mesh->mMaterialIndex, holderNode.get(), Vector3<Real>{vertex0.x, vertex0.y, vertex0.z}, Vector3<Real>{vertex1.x, vertex1.y, vertex1.z}, Vector3<Real>{vertex2.x, vertex2.y, vertex2.z},
            Vector3<Real>{normal0.x, normal0.y, normal0.z}.AsNormalized(), Vector3<Real>{normal1.x, normal1.y, normal1.z}.AsNormalized(), Vector3<Real>{normal2.x, normal2.y, normal2.z}.AsNormalized());
    }
    return std::make_shared<CompoundShape>(mesh->mMaterialIndex, holderNode.get(), triangles);
}