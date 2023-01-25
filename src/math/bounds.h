#ifndef PT_BOUNDS_H
#define PT_BOUNDS_H

#pragma once

#include <type_traits> // std::enable_if_t, std::is_arithmetic
#include <vector>

#include "math/common.h"
#include "math/vector.h"

namespace PT
{
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	class Bounds2
	{
	public:
		constexpr explicit Bounds2(Vector2<T> origin, Vector2<T> size) : origin{origin}, size{size}
		{
			CHECK(size.IsStrictlyPositive(), "Bounds2 size must be strictly positive.");
		}
		// Copy constructor
		constexpr Bounds2(const Bounds2<T>& b) : origin{ b.origin }, size{ b.size } {}
		// Move constructor, the parameter must be non-const since it steals the memory of the other object.
		constexpr Bounds2(Bounds2<T>&& b) : origin{ b.origin }, size{ b.size } {
			b.origin = Vector2<T>{0};
			b.size = Vector2<T>{0};
		}

		constexpr Vector2<T> GetOrigin() const
		{
			return origin;
		}

		constexpr Vector2<T> GetSize() const
		{
			return size;
		}

		constexpr Vector2<T> GetCenter() const
		{
			return GetOrigin() + GetSize() / static_cast<T>(2);
		}

		constexpr Vector2<T> GetTopRightCorner() const
		{
			return GetOrigin() + GetSize();
		}

		constexpr Bounds2<T> Extends(const Bounds2<T>& ... others)
		{
			size_t min_x = origin.GetX();
			size_t min_y = origin.GetY();
			size_t max_x = origin.GetX();
			size_t max_y = origin.GetY();
			std::vector<Bounds2<T>> vec = { others... };
			for (size_t i = 0; i < vec.size(); i++) {
				const Bounds2<T>& bounds = vec[i];
				if (bounds.GetOrigin().GetX() < min_x)
				{
					min_x = bounds.GetOrigin().GetX();
				}
				if (bounds.GetOrigin().GetY() < min_y)
				{
					min_y = bounds.GetOrigin().GetY();
				}
				if (bounds.GetOrigin().GetX() > max_x)
				{
					max_x = bounds.GetOrigin().GetX();
				}
				if (bounds.GetOrigin().GetY() > max_y)
				{
					max_y = bounds.GetOrigin().GetY();
				}
			}
			return Bounds2<T> {Vector2<T> {min_x, min_y}, Vector2<T> {max_x - min_x, max_y - min_y}};
		}

		// TODO : add translate, rotate, ... either to this class or Matrix4x4

		template <typename U, std::enable_if_t<std::is_arithmetic_v<U>, bool>>
		friend std::ostream& operator<<(std::ostream& os, const Bounds2<U>& v);
	private:
		Vector2<T> origin;
		Vector2<T> size;
	};

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	std::ostream& operator<<(std::ostream& os, const Bounds2<T>& v) {
		os << "Bounds2(origin = " << v.GetOrigin() << ", size = " << v.GetSize() << ")";
		return os;
	}
} // namespace PT

#endif