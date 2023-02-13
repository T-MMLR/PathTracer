#ifndef PT_TRIANGLE_MESH_H
#define PT_TRIANGLE_MESH_H

#pragma once

#include <utility>
#include <vector>

#include "Shape.h"
#include "ray.h"
#include "shapes/Triangle.h"


namespace PT
{
	class TriangleMesh : public Shape
	{
	public:
		explicit TriangleMesh(SceneNode* holderNode, std::vector<Triangle> triangles);

		explicit TriangleMesh(const std::optional<size_t>& materialIndex, SceneNode* holderNode, std::vector<Triangle> triangles);

		~TriangleMesh() override = default;

		[[nodiscard]] RayHit Intersects(const Ray<Real>& ray) override;
		std::ostream& Print(std::ostream& os) const override;

	private:
		std::vector<Triangle> triangles;
	};
} // namespace PT

#endif