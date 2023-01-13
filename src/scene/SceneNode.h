#ifndef PT_SCENE_NODE_H
#define PT_SCENE_NODE_H

#pragma once

#include <memory> // std::shared_ptr
#include <string> // std::string
#include <vector>

#include "Shape.h"
#include "PathTracer.h"
#include "SceneLoader.h"

namespace PT
{
	class SceneNode
	{
	public:
		SceneNode(const std::string& name, std::shared_ptr<Shape> shape, std::shared_ptr<SceneNode> parent = nullptr, std::vector<std::shared_ptr<SceneNode>> children = {}) : name{ name }, shape{ shape }, parent{ parent }, children{ children } {};

		bool IsRootNode() const;
		bool IsLeafNode() const;
		bool HasShape() const;
		std::string GetName() const;
		std::shared_ptr<Shape> GetShape() const;
		size_t GetNumChildren() const;
		std::shared_ptr<SceneNode> GetChild(size_t index) const;
		const Vector3<Real>& GetTranslation() const;
		Real GetUniformScale() const;

		static const std::string DEFAULT_NODE_NAME;

		friend class SceneLoader;

		friend std::ostream& operator<<(std::ostream& os, const SceneNode& m);
	private:
		std::string name;
		std::shared_ptr<SceneNode> parent;
		std::vector<std::shared_ptr<SceneNode>> children;
		std::shared_ptr<Shape> shape;

		Vector3<Real> translation{0, 0, 0};
		Real uniformScale {1};
		// TODO : add rotation
		// TODO : transform matrix
	};
} // namespace PT

#endif