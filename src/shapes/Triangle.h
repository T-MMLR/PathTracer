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
		Triangle(Vector3<Real> p0, Vector3<Real> p1, Vector3<Real> p2, Vector3<Real> normal) : p0{ p0 }, p1{ p1 }, p2{ p2 }, normal{ normal }
		{
			CHECK(normal.SqrLength() == 1, "The triangle normal should be normalized.");
		};

		Triangle(Vector3<Real> p0, Vector3<Real> p1, Vector3<Real> p2) : p0{ p0 }, p1{ p1 }, p2{ p2 }
		{
			normal = (p1 - p0).Cross(p2 - p0).AsNormalized();
		};

		~Triangle() override = default;

		bool Intersects(const Ray<Real>& ray) override;
	private:
		Vector3<Real> p0;
		Vector3<Real> p1;
		Vector3<Real> p2;
		Vector3<Real> normal;
	};
} // namespace PT

#endif