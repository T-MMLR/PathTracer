#ifndef PT_RAY_H
#define PT_RAY_H

#pragma once

#include <type_traits> // std::enable_if_t, std::is_arithmetic

#include "vector.h"
#include "PathTracer.h"
#include "check.h"

namespace PT
{
	// Only allow arithmetic types for T : integral types (including bool) and floating point types. Needs a dummy type (bool) + value (true) so that it compiles.
	// If is_arithmetic is false, no type will be generated (no "bool"), leading in a specialization error, making the class unuseable for the type.
	template <typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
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
} // namespace PT

#endif