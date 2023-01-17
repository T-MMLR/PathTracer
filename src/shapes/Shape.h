#ifndef PT_SHAPE_H
#define PT_SHAPE_H

#pragma once

#include <iostream>

#include "PathTracer.h"
#include "ray.h"

namespace PT
{
	class SceneNode;

	class Shape
	{
	public:
		Shape() = default;
		virtual ~Shape() = default;

		[[nodiscard]] virtual RayHit Intersects(const SceneNode& holderNode, const Ray<Real>& ray) const = 0;
		virtual std::ostream& Print(std::ostream& os, const Shape& s) const = 0;

		friend std::ostream& operator<<(std::ostream& os, const Shape& s);
	};
} // namespace PT

#endif