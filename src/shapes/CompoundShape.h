#ifndef PT_COMPOUND_SHAPE_H
#define PT_COMPOUND_SHAPE_H

#pragma once

#include <vector>

#include "math/ray.h"
#include "scene/SceneNode.h"
#include "shapes/Shape.h"


namespace PT
{
	class CompoundShape : public Shape
	{
	public:
		explicit CompoundShape(std::optional<size_t> materialIndex, SceneNode* holderNode, std::vector<std::shared_ptr<Shape>> shapes);
		explicit CompoundShape(SceneNode* holderNode, std::vector<std::shared_ptr<Shape>> shapes);

		[[nodiscard]] RayHit Intersects(const Ray<Real>& ray) override;
		std::ostream& Print(std::ostream& os) const override;
		RayHit Sample(const Vector2<Real>& sample, Real* outSampledPointPDF) override;
		Real Area() override;

	private:
		std::vector<std::shared_ptr<Shape>> shapes;
	};
} // namespace PT

#endif