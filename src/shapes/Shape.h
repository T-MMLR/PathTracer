#ifndef PT_SHAPE_H
#define PT_SHAPE_H

#pragma once

#include <iostream>
#include <memory>
#include <optional>

#include "PathTracer.h"
#include "ray.h"

namespace PT
{
	// Forward declaration of SceneNode, to avoid recursive header inclusions
	class SceneNode;

	/**
	 * \brief Abstract class for all classes representing a visual shape in the scene, held by a scene node.
	 *
	 * Can contain geometry, meaning that the Intersects method must be overriden.
	 * Can contain a material index (referring to a Material instance in the Scene), as a std::optional.
	 */
	class Shape : public std::enable_shared_from_this<Shape>
	{
	public:
		explicit Shape(const std::optional<size_t>& materialIndex, SceneNode* holderNode);

		explicit Shape(SceneNode* holderNode);

		virtual ~Shape() = default;

		[[nodiscard]] virtual RayHit Intersects(const Ray<Real>& ray) = 0;
		virtual std::ostream& Print(std::ostream& os) const = 0;
		bool HasMaterial() const;
		size_t GetMaterialIndex() const;
		void SetMaterialIndex(size_t newMaterialIndex);

		friend std::ostream& operator<<(std::ostream& os, const Shape& s);
	protected:
		std::optional<size_t> materialIndex;
		SceneNode *const holderNode;
	};
} // namespace PT

#endif