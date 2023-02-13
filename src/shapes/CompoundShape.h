#ifndef PT_COMPOUND_SHAPE_H
#define PT_COMPOUND_SHAPE_H

#pragma once

#include <utility>
#include <vector>

#include "Shape.h"
#include "ray.h"


namespace PT
{
	class CompoundShape : public Shape
	{
	public:
		explicit CompoundShape(SceneNode* holderNode, std::vector<std::shared_ptr<Shape>> shapes);

		~CompoundShape() override = default;

		[[nodiscard]] RayHit Intersects(const Ray<Real>& ray) override;
		std::ostream& Print(std::ostream& os) const override;

	private:
		std::vector<std::shared_ptr<Shape>> shapes;
	};
} // namespace PT

#endif