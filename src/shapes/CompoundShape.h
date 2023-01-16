#ifndef PT_COMPOUND_SHAPE_H
#define PT_COMPOUND_SHAPE_H

#pragma once

#include <vector>

#include "ray.h"

#include "shapes/Shape.h"

namespace PT
{
	class CompoundShape : public Shape
	{
	public:
		CompoundShape(std::vector<std::shared_ptr<Shape>> shapes) : shapes{ std::move(shapes) } {};

		~CompoundShape() override = default;

		bool Intersects(const Ray<Real>& ray) override;
		std::ostream& Print(std::ostream& os, const Shape& s) const override;
	private:
		std::vector<std::shared_ptr<Shape>> shapes;
	};
} // namespace PT

#endif