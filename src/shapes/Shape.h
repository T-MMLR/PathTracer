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
	class SceneNode;

	class Shape : public std::enable_shared_from_this<Shape>
	{
	public:
		Shape() = default;
		virtual ~Shape() = default;

		[[nodiscard]] virtual RayHit Intersects(SceneNode& holderNode, const Ray<Real>& ray) = 0;
		virtual std::ostream& Print(std::ostream& os, const Shape& s) const = 0;
		bool HasMaterial() const;
		size_t GetMaterialIndex() const;
		void SetMaterialIndex(size_t newMaterialIndex);

		friend std::ostream& operator<<(std::ostream& os, const Shape& s);
	protected:
		std::optional<size_t> materialIndex;
	};
} // namespace PT

#endif