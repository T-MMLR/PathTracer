#ifndef PT_MATRIX_H
#define PT_MATRIX_H

#pragma once

#include <type_traits> // std::enable_if_t, std::is_arithmetic
#include <iostream> // std::ostream

#include "vector.h"

#include "check.h"

namespace PT
{
	// Only allow arithmetic types for T : integral types (including bool) and floating point types. Needs a dummy type (bool) + value (true) so that it compiles.
	// If is_arithmetic is false, no type will be generated (no "bool"), leading in a specialization error, making the class unuseable for the type.
	template <typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	class Matrix2x2
	{
	public:
		explicit Matrix2x2() : m00{ 0 }, m01{ 0 }, m10{ 0 }, m11{ 0 } {};
		explicit Matrix2x2(T s) : m00{ s }, m01{ s }, m10{ s }, m11{ s } {};
		Matrix2x2(T m00, T m10, T m01, T m11) : m00{ m00 }, m01{ m01 }, m10{ m10 }, m11{ m11 } {};
		Matrix2x2(const Vector2<T>& columnA, const Vector2<T>& columnB) : m00{ columnA.GetX() }, m01{ columnB.GetX() }, m10{ columnA.GetY() }, m11{ columnB.GetY() } {};
		// Copy constructor
		Matrix2x2(const Matrix2x2<T>& m) : m00{ m.m00 }, m01{ m.m01 }, m10{ m.m10 }, m11{ m.m11 } {};
		// Move constructor, the parameter must be non-const since it steals the memory of the other object.
		Matrix2x2(Matrix2x2<T>&& v) : m00{ v.m00 }, m01{ v.m01 }, m10{ v.m10 }, m11{ v.m11 } {
			v.m00 = 0;
			v.m01 = 0;
			v.m10 = 0;
			v.m11 = 0;
		};

		constexpr bool IsZero() const
		{
			return m00 == 0 && m01 == 0 && m10 == 0 && m11 == 0;
		}

		constexpr T Determinant() const
		{
			return m00 * m11 - m01 * m10;
		}

		constexpr bool IsSingular() const
		{
			return Determinant() == 0;
		}

		constexpr Matrix2x2<T> Inverse() const
		{
			CHECK(!IsSingular(), "Can't invert a singular matrix.");
			return (1 / Determinant()) * Matrix2x2<T> {m11, -m10, -m01, m11};
		}

		constexpr Matrix2x2<T> Transpose() const
		{
			return Matrix2x2<T> {m00, m01, m10, m11};
		}

		constexpr static Matrix2x2<T> Identity()
		{
			return Matrix2x2<T> {1, 0, 0, 1};
		}

		constexpr static Matrix2x2<T> Zero()
		{
			return Matrix2x2<T> {0};
		}

		constexpr T GetElement(std::size_t index_row, std::size_t index_column) const
		{
			CHECK(index_row == 0 || index_row == 1, "The row index must be either 0 or 1 for a Matrix2x2.");
			CHECK(index_column == 0 || index_column == 1, "The column index must be either 0 or 1 for a Matrix2x2.");
			if (index_row == 0 && index_column == 0)
			{
				return m00;
			}
			else if (index_row == 1 && index_column == 0)
			{
				return m10;
			}
			else if (index_row == 0 && index_column == 1)
			{
				return m01;
			}
			else
			{
				return m11;
			}
		}

		constexpr T& GetElement(std::size_t index_row, std::size_t index_column)
		{
			CHECK(index_row == 0 || index_row == 1, "The row index must be either 0 or 1 for a Matrix2x2.");
			CHECK(index_column == 0 || index_column == 1, "The column index must be either 0 or 1 for a Matrix2x2.");
			if (index_row == 0 && index_column == 0)
			{
				return m00;
			}
			else if (index_row == 1 && index_column == 0)
			{
				return m10;
			}
			else if (index_row == 0 && index_column == 1)
			{
				return m01;
			}
			else
			{
				return m11;
			}
		}

		constexpr Vector2<T> GetDiagonal() const
		{
			return Vector2<T> {m00, m11};
		}

		constexpr Matrix2x2<T>& operator=(const Matrix2x2<T>& v)
		{
			m00 = m.m00;
			m01 = m.m01;
			m10 = m.m10;
			m11 = m.m11;
			return *this;
		}

#ifdef __cpp_multidimensional_subscript
		constexpr T operator[](std::size_t index_row, std::size_t index_column) const
		{
			return GetElement(index_row, index_column);
		}

		constexpr T& operator[](std::size_t index_row, std::size_t index_column)
		{
			return GetElement(index_row, index_column);
		}
#endif

		constexpr bool operator==(const Matrix2x2<T>& m) const
		{
			return m00 == m.m00 && m01 == m.m01 && m10 == m.m10 && m11 == m.m11;
		}

		// Operator != is implicitely generated from operator ==.



		constexpr Matrix2x2<T> operator-() const
		{
			return Matrix2x2<T> {-m00, -m10, -m01, -m11};
		}

		constexpr Matrix2x2<T> operator*(T s) const
		{
			return Matrix2x2<T> {m00 * s, m10 * s, m01 * s, m11 * s};
		}

		constexpr Matrix2x2<T>& operator*=(T s)
		{
			m00 *= s;
			m01 *= s;
			m10 *= s;
			m11 *= s;
			return *this;
		}

		constexpr Matrix2x2<T> operator*(const Matrix2x2<T>& m) const
		{
			return Matrix2x2<T> {m00 * m.m00 + m01 * m.m10, m10 * m.m00 + m11 * m.m10, m00 * m.m01 + m01 * m.m11, m10 * m.m00 + m11 * m.m11};
		}

		constexpr Matrix2x2<T>& operator*=(const Matrix2x2<T>& m) const
		{
			T newM00 = m00 * m.m00 + m01 * m.m10;
			T newM10 = m10 * m.m00 + m11 * m.m10;
			T newM01 = m00 * m.m01 + m01 * m.m11;
			T newM11 = m10 * m.m00 + m11 * m.m11;
			m00 = newM00;
			m01 = newM01;
			m10 = newM10;
			m11 = newM11;
			return *this;
		}

		constexpr Vector2<T> operator*(const Vector2<T>& v) const
		{
			return Vector2<T> {m00 * v.GetX() + m01 * v.GetY(), m10 * v.GetX() + m11 * v.GetY()};
		}

		constexpr Matrix2x2<T> operator/(T s) const
		{
			CHECK(s != 0, "Can not divide by zero.");
			return Matrix2x2<T> {m00 / s, m10 / s, m01 / s, m11 / s};
		}

		constexpr Matrix2x2<T>& operator/=(T s)
		{
			CHECK(s != 0, "Can not divide by zero.");
			m00 /= s;
			m01 /= s;
			m10 /= s;
			m11 /= s;
			return *this;
		}

		constexpr Matrix2x2<T> operator+(const Matrix2x2<T>& m) const
		{
			return Matrix2x2<T> {m00 + m.m00, m10 + m.m10, m01 + m.m01, m11 + m.m11};
		}

		constexpr Matrix2x2<T>& operator+=(const Matrix2x2<T>& m)
		{
			m00 += m.m00;
			m01 += m.m01;
			m10 += m.m10;
			m11 += m.m11;
			return *this;
		}

		constexpr Matrix2x2<T> operator-(const Matrix2x2<T>& m) const
		{
			return Matrix2x2<T> {m00 - m.m00, m10 - m.m10, m01 - m.m01, m11 - m.m11};
		}

		constexpr Matrix2x2<T>& operator-=(const Matrix2x2<T>& m)
		{
			m00 -= m.m00;
			m01 -= m.m01;
			m10 -= m.m10;
			m11 -= m.m11;
			return *this;
		}
		
		friend std::ostream& operator<<(std::ostream& os, const Matrix2x2<T>& m);
			
	private:
		T m00, m01;
		T m10, m11;
	};

