#ifndef PT_SCENE_NODE_H
#define PT_SCENE_NODE_H

#pragma once

#include <memory> // std::shared_ptr
#include <string> // std::string
#include <vector>
#include <utility> // std::move
#include <functional> // std::function

#include "PathTracer.h"
#include "math/matrix4.h"
#include "scene/Scene.h"
#include "shapes/Shape.h"
#include "math/ray.h"

namespace PT
{
	class Shape;

	enum class NodeType
	{
		SHAPE = 1,
		LIGHT = 2,
		CAMERA = 4,
		NONE,
	};

	class SceneNode : public std::enable_shared_from_this<SceneNode>
	{
	public:
		SceneNode(std::string name, std::shared_ptr<Shape> shape, Scene *scene, Matrix4x4<Real> localTransform = Matrix4x4<Real>::Identity(), std::shared_ptr<SceneNode> parent = nullptr, std::vector<std::shared_ptr<SceneNode>> children = {});

		SceneNode* GetFirstNodeMatching(std::function<bool(const SceneNode&)> predicate);
		std::vector<SceneNode*> GetAllNodesMatching(std::function<bool(const SceneNode&)> predicate);
		bool IsRootNode() const;
		bool IsLeafNode() const;
		bool HasShape() const;
		Scene* GetScene() const;
		[[nodiscard]] const std::string& GetName() const;
		[[nodiscard]] std::shared_ptr<SceneNode> FindNodeByName(const std::string& nodeName);
		[[nodiscard]] std::shared_ptr<Shape> GetShape() const;
		size_t GetNumChildren() const;
		[[nodiscard]] std::shared_ptr<SceneNode> GetChild(size_t index) const;
		[[nodiscard]] Matrix4x4<Real> GetLocalTransform() const;
		[[nodiscard]] Matrix4x4<Real> GetGlobalTransform() const;
		RayHit TraceNode(const Ray<Real>& ray);
		void UpdateGlobalTransformDownwards();

		static const std::string DEFAULT_NODE_NAME;

		friend class SceneLoader;
		friend std::ostream& operator<<(std::ostream& os, const SceneNode& m);
	private:
		std::string name;
		std::shared_ptr<SceneNode> parent;
		Scene* scene;
		std::vector<std::shared_ptr<SceneNode>> children;
		std::shared_ptr<Shape> shape;
		Matrix4x4<Real> localTransform;
		Matrix4x4<Real> globalTransform;
	};
} // namespace PT

#endif