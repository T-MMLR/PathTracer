#ifndef PT_TRIANGLE_H
#define PT_TRIANGLE_H

#pragma once

#include "ray.h"

#include "scene/Scene.h"
#include "scene/SceneNode.h"
#include "shapes/Shape.h"

namespace PT
{
	// TODO : move to TriangleMesh and use a SOA instead of AOS
	class Triangle : public Shape
	{
	public:
		Triangle(const std::optional<size_t>& materialIndex, SceneNode* holderNode, Vector3<Real> p0, Vector3<Real> p1, Vector3<Real> p2, Vector3<Real> commonNormal) : Shape{ materialIndex, holderNode }, p0{ p0 },
			p1{p1}, p2{p2}, normal0{commonNormal}, normal1{commonNormal}, normal2{commonNormal}
		{
			CHECK(commonNormal.IsNormalized(), "The triangle normal should be normalized.");
		}

		Triangle(const std::optional<size_t>& materialIndex, SceneNode* holderNode, Vector3<Real> p0, Vector3<Real> p1, Vector3<Real> p2, Vector3<Real> normal0, Vector3<Real> normal1, Vector3<Real> normal2) : Shape{ materialIndex, holderNode }, p0{ p0 }, p1{ p1 }, p2{ p2 }, normal0{ normal0 }, normal1{ normal1 }, normal2{ normal2 }
		{
			CHECK(normal0.IsNormalized(), "The triangle normal 0 should be normalized.");
			CHECK(normal1.IsNormalized(), "The triangle normal 1 should be normalized.");
			CHECK(normal2.IsNormalized(), "The triangle normal 2 should be normalized.");
		}

		Triangle(const std::optional<size_t>& materialIndex, SceneNode* holderNode, Vector3<Real> p0, Vector3<Real> p1, Vector3<Real> p2) : Shape{ materialIndex, holderNode }, p0{ p0 }, p1{ p1 }, p2{ p2 }
		{
			// https://mathworld.wolfram.com/Right-HandRule.html
			/*
			 * p1
			 * | \
			 * |  \
			 * p0--p2
			 *
			 * p0, p1 and p2 are defined in clock-wise order.
			 *
			 * p0p1 and p0p2 are the two edge vectors.
			 *
			 * The normal is expected to be pointed towards the viewer (+Z).
			 *
			 * The order of the vectors is p0p2 x p0p1 (the cross product is non-commutative).
			 */
			normal0 = (p2 - p0).Cross(p1 - p0).AsNormalized();
			normal1 = normal0;
			normal2 = normal0;
		}

		[[nodiscard]] RayHit Intersects(const Ray<Real>& ray);
		// TODO : replace by stream-out operator
		std::ostream& Print(std::ostream& os) const override;
		Vector3<Real> GetVertex0() const;
		Vector3<Real> GetVertex1() const;
		Vector3<Real> GetVertex2() const;
		Vector3<Real> GetNormal0() const;
		Vector3<Real> GetNormal1() const;
		Vector3<Real> GetNormal2() const;
		Vector3<Real> InterpolateNormal(Real u, Real v) const;
		Vector3<Real> InterpolateNormal(const Vector2<Real>& uv) const;
		Vector3<Real> InterpolatePosition(Real u, Real v) const;
		Vector3<Real> InterpolatePosition(const Vector2<Real>& uv) const;
		Vector2<Real> UniformSampleToBarycentricCoordinates(const Vector2<Real>& uv) const;
		RayHit Sample(const Vector2<Real>& sample, _Out_ Real* outSampledPointPDF) override;
		Real Area() override;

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