	using Matrix2x2f = Matrix2x2<float>;
	using Matrix2x2i = Matrix2x2<int>;
	using Matrix2x2u = Matrix2x2<unsigned int>;
	using Matrix2x2d = Matrix2x2<double>;

	template <typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	std::ostream& operator<<(std::ostream& os, const Matrix2x2<T>& m) {
		os << "Matrix2x2(" << m.m00 << ", " << m.m10 << ", " << m.m01 << ", " << m.m11 << ")";
		return os;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix2x2<T> operator+(const Matrix2x2<T>& m0, const Matrix2x2<T>& m1) {
		return m0 + m1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix2x2<T> operator-(const Matrix2x2<T>& m0, const Matrix2x2<T>& m1) {
		return m0 - m1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix2x2<T> operator*(const Matrix2x2<T>& m, const T s) {
		return m * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix2x2<T> operator*(const Matrix2x2<T>& m1, const Matrix2x2<T>& m2) {
		return m1 * m2;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector2<T> operator*(const Matrix2x2<T>& m, const Vector2<T>& v) {
		return m * v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix2x2<T> operator/(const Matrix2x2<T>& m, const T s) {
		return m / s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix2x2<T> operator*(const T s, const Matrix2x2<T>& m) {
		return m * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix2x2<T>& operator+=(Matrix2x2<T>& m0, const Matrix2x2<T>& m1) {
		m0 += m1;
		return m0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix2x2<T>& operator-=(Matrix2x2<T>& m0, const Matrix2x2<T>& m1) {
		m0 -= m1;
		return m0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix2x2<T>& operator*=(Matrix2x2<T>& m0, const Matrix2x2<T>& m1) {
		m0 *= m1;
		return m0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix2x2<T>& operator*=(Matrix2x2<T>& m, T s) {
		m *= s;
		return m;
	}



	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix2x2<T>& operator/=(Matrix2x2<T>& m, T s) {
		m /= s;
		return m;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix2x2<T> operator-(const Matrix2x2<T>& m) {
		return -m;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr bool operator==(const Matrix2x2<T>& m0, const Matrix2x2<T>& m1) {
		return m0 == m1;
	}



} // namespace PT

#endif