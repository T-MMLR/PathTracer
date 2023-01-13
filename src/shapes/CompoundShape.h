#ifndef PT_TRIANGLE_H
#define PT_TRIANGLE_H

#pragma once

#include <vector>

#include "ray.h"

#include "shapes/Shape.h"

namespace PT
{
	class CompoundShape : public Shape
	{
	public:
		CompoundShape(std::vector<Shape> shapes) : shapes{ std::move(shapes) } {};

		~CompoundShape() override = default;

		bool Intersects(const Ray<Real>& ray) override;
	private:
		std::vector<Shape> shapes;
	};
} // namespace PT

#endif