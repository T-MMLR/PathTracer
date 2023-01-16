#ifndef PT_VECTOR_H
#define PT_VECTOR_H

#pragma once

#include <type_traits> // std::enable_if_t, std::is_arithmetic
#include <iostream> // std::ostream

#include "check.h"

namespace PT
{
	// Only allow arithmetic types for T : integral types (including bool) and floating point types. Needs a dummy type (bool) + value (true) so that it compiles.
	// If is_arithmetic is false, no type will be generated (no "bool"), leading in a specialization error, making the class unuseable for the type.
	template <typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	class Vector2
	{
	public:
		explicit Vector2() : x{ 0 }, y{ 0 } {};
		explicit Vector2(T s) : x{ s }, y{ s } {};
		explicit Vector2(T x, T y) : x{ x }, y{ y } {};
		// Copy constructor
		Vector2(const Vector2<T>& v) : x{ v.x }, y{ v.y } {};
		// Move constructor, the parameter must be non-const since it steals the memory of the other object.
		Vector2(Vector2<T>&& v) : x{ v.x }, y{ v.y } {
			v.x = 0;
			v.y = 0;
		};

		/// <summary>
		/// Computes the squared Euclidean length, avoids one call to std::sqrt.
		/// </summary>
		/// <returns>The squared Euclidean length.</returns>
		constexpr T SqrLength() const
		{
			return x * x + y * y;
		}

		template<std::enable_if_t<std::is_floating_point<T>::value, bool> = true>
		constexpr T Length() const
		{
			// std::sqrt is overloaded, it chooses the appropriate type : float, double or long double.
			// TODO : maybe remove enable_if, as the cast can solve the issue (it is necessary in case where an integral type is used).
			return static_cast<T>(std::sqrt(SqrLength()));
		}

		constexpr bool IsZero() const
		{
			return x == 0 && y == 0;
		}

		constexpr Vector2<T> AsNormalized() const
		{
			CHECK(Length() != 0, "Can't normalize a 0 length vector.");
			return *this / Length();
		}

		constexpr T Dot(const Vector2<T>& v)
		{
			return x * v.x + y * v.y;
		}

		constexpr T GetX() const
		{
			return x;
		}

		constexpr T GetY() const
		{
			return y;
		}

		constexpr Vector2<T>& operator=(const Vector2<T>& v)
		{
			x = v.x;
			y = v.y;
			return *this;
		}

		constexpr T operator[](std::size_t index) const
		{
			CHECK(index == 0 || index == 1, "The index must be either 0 or 1 for a Vector2.");
			if (index == 0)
			{
				return x;
			}
			return y;
		}

		constexpr T& operator[](std::size_t index)
		{
			CHECK(index == 0 || index == 1, "The index must be either 0 or 1 for a Vector2.");
			if (index == 0)
			{
				return x;
			}
			return y;
		}

		constexpr bool operator==(const Vector2<T>& v) const
		{ 
			// TODO : maybe add a template specialization if T is a floating point type, to perform equality test with an epsilon
			return x == v.x && y == v.y;
		}

		// Operator != is implicitely generated from operator ==.



		constexpr Vector2<T> operator-() const
		{
			return Vector2<T> {-x, -y};
		}

		constexpr Vector2<T> operator*(T s) const
		{
			return Vector2<T> {s * x, s * y};
		}

		constexpr Vector2<T>& operator*=(T s)
		{
			x *= s;
			y *= s;
			return *this;
		}

		constexpr Vector2<T> operator/(T s) const
		{
			CHECK(s != 0, "Can not divide by zero.");
			return Vector2<T> {x / s, y / s};
		}

		constexpr Vector2<T>& operator/=(T s)
		{
			CHECK(s != 0, "Can not divide by zero.");
			x /= s;
			y /= s;
			return *this;
		}

		constexpr Vector2<T> operator+(const Vector2<T>& v) const
		{
			return Vector2<T> {x + v.x, y + v.y};
		}

		constexpr Vector2<T>& operator+=(const Vector2<T>& v)
		{
			x += v.x;
			y += v.y;
			return *this;
		}

		constexpr Vector2<T> operator-(const Vector2<T>& v) const
		{
			return Vector2<T> {x - v.x, y - v.y};
		}

		constexpr Vector2<T>& operator-=(const Vector2<T>& v)
		{
			x -= v.x;
			y -= v.y;
			return *this;
		}
		
		template <typename U, std::enable_if_t<std::is_arithmetic<U>::value, bool>>
		friend std::ostream& operator<<(std::ostream& os, const Vector2<U>& v);
			
	private:
		T x;
		T y;
	};

