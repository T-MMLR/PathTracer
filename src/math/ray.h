#ifndef PT_RAY_H
#define PT_RAY_H

#pragma once

#include <type_traits> // std::enable_if_t, std::is_arithmetic

#include "math/vector.h"
#include "PathTracer.h"
#include "check.h"

namespace PT
{
	class SceneNode;
	class Shape;

	struct RayHit
	{
		explicit RayHit(Real tValue, Vector3<Real> hitPosition, Vector3<Real> hitNormal, Vector2<Real> uv, SceneNode* hitNode, std::shared_ptr<Shape> hitShape) : tValue{ tValue }, HitPosition{ hitPosition }, HitNormal{ hitNormal }, UV{ uv }, HitNode{ hitNode }, HitShape{ hitShape } {}

		static RayHit NoHit()
		{
			return {};
		}

		constexpr bool HasHit() const
		{
			return tValue >= 0;
		}

		constexpr operator bool() const
		{
			return HasHit();
		}

		Real tValue{};
		Vector3<Real> HitPosition;
		Vector3<Real> HitNormal;
		Vector2<Real> UV;
		SceneNode* HitNode;
		std::shared_ptr<Shape> HitShape;
	private:
		RayHit() : tValue{ -1 }, HitPosition{}, HitNormal{}, HitNode{nullptr}, HitShape{nullptr} {}
	};

	// Only allow arithmetic types for T : integral types (including bool) and floating point types. Needs a dummy type (bool) + value (true) so that it compiles.
	// If is_arithmetic is false, no type will be generated (no "bool"), leading in a specialization error, making the class unusable for the type.
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	class Ray
	{
	public:
		Ray(const Vector3<T>& origin, const Vector3<T>& normalizedDirection) : origin{ origin }, normalizedDirection(normalizedDirection)
		{
			CHECK(normalizedDirection.IsNormalized(), "The ray direction should be normalized.");
		}

		Vector3<T> GetOrigin() const
		{
			return origin;
		}

		Vector3<T> GetNormalizedDirection() const
		{
			return normalizedDirection;
		}

		Vector3<T> operator()(T tValue) const
		{
			return origin + normalizedDirection * tValue;
		}
	private:
		Vector3<T> origin;
		Vector3<T> normalizedDirection;
	};

	using Rayf = Ray<float>;
	using Rayi = Ray<int>;
	using Rayu = Ray<unsigned int>;
	using Rayd = Ray<double>;
} // namespace PT

#endif