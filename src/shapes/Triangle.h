#ifndef PT_TRIANGLE_H
#define PT_TRIANGLE_H

#pragma once

#include "ray.h"

#include "shapes/Shape.h"

namespace PT
{
	class Triangle : public Shape
	{
	public:
		Triangle(Vector3<Real> p0, Vector3<Real> p1, Vector3<Real> p2, Vector3<Real> commonNormal) : p0{ p0 }, p1{ p1 }, p2{ p2 }, normal0{ commonNormal }, normal1{ commonNormal }, normal2{ commonNormal }
		{
			CHECK(commonNormal.IsNormalized(), "The triangle normal should be normalized.");
		};

		Triangle(Vector3<Real> p0, Vector3<Real> p1, Vector3<Real> p2, Vector3<Real> normal0, Vector3<Real> normal1, Vector3<Real> normal2) : p0{ p0 }, p1{ p1 }, p2{ p2 }, normal0{ normal0 }, normal1{ normal1 }, normal2{ normal2 }
		{
			CHECK(normal0.IsNormalized(), "The triangle normal 0 should be normalized.");
			CHECK(normal1.IsNormalized(), "The triangle normal 1 should be normalized.");
			CHECK(normal2.IsNormalized(), "The triangle normal 2 should be normalized.");
		};

		Triangle(Vector3<Real> p0, Vector3<Real> p1, Vector3<Real> p2) : p0{ p0 }, p1{ p1 }, p2{ p2 }
		{
			normal0 = (p1 - p0).Cross(p2 - p0).AsNormalized();
			normal1 = normal0;
			normal2 = normal0;
		};

		~Triangle() override = default;

		[[nodiscard]] RayHit Intersects(const SceneNode& holderNode, const Ray<float>& ray) const override;
		std::ostream& Print(std::ostream& os, const Shape& s) const override;

	private:
		Vector3<Real> p0;
		Vector3<Real> p1;
		Vector3<Real> p2;
		Vector3<Real> normal0;
		Vector3<Real> normal1;
		Vector3<Real> normal2;
	};
} // namespace PT

#endif