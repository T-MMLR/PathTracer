#ifndef PT_MATRIX_4_H
#define PT_MATRIX_4_H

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
	class Matrix4x4
	{
	public:
		explicit Matrix4x4() : m00{ 0 }, m01{ 0 }, m02{ 0 }, m03{ 0 }, m10{ 0 }, m11{ 0 }, m12{ 0 }, m13{ 0 }, m20{ 0 }, m21{ 0 }, m22{ 0 }, m23{ 0 }, m30{ 0 }, m31{ 0 }, m32{ 0 }, m33{ 0 } {};
		explicit Matrix4x4(T s) : m00{ s }, m01{ s }, m02{ s }, m03{ s }, m10{ s }, m11{ s }, m12{ s }, m13{ s }, m20{ s }, m21{ s }, m22{ s }, m23{ s }, m30{ s }, m31{ s }, m32{ s }, m33{ s } {};
		Matrix4x4(T m00, T m10, T m20, T m30, T m01, T m11, T m21, T m31, T m02, T m12, T m22, T m32, T m03, T m13, T m23, T m33) : m00{ m00 }, m01{ m01 }, m02{ m02 }, m03{ m03 }, m10{ m10 }, m11{ m11 }, m12{ m12 }, m13{ m13 }, m20{ m20 }, m21{ m21 }, m22{ m22 }, m23{ m23 }, m30{ m30 }, m31{ m31 }, m32{ m32 }, m33{ m33 } {};
		// TODO : implement Vector4
		// Matrix3x3(const Vector3<T>& columnA, const Vector3<T>& columnB, const Vector3<T>& columnC) : m00{ columnA.GetX() }, m01{ columnB.GetX() }, m02{ columnC.GetX() }, m10{ columnA.GetY() }, m11{ columnB.GetY() }, m12{ columnC.GetY() }, m20{ columnA.GetZ() }, m21{ columnB.GetZ() }, m22{ columnC.GetZ() } {};
		// Copy constructor
		Matrix4x4(const Matrix4x4<T>& m) : m00{ m.m00 }, m01{ m.m01 }, m02{ m.m02 }, m03{ m.m03 }, m10{ m.m10 }, m11{ m.m11 }, m12{ m.m12 }, m13{ m.m13 }, m20{ m.m20 }, m21{ m.m21 }, m22{ m.m22 }, m23{ m.m23 }, m30{ m.m30 }, m31{ m.m31 }, m32{ m.m32 }, m33{ m.m33 } {};
		// Move constructor, the parameter must be non-const since it steals the memory of the other object.
		Matrix4x4(Matrix4x4<T>&& m) : : m00{ m.m00 }, m01{ m.m01 }, m02{ m.m02 }, m03{ m.m03 }, m10{ m.m10 }, m11{ m.m11 }, m12{ m.m12 }, m13{ m.m13 }, m20{ m.m20 }, m21{ m.m21 }, m22{ m.m22 }, m23{ m.m23 }, m30{ m.m30 }, m31{ m.m31 }, m32{ m.m32 }, m33{ m.m33 } {
			m.m00 = 0;
			m.m01 = 0;
			m.m02 = 0;
			m.m03 = 0;
			m.m10 = 0;
			m.m11 = 0;
			m.m12 = 0;
			m.m13 = 0;
			m.m20 = 0;
			m.m21 = 0;
			m.m22 = 0;
			m.m23 = 0;
			m.m30 = 0;
			m.m31 = 0;
			m.m32 = 0;
			m.m33 = 0;
		};

		constexpr bool IsZero() const
		{
			return m00 == 0 && m01 == 0 && m02 == 0 && m03 == 0 && m10 == 0 && m11 == 0 && m12 == 0 && m13 == 0 && m20 == 0 && m21 == 0 && m22 == 0 && m23 == 0 && m30 == 0 && m31 == 0 && m32 == 0 && m33 == 0;
		}

		constexpr T Determinant() const
		{
			return m00 * (m11*m22*m33 + m12*m23*m31 + m13*m21*m32 - m13*m22*m31 - m12*m21*m33 - m11*m23*m32)
				- m10 * (m01*m22*m33 + m02*m23*m31 + m03*m21*m32 - m03*m22*m31 - m02*m21*m33 - m01*m23*m32)
				+ m20 * (m01*m12*m33 + m02*m13*m31 + m03*m11*m32 - m03*m12*m31 - m02*m11*m33 - m01*m13*m22)
				- m31 * (m01*m12*m23 + m02*m13*m21 + m03*m11*m22 - m03*m12*m21 - m02*m11*m23 - m01*m13*m22);
		}

		constexpr bool IsSingular() const
		{
			return Determinant() == 0;
		}

		constexpr Matrix4x4<T> Inverse() const
		{
			CHECK(!IsSingular(), "Can't invert a singular matrix.");
			Matrix3x3<T> adjugate{
				{m11 * m22 - m12 * m21, m12 * m20 - m10 * m22, m10 * m21 - m11 * m20}, // First column
				{m02 * m20 - m02 * m22, m00 * m22 - m02 * m20, m01 * m20 - m00 * m21}, // Second column
				{m01 * m12 - m02 * m11, m02 * m10 - m00 * m12, m00 * m11 - m01 * m10}, // Third column
			};
			return (1 / Determinant()) * adjugate;
		}

		constexpr Matrix3x3<T> Transpose() const
		{
			return Matrix3x3<T> {m00, m01, m02, m10, m11, m12, m20, m21, m22};
		}

		constexpr static Matrix3x3<T> Identity()
		{
			return Matrix3x3<T> {1, 0, 0, 0, 1, 0, 0, 0, 1};
		}

		constexpr static Matrix3x3<T> Zero()
		{
			return Matrix3x3<T> {0};
		}

		constexpr T GetElement(std::size_t index_row, std::size_t index_column) const
		{
			CHECK(index_row == 0 || index_row == 1 || index_row == 2, "The row index must be either 0, 1 or 2 for a Matrix3x3.");
			CHECK(index_column == 0 || index_column == 1 || index_column == 2, "The column index must be either 0, 1 or 2 for a Matrix3x3.");
			if (index_row == 0 && index_column == 0)
			{
				return m00;
			}
			else if (index_row == 1 && index_column == 0)
			{
				return m10;
			}
			else if (index_row == 2 && index_column == 0)
			{
				return m20;
			}
			else if (index_row == 0 && index_column == 1)
			{
				return m01;
			}
			else if (index_row == 1 && index_column == 1)
			{
				return m11;
			}
			else if (index_row == 2 && index_column == 1)
			{
				return m21;
			}
			else if (index_row == 0 && index_column == 2)
			{
				return m02;
			}
			else if (index_row == 1 && index_column == 2)
			{
				return m12;
			}
			else
			{
				return m22;
			}
		}

		constexpr T& GetElement(std::size_t index_row, std::size_t index_column)
		{
			CHECK(index_row == 0 || index_row == 1 || index_row == 2, "The row index must be either 0, 1 or 2 for a Matrix3x3.");
			CHECK(index_column == 0 || index_column == 1 || index_column == 2, "The column index must be either 0, 1 or 2 for a Matrix3x3.");
			if (index_row == 0 && index_column == 0)
			{
				return m00;
			}
			else if (index_row == 1 && index_column == 0)
			{
				return m10;
			}
			else if (index_row == 2 && index_column == 0)
			{
				return m20;
			}
			else if (index_row == 0 && index_column == 1)
			{
				return m01;
			}
			else if (index_row == 1 && index_column == 1)
			{
				return m11;
			}
			else if (index_row == 2 && index_column == 1)
			{
				return m21;
			}
			else if (index_row == 0 && index_column == 2)
			{
				return m02;
			}
			else if (index_row == 1 && index_column == 2)
			{
				return m12;
			}
			else
			{
				return m22;
			}
		}

		constexpr Vector3<T> GetDiagonal() const
		{
			return Vector3<T> {m00, m11, m22};
		}

		constexpr Matrix3x3<T>& operator=(const Matrix3x3<T>& m)
		{
			m00 = m.m00;
			m01 = m.m01;
			m02 = m.m02;
			m10 = m.m10;
			m11 = m.m11;
			m12 = m.m12;
			m20 = m.m20;
			m21 = m.m21;
			m22 = m.m22;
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

		constexpr bool operator==(const Matrix3x3<T>& m) const
		{
			return m00 == m.m00 && m01 == m.m01 && m02 == m.m02 && m10 == m.m10 && m11 == m.m11 && m12 == m.m12 && m20 == m.m20 && m21 == m.m21 && m22 == m.m22;
		}

		// Operator != is implicitely generated from operator ==.



		constexpr Matrix3x3<T> operator-() const
		{
			return Matrix3x3<T> {-m00, -m10, -m20, -m01, -m11, -m21, -m02, -m12, -m22};
		}

		constexpr Matrix3x3<T> operator*(T s) const
		{
			return Matrix3x3<T> {m00 * s, m10 * s, m20 * s, m01 * s, m11 * s, m21 * s, m02 * s, m12 * s, m22 * s};
		}

		constexpr Matrix3x3<T>& operator*=(T s)
		{
			m00 *= s;
			m01 *= s;
			m02 *= s;
			m10 *= s;
			m11 *= s;
			m12 *= s;
			m20 *= s;
			m21 *= s;
			m22 *= s;
			return *this;
		}

		constexpr Matrix3x3<T> operator*(const Matrix3x3<T>& m) const
		{
			return Matrix3x3<T> {
				{m00 * m.m00 + m01 * m.m01 + m02 * m.m02, m10 * m.m00 + m11 * m.m10 + m12 * m.m20, m20 * m.m00 + m21 * m.m10 + m22 * m.m20}, // First column
				{m00 * m.m01 + m01 * m.m11 + m02 * m.m21, m10 * m.m01 + m11 * m.m11 + m12 * m.m21, m20 * m.m01 + m21 * m.m11 + m22 * m.m21}, // Second column
				{m00 * m.m02 + m01 * m.m12 + m02 * m.m22, m10 * m.m02 + m11 * m.m12 + m12 * m.m22, m20 * m.m02 + m21 * m.m12 + m22 * m.m22}, // Third column
			};
		}

		constexpr Matrix3x3<T>& operator*=(const Matrix3x3<T>& m) const
		{
			T newM00 = m00 * m.m00 + m01 * m.m01 + m02 * m.m02;
			T newM10 = m10 * m.m00 + m11 * m.m10 + m12 * m.m20;
			T newM20 = m20 * m.m00 + m21 * m.m10 + m22 * m.m20;
			T newM01 = m00 * m.m01 + m01 * m.m11 + m02 * m.m21;
			T newM11 = m10 * m.m01 + m11 * m.m11 + m12 * m.m21;
			T newM21 = m20 * m.m01 + m21 * m.m11 + m22 * m.m21;
			T newM02 = m00 * m.m02 + m01 * m.m12 + m02 * m.m22;
			T newM12 = m10 * m.m02 + m11 * m.m12 + m12 * m.m22;
			T newM22 = m20 * m.m02 + m21 * m.m12 + m22 * m.m22;
			return *this;
		}

		constexpr Vector3<T> operator*(const Vector3<T>& v) const
		{
			return Vector3<T> {m00 * v.GetX() + m01 * v.GetY() + m02 * v.GetZ(), m10 * v.GetX() + m11 * v.GetY() + m12 * v.GetZ(), m10 * v.GetX() + m11 * v.GetY() + m12 * v.GetZ(), m20 * v.GetX() + m21 * v.GetY() + m22 * v.GetZ()};
		}

		constexpr Matrix3x3<T> operator/(T s) const
		{
			CHECK(s != 0, "Can not divide by zero.");
			return Matrix3x3<T> {m00 / s, m10 / s, m20 / s, m01 / s, m11 / s, m21 / s, m02 / s, m12 / s, m22 / s};
		}

		constexpr Matrix3x3<T>& operator/=(T s)
		{
			CHECK(s != 0, "Can not divide by zero.");
			m00 /= s;
			m01 /= s;
			m02 /= s;
			m10 /= s;
			m11 /= s;
			m12 /= s;
			m20 /= s;
			m21 /= s;
			m22 /= s;
			return *this;
		}

		constexpr Matrix3x3<T> operator+(const Matrix3x3<T>& m) const
		{
			return Matrix3x3<T> {m00 + m.m00, m10 + m.m10, m20 + m.m20, m01 + m.m01, m11 + m.m11, m21 + m.m21, m02 + m.m02, m12 + m.m12, m22 + m.m22};
		}

		constexpr Matrix3x3<T>& operator+=(const Matrix3x3<T>& m)
		{
			m00 += m.m00;
			m01 += m.m01;
			m02 += m.m02;
			m10 += m.m10;
			m11 += m.m11;
			m12 += m.m12;
			m20 += m.m20;
			m21 += m.m21;
			m22 += m.m22;
			return *this;
		}

		constexpr Matrix3x3<T> operator-(const Matrix3x3<T>& m) const
		{
			return Matrix3x3<T> {m00 - m.m00, m10 - m.m10, m20 - m.m20, m01 - m.m01, m11 - m.m11, m21 - m.m21, m02 - m.m02, m12 - m.m12, m22 - m.m22};
		}

		constexpr Matrix3x3<T>& operator-=(const Matrix3x3<T>& m)
		{
			m00 -= m.m00;
			m01 -= m.m01;
			m02 -= m.m02;
			m10 -= m.m10;
			m11 -= m.m11;
			m12 -= m.m12;
			m20 -= m.m20;
			m21 -= m.m21;
			m22 -= m.m22;
			return *this;
		}
		
		template <typename U, std::enable_if_t<std::is_arithmetic<U>::value, bool>>
		friend std::ostream& operator<<(std::ostream& os, const Matrix3x3<U>& m);
			
	private:
		T m00, m01, m02, m03;
		T m10, m11, m12, m13;
		T m20, m21, m22, m23;
		T m30, m31, m32, m33;
	};

	using Matrix3x3f = Matrix3x3<float>;
	using Matrix3x3i = Matrix3x3<int>;
	using Matrix3x3u = Matrix3x3<unsigned int>;
	using Matrix3x3d = Matrix3x3<double>;

	template <typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	std::ostream& operator<<(std::ostream& os, const Matrix3x3<T>& m) {
		os << "Matrix3x3(" << m.m00 << ", " << m.m10 << ", " << m.m20 << ", " << m.m01 << ", " << m.m11 << ", " << m.m21 << ", " << m.m02 << ", " << m.m12 << ", " << m.m22 << ")";
		return os;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix3x3<T> operator+(const Matrix3x3<T>& m0, const Matrix3x3<T>& m1) {
		return m0 + m1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix3x3<T> operator-(const Matrix3x3<T>& m0, const Matrix3x3<T>& m1) {
		return m0 - m1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix3x3<T> operator*(const Matrix3x3<T>& m, const T s) {
		return m * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Vector3<T> operator*(const Matrix3x3<T>& m, const Vector3<T>& v) {
		return m * v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix3x3<T> operator/(const Matrix3x3<T>& m, const T s) {
		return m / s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix3x3<T> operator*(const T s, const Matrix3x3<T>& m) {
		return m * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix3x3<T>& operator+=(Matrix3x3<T>& m0, const Matrix3x3<T>& m1) {
		m0 += m1;
		return m0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix3x3<T>& operator-=(Matrix3x3<T>& m0, const Matrix3x3<T>& m1) {
		m0 -= m1;
		return m0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix3x3<T>& operator*=(Matrix3x3<T>& m, T s) {
		m *= s;
		return m;
	}



	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix3x3<T>& operator/=(Matrix3x3<T>& m, T s) {
		m /= s;
		return m;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr Matrix3x3<T> operator-(const Matrix3x3<T>& m) {
		return -m;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic<T>::value, bool> = true>
	constexpr bool operator==(const Matrix3x3<T>& m0, const Matrix3x3<T>& m1) {
		return m0 == m1;
	}

} // namespace PT

#endif