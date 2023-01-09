#ifndef PT_SCENE_NODE_H
#define PT_SCENE_NODE_H

#pragma once

#include <memory> // std::shared_ptr
#include <string> // std::string
#include <vector>

#include "Shape.h"

namespace PT
{
	class SceneNode
	{
	public:
		SceneNode(const std::string& name, std::shared_ptr<Shape> shape, std::shared_ptr<SceneNode> parent = nullptr, std::vector<std::shared_ptr<SceneNode>> children = {}) : name{ name }, shape{ shape }, parent{ parent }, children{ children } {};

		bool IsRootNode() const;
		bool IsLeafNode() const;
		bool HasShape() const;
		std::shared_ptr<Shape> GetShape() const;
		size_t GetNumChildren() const;
		std::shared_ptr<SceneNode> GetChild(size_t index) const;
	private:
		std::string name;
		std::shared_ptr<SceneNode> parent;
		std::vector<std::shared_ptr<SceneNode>> children;
		std::shared_ptr<Shape> shape;
		// TODO : shape
		// TODO : transform
	};
} // namespace PT

#endif