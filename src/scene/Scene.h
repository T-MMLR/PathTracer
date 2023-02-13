#ifndef PT_SCENE_H
#define PT_SCENE_H

#pragma once

#include <string> // std::string
#include <utility>
#include <vector>

#include "scene/SceneNode.h"
#include "camera/Camera.h"
#include "film/Film.h"
#include "film/AOV.h"
#include "material/Material.h"

namespace PT
{
	class SceneNode;
	class SceneLoader;

	class Scene
	{
	public:
		Scene(std::string name, std::shared_ptr<SceneNode> rootNode, std::vector<Camera> cameras, size_t mainCameraIndex, std::vector<Material> materials) : name{std::move(name)}, rootNode{std::move(rootNode)}, cameras{
			std::move(cameras)
		}, mainCameraIndex{ mainCameraIndex }, materials{std::move(materials)}
		{
			CHECK(this->cameras.empty() || mainCameraIndex < this->cameras.size(), "The main camera index should be < cameras.size() if cameras is not empty.");
		}

		Scene(std::string name) : name{ std::move(name) }, rootNode{ nullptr }, cameras{}, mainCameraIndex{ 0 }, materials{ }
		{}

		[[nodiscard]] std::shared_ptr<SceneNode> GetRootNode() const;
		[[nodiscard]] const std::string& GetName() const;
		size_t GetNumCameras() const;
		Camera& GetCamera(size_t index);
		const Camera& GetCamera(size_t index) const;
		size_t GetMainCameraIndex() const;
		bool HasCameras() const;
		bool HasMaterials() const;
		size_t GetNumMaterials() const;
		Material& GetMaterial(size_t index);
		const Material& GetMaterial(size_t index) const;
		bool HasLights() const;
		size_t GetNumLights() const;
		SceneNode* GetLight(size_t index);
		const SceneNode* GetLight(size_t index) const;
		[[deprecated]]
		void Render(size_t cameraIndex, Film* film, AOV aov = AOV::BEAUTY);
		RayHit TraceScene(const Ray<Real>& ray) const;

		static const std::string DEFAULT_SCENE_NAME;

		friend class SceneLoader;
		friend std::ostream& operator<<(std::ostream& os, Scene& m);
	private:
		std::string name;
		std::shared_ptr<SceneNode> rootNode;
		std::vector<Camera> cameras;
		size_t mainCameraIndex;
		std::vector<Material> materials;
		std::vector<SceneNode*> lights;
	};
} // namespace PT

#endif