	using Vector2f = Vector2<float>;
	using Vector2i = Vector2<int>;
	using Vector2u = Vector2<unsigned int>;
	using Vector2d = Vector2<double>;

	template <typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	std::ostream& operator<<(std::ostream& os, const Vector2<T>& v) {
		os << "Vector2(" << v.x << ", " << v.y << ")";
		return os;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector2<T> operator+(const Vector2<T>& v0, const Vector2<T>& v1) {
		return v0 + v1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector2<T> operator-(const Vector2<T>& v0, const Vector2<T>& v1) {
		return v0 - v1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector2<T> operator*(const Vector2<T>& v, const T s) {
		return v * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector2<T> operator/(const Vector2<T>& v, const T s) {
		return v / s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector2<T> operator*(const T s, const Vector2<T>& v) {
		return v * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector2<T>& operator+=(Vector2<T>& v0, const Vector2<T>& v1) {
		v0 += v1;
		return v0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector2<T>& operator-=(Vector2<T>& v0, const Vector2<T>& v1) {
		v0 -= v1;
		return v0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector2<T>& operator*=(Vector2<T>& v0, const Vector2<T>& v1) {
		v0 *= v1;
		return v0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector2<T>& operator*=(Vector2<T>& v, T s) {
		v *= s;
		return v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector2<T>& operator/=(Vector2<T>& v, T s) {
		v /= s;
		return v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector2<T> operator-(const Vector2<T>& v) {
		return -v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr bool operator==(const Vector2<T>& v0, const Vector2<T>& v1) {
		return v0 == v1;
	}

	template <typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	class Vector3
	{
	public:
		explicit Vector3() : x{ 0 }, y{ 0 }, z{ 0 } {};
		explicit Vector3(T s) : x{ s }, y{ s }, z{ s } {};
		explicit Vector3(T x, T y, T z) : x{ x }, y{ y }, z{ z } {};
		// Copy constructor
		Vector3(const Vector3<T>& v) : x{ v.x }, y{ v.y }, z{ v.z } {};
		// Move constructor, the parameter must be non-const since it steals the memory of the other object.
		Vector3(Vector3<T>&& v) : x{ v.x }, y{ v.y }, z{ v.z } {
			v.x = 0;
			v.y = 0;
			v.z = 0;
		};

		/// <summary>
		/// Computes the squared Euclidean length, avoids one call to std::sqrt.
		/// </summary>
		/// <returns>The squared Euclidean length.</returns>
		constexpr T SqrLength() const
		{
			return x * x + y * y + z * z;
		}

		template<std::enable_if_t<std::is_floating_point<T>::value, bool> = true>
		constexpr T Length() const
		{
			// std::sqrt is overloaded, it chooses the appropriate type : float, double or long double.
			// TODO : maybe remove enable_if, as the cast can solve the issue (it is necessary in case where an integral type is used).
			return static_cast<T>(std::sqrt(SqrLength()));
		}

		constexpr bool IsZero() const
		{
			return x == 0 && y == 0 && z == 0;
		}

		constexpr Vector3<T> AsNormalized() const
		{
			CHECK(Length() != 0, "Can't normalize a 0 length vector.");
			return *this / Length();
		}

		constexpr T Dot(const Vector3<T>& v)
		{
			return x * v.x + y * v.y + z * v.z;
		}

		constexpr Vector3<T> Cross(const Vector3<T>& v)
		{
			return Vector3<T>{y * v.z - v.y * z, z * v.x - x * v.z, x * v.y - y * v.x};
		}

		constexpr T GetX() const
		{
			return x;
		}

		constexpr T GetY() const
		{
			return y;
		}

		constexpr T GetZ() const
		{
			return z;
		}

		constexpr Vector3<T>& operator=(const Vector3<T>& v)
		{
			x = v.x;
			y = v.y;
			z = v.z;
			return *this;
		}

		constexpr T operator[](std::size_t index) const
		{
			CHECK(index == 0 || index == 1 || index == 2, "The index must be either 0, 1 or 2 for a Vector3.");
			if (index == 0)
			{
				return x;
			}
			else if (index == 1)
			{
				return y;
			}
			return z;
		}

		constexpr T& operator[](std::size_t index)
		{
			CHECK(index == 0 || index == 1 || index == 2, "The index must be either 0, 1 or 2 for a Vector3.");
			if (index == 0)
			{
				return x;
			}
			else if (index == 1)
			{
				return y;
			}
			return z;
		}

		constexpr bool operator==(const Vector3<T>& v) const
		{
			// TODO : maybe add a template specialization if T is a floating point type, to perform equality test with an epsilon
			return x == v.x && y == v.y && z == v.z;
		}

		// Operator != is implicitely generated from operator ==.



		constexpr Vector3<T> operator-() const
		{
			return Vector3<T> {-x, -y, -z};
		}

		constexpr Vector3<T> operator*(T s) const
		{
			return Vector3<T> {s * x, s * y, s * z};
		}

		constexpr Vector3<T>& operator*=(T s)
		{
			x *= s;
			y *= s;
			z *= s;
			return *this;
		}

		constexpr Vector3<T> operator/(T s) const
		{
			CHECK(s != 0, "Can not divide by zero.");
			return Vector3<T> {x / s, y / s, z / s};
		}

		constexpr Vector3<T>& operator/=(T s)
		{
			CHECK(s != 0, "Can not divide by zero.");
			x /= s;
			y /= s;
			z /= s;
			return *this;
		}

		constexpr Vector3<T> operator+(const Vector3<T>& v) const
		{
			return Vector3<T> {x + v.x, y + v.y, z + v.z};
		}

		constexpr Vector3<T>& operator+=(const Vector3<T>& v)
		{
			x += v.x;
			y += v.y;
			z += v.z;
			return *this;
		}

		constexpr Vector3<T> operator-(const Vector3<T>& v) const
		{
			return Vector3<T> {x - v.x, y - v.y, z - v.z};
		}

		constexpr Vector3<T>& operator-=(const Vector3<T>& v)
		{
			x -= v.x;
			y -= v.y;
			z -= v.z;
			return *this;
		}

		friend std::ostream& operator<< <>(std::ostream& os, const Vector3<T>& v);

	private:
		T x;
		T y;
		T z;
	};

	using Vector3f = Vector3<float>;
	using Vector3i = Vector3<int>;
	using Vector3u = Vector3<unsigned int>;
	using Vector3d = Vector3<double>;

	template <typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	std::ostream& operator<<(std::ostream& os, const Vector3<T>& v) {
		os << "Vector3(" << v.x << ", " << v.y << ", " << v.z << ")";
		return os;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector3<T> operator+(const Vector3<T>& v0, const Vector3<T>& v1) {
		return v0 + v1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector3<T> operator-(const Vector3<T>& v0, const Vector3<T>& v1) {
		return v0 - v1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector3<T> operator*(const Vector3<T>& v, const T s) {
		return v * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector3<T> operator/(const Vector3<T>& v, const T s) {
		return v / s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector3<T> operator*(const T s, const Vector3<T>& v) {
		return v * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector3<T>& operator+=(Vector3<T>& v0, const Vector3<T>& v1) {
		v0 += v1;
		return v0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector3<T>& operator-=(Vector3<T>& v0, const Vector3<T>& v1) {
		v0 -= v1;
		return v0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector3<T>& operator*=(Vector3<T>& v0, const Vector3<T>& v1) {
		v0 *= v1;
		return v0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector3<T>& operator*=(Vector3<T>& v, T s) {
		v *= s;
		return v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector3<T>& operator/=(Vector3<T>& v, T s) {
		v /= s;
		return v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector3<T> operator-(const Vector3<T>& v) {
		return -v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr bool operator==(const Vector3<T>& v0, const Vector3<T>& v1) {
		return v0 == v1;
	}

} // namespace PT

#endif