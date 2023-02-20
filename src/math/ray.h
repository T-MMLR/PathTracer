#ifndef PT_RAY_H
#define PT_RAY_H

#pragma once

#include "math/vector.h"
#include "PathTracer.h"
#include "check.h"

namespace PT
{
	class Shape;
	class SceneNode;

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	inline constexpr T RAY_BOUNCE_SURFACE_OFFSET = static_cast<T>(0.00001);

	// Only allow arithmetic types for T : integral types (including bool) and floating point types. Needs a dummy type (bool) + value (true) so that it compiles.
	// If is_arithmetic is false, no type will be generated (no "bool"), leading in a specialization error, making the class unusable for the type.
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool>>
	class Ray
	{
	public:
		constexpr Ray(const Vector3<T>& origin, const Vector3<T>& normalizedDirection) : origin{ origin }, normalizedDirection(normalizedDirection)
		{
			CHECK(normalizedDirection.IsNormalized(), "The ray direction should be normalized.");
		}

		constexpr Vector3<T> GetOrigin() const
		{
			return origin;
		}

		constexpr Vector3<T> GetNormalizedDirection() const
		{
			return normalizedDirection;
		}

		constexpr Vector3<T> operator()(T tValue) const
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

	struct RayHit
	{
	public:
		explicit RayHit(Real tValue, Vector3<Real> hitPosition, Vector3<Real> hitNormal, Vector2<Real> uv, SceneNode* hitNode, std::shared_ptr<Shape> hitShape) : tValue{ tValue }, HitPosition{
			std::move(hitPosition)
		}, HitNormal{ std::move(hitNormal) }, UV{ std::move(uv) }, HitNode{ hitNode }, HitShape{ std::move(hitShape) }
		{
			CHECK(HitNormal.IsNormalized(), "The normal vector should be normalized.");
		}

		static RayHit NoHit()
		{
			return {};
		}

		constexpr bool HasHit() const
		{
			return tValue >= 0;
		}

		constexpr Ray<Real> RayTo(const RayHit& position) const
		{
			Vector3<Real> origin = OffsetPositionAlongNormal();
			Vector3<Real> target = position.OffsetPositionAlongNormal();
			return origin.RayTo(target);
		}

		constexpr Ray<Real> RayTowards(const Vector3<Real>& direction) const
		{
			Vector3<Real> origin = OffsetPositionAlongNormal();
			return Ray<Real>{origin, direction};
		}

		constexpr Vector3<Real> OffsetPositionAlongNormal(Real distance=RAY_BOUNCE_SURFACE_OFFSET<Real>) const
		{
			return HitPosition + HitNormal * distance;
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
		constexpr RayHit() : tValue{ -1 }, HitPosition{}, HitNormal{}, HitNode{ nullptr }, HitShape{ nullptr } {}
	};
} // namespace PT

#endif