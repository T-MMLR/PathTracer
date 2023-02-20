#ifndef PT_VECTOR_H
#define PT_VECTOR_H

#pragma once

#include <type_traits> // std::enable_if_t, std::is_arithmetic
#include <iostream> // std::ostream

#include "math/common.h"

#include "check.h"

namespace PT
{
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	class Ray;

	// Only allow arithmetic types for T : integral types (including bool) and floating point types. Needs a dummy type (bool) + value (true) so that it compiles.
	// If is_arithmetic is false, no type will be generated (no "bool"), leading in a specialization error, making the class unusable for the type.
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	class Vector2
	{
	public:
		constexpr explicit Vector2() : x{ 0 }, y{ 0 } {}
		constexpr explicit Vector2(T s) : x{ s }, y{ s } {}
		constexpr Vector2(T x, T y) : x{ x }, y{ y } {}
		// Copy constructor
		constexpr Vector2(const Vector2<T>& v) : x{ v.x }, y{ v.y } {}
		// Move constructor, the parameter must be non-const since it steals the memory of the other object.
		constexpr Vector2(Vector2<T>&& v) : x{ v.x }, y{ v.y } {
			v.x = 0;
			v.y = 0;
		}

		/// <summary>
		/// Computes the squared Euclidean length, avoids one call to std::sqrt.
		/// </summary>
		/// <returns>The squared Euclidean length.</returns>
		constexpr T SqrLength() const
		{
			return x * x + y * y;
		}


		constexpr T Length() const
		{
			// std::sqrt is overloaded, it chooses the appropriate type : float, double or long double.
			return static_cast<T>(std::sqrt(SqrLength()));
		}

		constexpr bool IsNormalized() const
		{
			return Equals(SqrLength(), static_cast<T>(1));
		}

		constexpr bool IsZero() const
		{
			return Equals(x, static_cast<T>(0)) && Equals(y, static_cast<T>(0));
		}

		constexpr bool IsStrictlyPositive() const
		{
			return x > 0 && y > 0;
		}

		constexpr Vector2<T> AsNormalized() const
		{
			CHECK(!Equals(SqrLength(), static_cast<T>(0)), "Can't normalize a 0 length vector.");
			return *this / Length();
		}

		constexpr T Dot(const Vector2<T>& v) const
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

		constexpr Vector2<T> Clamp(T min, T max) const
		{
			return Vector2<T>{PT::Clamp<T>(x, min, max), PT::Clamp<T>(y, min, max)};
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
			return Equals(x, v.x) && Equals(y, v.y);
		}

		// Operator != is implicitly generated from operator ==.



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

		constexpr Vector2<T> operator*(Vector2<T> v) const
		{
			return Vector2<T> {x * v.GetX(), y * v.GetY()};
		}

		constexpr Vector2<T>& operator*=(Vector2<T> v)
		{
			x *= v.GetX();
			y *= v.GetY();
			return *this;
		}

		constexpr Vector2<T> operator/(T s) const
		{
			CHECK(!Equals(s, static_cast<T>(0)), "Can not divide by zero.");
			return Vector2<T> {x / s, y / s};
		}

		constexpr Vector2<T>& operator/=(T s)
		{
			CHECK(!Equals(s, static_cast<T>(0)), "Can not divide by zero.");
			x /= s;
			y /= s;
			return *this;
		}

		constexpr Vector2<T> operator/(Vector2<T> v) const
		{
			CHECK(!Equals(v.GetX(), static_cast<T>(0)), "Can not divide by zero.");
			CHECK(!Equals(v.GetY(), static_cast<T>(0)), "Can not divide by zero.");
			return Vector2<T> {x / v.GetX(), y / v.GetY()};
		}

		constexpr Vector2<T>& operator/=(Vector2<T> v)
		{
			CHECK(!Equals(v.GetX(), static_cast<T>(0)), "Can not divide by zero.");
			CHECK(!Equals(v.GetY(), static_cast<T>(0)), "Can not divide by zero.");
			x /= v.GetX();
			y /= v.GetY();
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
		
		template <typename U, std::enable_if_t<std::is_arithmetic_v<U>, bool>>
		friend std::ostream& operator<<(std::ostream& os, const Vector2<U>& v);
			
	private:
		T x;
		T y;
	};

	using Vector2f = Vector2<float>;
	using Vector2i = Vector2<int>;
	using Vector2u = Vector2<unsigned int>;
	using Vector2d = Vector2<double>;

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	std::ostream& operator<<(std::ostream& os, const Vector2<T>& v) {
		os << "Vector2(" << v.x << ", " << v.y << ")";
		return os;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector2<T> operator+(const Vector2<T>& v0, const Vector2<T>& v1) {
		return v0 + v1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector2<T> operator-(const Vector2<T>& v0, const Vector2<T>& v1) {
		return v0 - v1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector2<T> operator*(const Vector2<T>& v, const T s) {
		return v * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector2<T> operator/(const Vector2<T>& v, const T s) {
		return v / s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector2<T> operator*(const T s, const Vector2<T>& v) {
		return v * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector2<T>& operator+=(Vector2<T>& v0, const Vector2<T>& v1) {
		v0 += v1;
		return v0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector2<T>& operator-=(Vector2<T>& v0, const Vector2<T>& v1) {
		v0 -= v1;
		return v0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector2<T>& operator*=(Vector2<T>& v, T s) {
		v *= s;
		return v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector2<T>& operator/=(Vector2<T>& v, T s) {
		v /= s;
		return v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector2<T> operator-(const Vector2<T>& v) {
		return -v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr bool operator==(const Vector2<T>& v0, const Vector2<T>& v1) {
		return v0 == v1;
	}

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	class Vector3
	{
	public:
		constexpr explicit Vector3() : x{ 0 }, y{ 0 }, z{ 0 } {}
		constexpr explicit Vector3(T s) : x{ s }, y{ s }, z{ s } {}
		constexpr explicit Vector3(Vector2<T> v, T z = 0) : x{ v.x }, y{ v.y }, z{ z } {}
		constexpr Vector3(T x, T y, T z) : x{ x }, y{ y }, z{ z } {}
		// Copy constructor
		constexpr Vector3(const Vector3<T>& v) : x{ v.x }, y{ v.y }, z{ v.z } {}
		// Move constructor, the parameter must be non-const since it steals the memory of the other object.
		constexpr Vector3(Vector3<T>&& v) : x{ v.x }, y{ v.y }, z{ v.z } {
			v.x = 0;
			v.y = 0;
			v.z = 0;
		}

		/// <summary>
		/// Computes the squared Euclidean length, avoids one call to std::sqrt.
		/// </summary>
		/// <returns>The squared Euclidean length.</returns>
		constexpr T SqrLength() const
		{
			return x * x + y * y + z * z;
		}

		constexpr T Length() const
		{
			// std::sqrt is overloaded, it chooses the appropriate type : float, double or long double.
			return static_cast<T>(std::sqrt(SqrLength()));
		}

		constexpr bool IsNormalized() const
		{
			return Equals(SqrLength(), static_cast<T>(1));
		}

		constexpr bool IsZero() const
		{
			return Equals(x, static_cast<T>(0)) && Equals(y, static_cast<T>(0)) && Equals(z, static_cast<T>(0));
		}

		constexpr bool IsStrictlyPositive() const
		{
			return x > 0 && y > 0 && z > 0;
		}

		constexpr Vector3<T> AsNormalized() const
		{
			CHECK(!Equals(SqrLength(), static_cast<T>(0)), "Can't normalize a 0 length vector.");
			return *this / Length();
		}

		constexpr T Dot(const Vector3<T>& v) const
		{
			return x * v.x + y * v.y + z * v.z;
		}

		constexpr Vector3<T> Cross(const Vector3<T>& v) const
		{
			return Vector3<T>{y * v.z - v.y * z, z * v.x - x * v.z, x * v.y - y * v.x};
		}

		constexpr Ray<T> RayTo(const Vector3<T>& otherPosition) const
		{
			Vector3<T> direction = otherPosition - *this;
			CHECK(!Equals(direction.SqrLength(), static_cast<T>(0)), "Can't create a ray from two coincident points.");
			return Ray<T>{ *this, direction.AsNormalized() };
		}

		constexpr static void CoordinateSystem(const Vector3<T>& v1, _Out_ Vector3<T>* outV2, _Out_ Vector3<T>* outV3) {
			CHECK(v1.IsNormalized(), "The first basis vector must be normalized.");
			if (std::abs(v1.x) > std::abs(v1.y))
			{
				*outV2 = Vector3<T>(-v1.z, 0, v1.x) /
					std::sqrt(v1.x * v1.x + v1.z * v1.z);
			}
			else
			{
				*outV2 = Vector3<T>(0, v1.z, -v1.y) /
					std::sqrt(v1.y * v1.y + v1.z * v1.z);
			}
			CHECK(outV2->IsNormalized(), "The second basis vector must be normalized.");
			*outV3 = v1.Cross(*outV2);
			CHECK(outV3->IsNormalized(), "The third basis vector must be normalized.");
		}

		constexpr bool IsInSameHemisphere(const Vector3<T>& v) const
		{
			return Dot(v) > 0;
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

		[[nodiscard]] constexpr Vector2<T> GetXY() const
		{
			return new Vector2<T>{ x, y };
		}

		[[nodiscard]] constexpr Vector2<T> GetYZ() const
		{
			return new Vector2<T>{ y, z };
		}

		[[nodiscard]] constexpr Vector2<T> GetXZ() const
		{
			return new Vector2<T>{ x, z };
		}

		constexpr Vector3<T> Clamp(T min, T max) const
		{
			return Vector3<T>{PT::Clamp<T>(x, min, max), PT::Clamp<T>(y, min, max), PT::Clamp<T>(z, min, max)};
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
			return Equals(x, v.x) && Equals(y, v.y) && Equals(z, v.z);
		}

		// Operator != is implicitly generated from operator ==.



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

		constexpr Vector3<T> operator*(Vector3<T> v) const
		{
			return Vector3<T> {x * v.GetX(), y * v.GetY(), z * v.GetZ() };
		}

		constexpr Vector3<T>& operator*=(Vector3<T> v)
		{
			x *= v.GetX();
			y *= v.GetY();
			z *= v.GetZ();
			return *this;
		}

		constexpr Vector3<T> operator/(T s) const
		{
			CHECK(!Equals(s, static_cast<T>(0)), "Can not divide by zero.");
			return Vector3<T> {x / s, y / s, z / s};
		}

		constexpr Vector3<T>& operator/=(T s)
		{
			CHECK(!Equals(s, static_cast<T>(0)), "Can not divide by zero.");
			x /= s;
			y /= s;
			z /= s;
			return *this;
		}

		constexpr Vector3<T> operator/(Vector3<T> v) const
		{
			CHECK(!Equals(v.GetX(), static_cast<T>(0)), "Can not divide by zero.");
			CHECK(!Equals(v.GetY(), static_cast<T>(0)), "Can not divide by zero.");
			CHECK(!Equals(v.GetZ(), static_cast<T>(0)), "Can not divide by zero.");
			return Vector3<T> {x / v.GetX(), y / v.GetY(), z / v.GetZ()};
		}

		constexpr Vector3<T>& operator/=(Vector3<T> v)
		{
			CHECK(!Equals(v.GetX(), static_cast<T>(0)), "Can not divide by zero.");
			CHECK(!Equals(v.GetY(), static_cast<T>(0)), "Can not divide by zero.");
			CHECK(!Equals(v.GetZ(), static_cast<T>(0)), "Can not divide by zero.");
			x /= v.GetX();
			y /= v.GetY();
			z /= v.GetZ();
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

		static Vector3<T> Right()
		{
			return Vector3<T>{1, 0, 0};
		}

		static Vector3<T> Up()
		{
			return Vector3<T>{0, 1, 0};
		}

		static Vector3<T> Forward()
		{
			return Vector3<T>{0, 0, -1};
		}

		template <typename U, std::enable_if_t<std::is_arithmetic_v<U>, bool>>
		friend std::ostream& operator<<(std::ostream& os, const Vector3<U>& v);

	private:
		T x;
		T y;
		T z;
	};

	using Vector3f = Vector3<float>;
	using Vector3i = Vector3<int>;
	using Vector3u = Vector3<unsigned int>;
	using Vector3d = Vector3<double>;

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	std::ostream& operator<<(std::ostream& os, const Vector3<T>& v) {
		os << "Vector3(" << v.x << ", " << v.y << ", " << v.z << ")";
		return os;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector3<T> operator+(const Vector3<T>& v0, const Vector3<T>& v1) {
		return v0 + v1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector3<T> operator-(const Vector3<T>& v0, const Vector3<T>& v1) {
		return v0 - v1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector3<T> operator*(const Vector3<T>& v, const T s) {
		return v * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector3<T> operator/(const Vector3<T>& v, const T s) {
		return v / s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector3<T> operator*(const T s, const Vector3<T>& v) {
		return v * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector3<T>& operator+=(Vector3<T>& v0, const Vector3<T>& v1) {
		v0 += v1;
		return v0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector3<T>& operator-=(Vector3<T>& v0, const Vector3<T>& v1) {
		v0 -= v1;
		return v0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector3<T>& operator*=(Vector3<T>& v, T s) {
		v *= s;
		return v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector3<T>& operator/=(Vector3<T>& v, T s) {
		v /= s;
		return v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector3<T> operator-(const Vector3<T>& v) {
		return -v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr bool operator==(const Vector3<T>& v0, const Vector3<T>& v1) {
		return v0 == v1;
	}

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	class Vector4
	{
	public:
		constexpr explicit Vector4() : x{ 0 }, y{ 0 }, z{ 0 }, w{ 0 } {}
		constexpr explicit Vector4(T s) : x{ s }, y{ s }, z{ s }, w{ s } {}
		constexpr explicit Vector4(const Vector3<T>& v, T w = 0) : x{ v.GetX()}, y{v.GetY()}, z{v.GetZ()}, w{w} {}
		constexpr Vector4(T x, T y, T z, T w) : x{ x }, y{ y }, z{ z }, w{ w } {}
		// Copy constructor
		constexpr Vector4(const Vector4<T>& v) : x{ v.x }, y{ v.y }, z{ v.z }, w{ v.w } {}
		// Move constructor, the parameter must be non-const since it steals the memory of the other object.
		constexpr Vector4(Vector4<T>&& v) : x{ v.x }, y{ v.y }, z{ v.z }, w{ v.w } {
			v.x = 0;
			v.y = 0;
			v.z = 0;
			v.w = 0;
		}

		/// <summary>
		/// Computes the squared Euclidean length, avoids one call to std::sqrt.
		/// </summary>
		/// <returns>The squared Euclidean length.</returns>
		constexpr T SqrLength() const
		{
			return x * x + y * y + z * z + w * w;
		}

		constexpr T Length() const
		{
			// std::sqrt is overloaded, it chooses the appropriate type : float, double or long double.
			return static_cast<T>(std::sqrt(SqrLength()));
		}

		constexpr bool IsNormalized() const
		{
			return Equals(SqrLength(), static_cast<T>(1));
		}

		constexpr bool IsZero() const
		{
			return Equals(x, static_cast<T>(0)) && Equals(y, static_cast<T>(0)) && Equals(z, static_cast<T>(0)) && Equals(w, static_cast<T>(0));
		}

		constexpr bool IsStrictlyPositive() const
		{
			return x > 0 && y > 0 && z > 0 && w > 0;
		}

		constexpr Vector4<T> AsNormalized() const
		{
			CHECK(!Equals(SqrLength(), static_cast<T>(0)), "Can't normalize a 0 length vector.");
			return *this / Length();
		}

		constexpr T Dot(const Vector4<T>& v) const
		{
			return x * v.x + y * v.y + z * v.z + w * v.w;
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

		constexpr T GetW() const
		{
			return w;
		}

		[[nodiscard]] constexpr Vector3<T> GetXYZ() const
		{
			return Vector3<T> {x, y, z};
		}

		constexpr Vector3<T> DivideByW() const
		{
			CHECK(!Equals(w, 0), "Can't divide by w, because it is zero.");
			return Vector3<T> {x / w, y / w, z / w };
		}

		constexpr Vector4<T> Clamp(T min, T max) const
		{
			return Vector4<T>{PT::Clamp<T>(x, min, max), PT::Clamp<T>(y, min, max), PT::Clamp<T>(z, min, max), PT::Clamp<T>(w, min, max)};
		}

		constexpr Vector4<T>& operator=(const Vector4<T>& v)
		{
			x = v.x;
			y = v.y;
			z = v.z;
			w = v.w;
			return *this;
		}

		constexpr T operator[](std::size_t index) const
		{
			CHECK(index == 0 || index == 1 || index == 2 || index == 3, "The index must be either 0, 1, 2 or 3 for a Vector4.");
			if (index == 0)
			{
				return x;
			}
			else if (index == 1)
			{
				return y;
			}
			else if (index == 2)
			{
				return z;
			}
			return w;
		}

		constexpr T& operator[](std::size_t index)
		{
			CHECK(index == 0 || index == 1 || index == 2 || index == 3, "The index must be either 0, 1, 2 or 3 for a Vector4.");
			if (index == 0)
			{
				return x;
			}
			else if (index == 1)
			{
				return y;
			}
			else if (index == 2)
			{
				return z;
			}
			return w;
		}

		constexpr bool operator==(const Vector4<T>& v) const
		{
			// TODO : maybe add a template specialization if T is a floating point type, to perform equality test with an epsilon
			return Equals(x, v.x) && Equals(y, v.y) && Equals(z, v.z) && Equals(w, v.w);
		}

		// Operator != is implicitly generated from operator ==.



		constexpr Vector4<T> operator-() const
		{
			return Vector4<T> {-x, -y, -z, -w};
		}

		constexpr Vector4<T> operator*(T s) const
		{
			return Vector4<T> {s* x, s* y, s* z, s* w};
		}

		constexpr Vector4<T>& operator*=(T s)
		{
			x *= s;
			y *= s;
			z *= s;
			w *= s;
			return *this;
		}

		constexpr Vector4<T> operator*(Vector4<T> v) const
		{
			return Vector4<T> {x * v.GetX(), y * v.GetY(), z * v.GetZ(), w * v.GetW() };
		}

		constexpr Vector4<T>& operator*=(Vector4<T> v)
		{
			x *= v.GetX();
			y *= v.GetY();
			z *= v.GetZ();
			w *= v.GetW();
			return *this;
		}

		constexpr Vector4<T> operator/(T s) const
		{
			CHECK(!Equals(s, static_cast<T>(0)), "Can not divide by zero.");
			return Vector4<T> {x / s, y / s, z / s, w / s};
		}

		constexpr Vector4<T>& operator/=(T s)
		{
			CHECK(!Equals(s, static_cast<T>(0)), "Can not divide by zero.");
			x /= s;
			y /= s;
			z /= s;
			w /= s;
			return *this;
		}

		constexpr Vector4<T> operator/(Vector4<T> v) const
		{
			CHECK(!Equals(v.GetX(), static_cast<T>(0)), "Can not divide by zero.");
			CHECK(!Equals(v.GetY(), static_cast<T>(0)), "Can not divide by zero.");
			CHECK(!Equals(v.GetZ(), static_cast<T>(0)), "Can not divide by zero.");
			CHECK(!Equals(v.GetW(), static_cast<T>(0)), "Can not divide by zero.");
			return Vector4<T> {x / v.GetX(), y / v.GetY(), z / v.GetZ(), w / v.GetW()};
		}

		constexpr Vector4<T>& operator/=(Vector4<T> v)
		{
			CHECK(!Equals(v.GetX(), static_cast<T>(0)), "Can not divide by zero.");
			CHECK(!Equals(v.GetY(), static_cast<T>(0)), "Can not divide by zero.");
			CHECK(!Equals(v.GetZ(), static_cast<T>(0)), "Can not divide by zero.");
			CHECK(!Equals(v.GetW(), static_cast<T>(0)), "Can not divide by zero.");
			x /= v.GetX();
			y /= v.GetY();
			z /= v.GetZ();
			w /= v.GetW();
			return *this;
		}

		constexpr Vector4<T> operator+(const Vector4<T>& v) const
		{
			return Vector4<T> {x + v.x, y + v.y, z + v.z, w + v.w};
		}

		constexpr Vector4<T>& operator+=(const Vector4<T>& v)
		{
			x += v.x;
			y += v.y;
			z += v.z;
			w += v.w;
			return *this;
		}

		constexpr Vector4<T> operator-(const Vector4<T>& v) const
		{
			return Vector4<T> {x - v.x, y - v.y, z - v.z, w - v.w};
		}

		constexpr Vector4<T>& operator-=(const Vector4<T>& v)
		{
			x -= v.x;
			y -= v.y;
			z -= v.z;
			w -= v.w;
			return *this;
		}

		template <typename U, std::enable_if_t<std::is_arithmetic_v<U>, bool>>
		friend std::ostream& operator<<(std::ostream& os, const Vector4<U>& v);

	private:
		T x;
		T y;
		T z;
		T w;
	};

	using Vector4f = Vector4<float>;
	using Vector4i = Vector4<int>;
	using Vector4u = Vector4<unsigned int>;
	using Vector4d = Vector4<double>;

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	std::ostream& operator<<(std::ostream& os, const Vector4<T>& v) {
		os << "Vector4(" << v.x << ", " << v.y << ", " << v.z << ", " << v.w << ")";
		return os;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector4<T> operator+(const Vector4<T>& v0, const Vector4<T>& v1) {
		return v0 + v1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector4<T> operator-(const Vector4<T>& v0, const Vector4<T>& v1) {
		return v0 - v1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector4<T> operator*(const Vector4<T>& v, const T s) {
		return v * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector4<T> operator/(const Vector4<T>& v, const T s) {
		return v / s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector4<T> operator*(const T s, const Vector4<T>& v) {
		return v * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector4<T>& operator+=(Vector4<T>& v0, const Vector4<T>& v1) {
		v0 += v1;
		return v0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector4<T>& operator-=(Vector4<T>& v0, const Vector4<T>& v1) {
		v0 -= v1;
		return v0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector4<T>& operator*=(Vector4<T>& v, T s) {
		v *= s;
		return v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector4<T>& operator/=(Vector4<T>& v, T s) {
		v /= s;
		return v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector4<T> operator-(const Vector4<T>& v) {
		return -v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr bool operator==(const Vector4<T>& v0, const Vector4<T>& v1) {
		return v0 == v1;
	}

} // namespace PT

#endif