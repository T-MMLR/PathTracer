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
	// If is_arithmetic is false, no type will be generated (no "bool"), leading in a specialization error, making the class unusable for the type.
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	class Matrix4x4
	{
	public:
		constexpr explicit Matrix4x4() : m00{ 0 }, m01{ 0 }, m02{ 0 }, m03{ 0 }, m10{ 0 }, m11{ 0 }, m12{ 0 }, m13{ 0 }, m20{ 0 }, m21{ 0 }, m22{ 0 }, m23{ 0 }, m30{ 0 }, m31{ 0 }, m32{ 0 }, m33{ 0 } {}
		constexpr explicit Matrix4x4(T s) : m00{ s }, m01{ s }, m02{ s }, m03{ s }, m10{ s }, m11{ s }, m12{ s }, m13{ s }, m20{ s }, m21{ s }, m22{ s }, m23{ s }, m30{ s }, m31{ s }, m32{ s }, m33{ s } {}
		constexpr explicit Matrix4x4(T m00, T m10, T m20, T m30, T m01, T m11, T m21, T m31, T m02, T m12, T m22, T m32, T m03, T m13, T m23, T m33) : m00{ m00 }, m01{ m01 }, m02{ m02 }, m03{ m03 }, m10{ m10 }, m11{ m11 }, m12{ m12 }, m13{ m13 }, m20{ m20 }, m21{ m21 }, m22{ m22 }, m23{ m23 }, m30{ m30 }, m31{ m31 }, m32{ m32 }, m33{ m33 } {}
		constexpr explicit Matrix4x4(const Vector4<T>& columnA, const Vector4<T>& columnB, const Vector4<T>& columnC, const Vector4<T>& columnD) : m00{ columnA.GetX() }, m01{ columnB.GetX() }, m02{ columnC.GetX() }, m03{ columnD.GetX() }, m10{ columnA.GetY() }, m11{ columnB.GetY() }, m12{ columnC.GetY() }, m13{ columnD.GetY() }, m20{ columnA.GetZ() }, m21{ columnB.GetZ() }, m22{ columnC.GetZ() }, m23{ columnD.GetZ() }, m30{ columnA.GetW() }, m31{ columnB.GetW() }, m32{ columnC.GetW() }, m33{ columnD.GetW() } {}
		// Copy constructor
		constexpr Matrix4x4(const Matrix4x4<T>& m) : m00{ m.m00 }, m01{ m.m01 }, m02{ m.m02 }, m03{ m.m03 }, m10{ m.m10 }, m11{ m.m11 }, m12{ m.m12 }, m13{ m.m13 }, m20{ m.m20 }, m21{ m.m21 }, m22{ m.m22 }, m23{ m.m23 }, m30{ m.m30 }, m31{ m.m31 }, m32{ m.m32 }, m33{ m.m33 } {}
		// Move constructor, the parameter must be non-const since it steals the memory of the other object.
		constexpr Matrix4x4(Matrix4x4<T>&& m) : m00{ m.m00 }, m01{ m.m01 }, m02{ m.m02 }, m03{ m.m03 }, m10{ m.m10 }, m11{ m.m11 }, m12{ m.m12 }, m13{ m.m13 }, m20{ m.m20 }, m21{ m.m21 }, m22{ m.m22 }, m23{ m.m23 }, m30{ m.m30 }, m31{ m.m31 }, m32{ m.m32 }, m33{ m.m33 } {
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
		}

		constexpr bool IsZero() const
		{
			return Equals(m00, static_cast<T>(0)) && Equals(m01, static_cast<T>(0)) && Equals(m02, static_cast<T>(0)) && Equals(m03, static_cast<T>(0)) && Equals(m10, static_cast<T>(0)) && Equals(m11, static_cast<T>(0)) && Equals(m12, static_cast<T>(0)) && Equals(m13, static_cast<T>(0)) && Equals(m20, static_cast<T>(0)) && Equals(m21, static_cast<T>(0)) && RealEqul(m22, static_cast<T>(0)) && Equals(m23, static_cast<T>(0)) && Equals(m30, static_cast<T>(0)) && Equals(m31, static_cast<T>(0)) && Equals(m32, static_cast<T>(0)) && Equals(m33, static_cast<T>(0));
		}

		constexpr T Determinant() const
		{
			return m00 * (m11*m22*m33 + m12*m23*m31 + m13*m21*m32 - m13*m22*m31 - m12*m21*m33 - m11*m23*m32)
				- m10 * (m01*m22*m33 + m02*m23*m31 + m03*m21*m32 - m03*m22*m31 - m02*m21*m33 - m01*m23*m32)
				+ m20 * (m01*m12*m33 + m02*m13*m31 + m03*m11*m32 - m03*m12*m31 - m02*m11*m33 - m01*m13*m22)
				- m31 * (m01*m12*m23 + m02*m13*m21 + m03*m11*m22 - m03*m12*m21 - m02*m11*m23 - m01*m13*m22);
			/*return m00 * (m11 * m22 * m33 - m11 * m23 * m32 - m12 * m21 * m33 + m12 * m23 * m31 + m13 * m21 * m32 - m13 * m22 * m31)
				- m01 * (m10 * m22 * m33 - m10 * m23 * m32 - m12 * m20 * m33 + m12 * m23 * m30 + m13 * m20 * m32 - m13 * m22 * m30)
				+ m02 * (m10 * m21 * m33 - m10 * m23 * m31 - m11 * m20 * m33 + m11 * m23 * m30 + m13 * m20 * m31 - m13 * m21 * m30)
				- m03 * (m10 * m21 * m32 - m10 * m22 * m31 - m11 * m20 * m32 + m11 * m22 * m30 + m12 * m20 * m31 - m12 * m21 * m30);*/
		}

		constexpr bool IsSingular() const
		{
			return Equals(Determinant(), static_cast<T>(0));
		}

		constexpr Matrix4x4<T> Inverse() const
		{
			CHECK(!IsSingular(), "Can't invert a singular matrix.");
			Matrix4x4<T> adjugate{
					m11 * m22 * m33 + m12 * m23 * m31 + m13 * m21 * m32 - m13 * m22 * m31 - m12 * m21 * m33 - m11 * m23 * m32,
					-m10 * m22 * m33 - m12 * m23 * m30 - m13 * m20 * m32 + m13 * m22 * m30 + m12 * m20 * m33 + m10 * m23 * m32,
					m10 * m21 * m33 + m11 * m23 * m31 + m13 * m20 * m31 - m13 * m21 * m30 - m11 * m20 * m33 - m10 * m23 * m31,
					-m10 * m21 * m32 - m11 * m22 * m30 - m12 * m21 * m31 + m12 * m21 * m30 + m11 * m20 * m32 + m10 * m22 * m31, // First column
					-m01 * m22 * m33 - m02 * m23 * m31 - m03 * m21 * m32 + m03 * m22 * m31 + m02 * m21 * m33 + m01 * m23 * m32,
					m00 * m22 * m33 + m02 * m23 * m30 + m03 * m20 * m32 - m03 * m22 * m30 - m02 * m30 * m33 - m00 * m23 * m32,
					-m00 * m21 * m33 - m01 * m23 * m30 - m03 * m20 * m31 + m03 * m21 * m30 + m01 * m20 * m33 + m00 * m23 * m31,
					m00 * m21 * m32 + m01 * m22 * m30 + m02 * m20 * m31 - m02 * m21 * m30 - m01 * m20 * m32 - m00 * m22 * m31, // Second column
					m01 * m12 * m33 + m02 * m13 * m31 + m03 * m11 * m32 - m03 * m12 * m31 - m02 * m11 * m33 - m01 * m13 * m32,
					-m00 * m12 * m33 - m02 * m13 * m30 - m03 * m10 * m32 + m03 * m12 * m30 + m02 * m10 * m33 + m00 * m13 * m32,
					m00 * m11 * m33 + m01 * m13 * m30 + m03 * m10 * m31 - m03 * m11 * m30 - m01 * m10 * m33 - m00 * m13 * m31,
					-m00 * m11 * m32 - m01 * m12 * m30 - m02 * m10 * m31 + m02 * m11 * m30 + m01 * m10 * m32 + m00 * m12 * m31, // Third column
					-m01 * m12 * m23 - m02 * m13 * m21 - m03 * m11 * m22 + m03 * m12 * m21 + m02 * m11 * m23 + m01 * m13 * m22,
					m00 * m12 * m23 + m02 * m13 * m20 + m03 * m10 * m22 - m03 * m12 * m20 - m02 * m10 * m23 - m00 * m13 * m22,
					-m00 * m11 * m23 - m01 * m13 * m20 - m03 * m10 * m21 + m03 * m11 * m20 + m01 * m10 * m23 + m00 * m13 * m21,
					m00 * m11 * m22 + m01 * m12 * m20 + m02 * m10 * m21 - m02 * m11 * m20 - m01 * m10 * m22 - m00 * m12 * m21, // Fourth column
			};
			return (1 / Determinant()) * adjugate;
		}

		constexpr Matrix4x4<T> Transpose() const
		{
			return Matrix4x4<T> {m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33};
		}

		constexpr static Matrix4x4<T> Identity()
		{
			return Matrix4x4<T> {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
		}

		constexpr static Matrix4x4<T> Zero()
		{
			return Matrix4x4<T> {0};
		}

		constexpr T GetElement(std::size_t index_row, std::size_t index_column) const
		{
			CHECK(index_row == 0 || index_row == 1 || index_row == 2 || index_row == 3, "The row index must be either 0, 1, 2 or 3 for a Matrix4x4.");
			CHECK(index_column == 0 || index_column == 1 || index_column == 2 || index_column == 3, "The column index must be either 0, 1, 2 or 3 for a Matrix4x4.");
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
			else if (index_row == 3 && index_column == 0)
			{
				return m30;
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
			else if (index_row == 3 && index_column == 1)
			{
				return m31;
			}
			else if (index_row == 0 && index_column == 2)
			{
				return m02;
			}
			else if (index_row == 1 && index_column == 2)
			{
				return m12;
			}
			else if (index_row == 2 && index_column == 2)
			{
				return m22;
			}
			else if (index_row == 3 && index_column == 2)
			{
				return m32;
			}
			else if (index_row == 0 && index_column == 3)
			{
				return m03;
			}
			else if (index_row == 1 && index_column == 3)
			{
				return m13;
			}
			else if (index_row == 2 && index_column == 3)
			{
				return m23;
			}
			else
			{
				return m33;
			}
		}

		constexpr T& GetElement(std::size_t index_row, std::size_t index_column)
		{
			CHECK(index_row == 0 || index_row == 1 || index_row == 2 || index_row == 3, "The row index must be either 0, 1, 2 or 3 for a Matrix4x4.");
			CHECK(index_column == 0 || index_column == 1 || index_column == 2 || index_column == 3, "The column index must be either 0, 1, 2 or 3 for a Matrix4x4.");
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
			else if (index_row == 3 && index_column == 0)
			{
				return m30;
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
			else if (index_row == 3 && index_column == 1)
			{
				return m31;
			}
			else if (index_row == 0 && index_column == 2)
			{
				return m02;
			}
			else if (index_row == 1 && index_column == 2)
			{
				return m12;
			}
			else if (index_row == 2 && index_column == 2)
			{
				return m22;
			}
			else if (index_row == 3 && index_column == 2)
			{
				return m32;
			}
			else if (index_row == 0 && index_column == 3)
			{
				return m03;
			}
			else if (index_row == 1 && index_column == 3)
			{
				return m13;
			}
			else if (index_row == 2 && index_column == 3)
			{
				return m23;
			}
			else
			{
				return m33;
			}
		}

		[[nodiscard]] constexpr Vector4<T> GetDiagonal() const
		{
			return Vector4<T> {m00, m11, m22, m33};
		}

		constexpr Matrix4x4<T>& operator=(const Matrix4x4<T>& m)
		{
			m00 = m.m00;
			m01 = m.m01;
			m02 = m.m02;
			m03 = m.m03;
			m10 = m.m10;
			m11 = m.m11;
			m12 = m.m12;
			m13 = m.m13;
			m20 = m.m20;
			m21 = m.m21;
			m22 = m.m22;
			m23 = m.m23;
			m30 = m.m30;
			m31 = m.m31;
			m32 = m.m32;
			m33 = m.m33;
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

		constexpr bool operator==(const Matrix4x4<T>& m) const
		{
			return Equals(m00, m.m00) && Equals(m01, m.m01) && Equals(m02, m.m02) && Equals(m03, m.m03) && Equals(m10, m.m10) && Equals(m11, m.m11) && Equals(m12, m.m12) && Equals(m13, m.m13) && Equals(m20, m.m20) && Equals(m21, m.m21) && Equals(m22, m.m22) && Equals(m23, m.m23) && Equals(m30, m.m30) && Equals(m31, m.m31) && Equals(m32, m.m32) && Equals(m33, m.m33);
		}

		// Operator != is implicitly generated from operator ==.



		constexpr Matrix4x4<T> operator-() const
		{
			return Matrix4x4<T> {-m00, -m10, -m20, -m30, -m01, -m11, -m21, -m31, -m02, -m12, -m22, -m32, -m03, -m13, -m23, -m33};
		}

		constexpr Matrix4x4<T> operator*(T s) const
		{
			return Matrix4x4<T> {m00 * s, m10 * s, m20 * s, m30 * s, m01 * s, m11 * s, m21 * s, m31 * s, m02 * s, m12 * s, m22 * s, m32 * s, m03 * s, m13 * s, m23 * s, m33 * s};
		}

		constexpr Matrix4x4<T>& operator*=(T s)
		{
			m00 *= s;
			m01 *= s;
			m02 *= s;
			m03 *= s;
			m10 *= s;
			m11 *= s;
			m12 *= s;
			m13 *= s;
			m20 *= s;
			m21 *= s;
			m22 *= s;
			m23 *= s;
			m30 *= s;
			m31 *= s;
			m32 *= s;
			m33 *= s;
			return *this;
		}

		constexpr Matrix4x4<T> operator*(const Matrix4x4<T>& m) const
		{
			return Matrix4x4<T> {
				{m00 * m.m00 + m01 * m.m10 + m02 * m.m20 + m03 * m.m30, m10 * m.m00 + m11 * m.m10 + m12 * m.m20 + m13 * m.m30, m20 * m.m00 + m21 * m.m10 + m22 * m.m20 + m23 * m.m30, m30 * m.m00 + m31 * m.m10 + m32 * m.m20 + m33 * m.m30}, // First column
				{m00 * m.m01 + m01 * m.m11 + m02 * m.m21 + m03 * m.m31, m10 * m.m01 + m11 * m.m11 + m12 * m.m21 + m13 * m.m31, m20 * m.m01 + m21 * m.m11 + m22 * m.m21 + m23 * m.m31, m30 * m.m01 + m31 * m.m11 + m32 * m.m21 + m33 * m.m31}, // Second column
				{m00 * m.m02 + m01 * m.m12 + m02 * m.m22 + m03 * m.m32, m10 * m.m02 + m11 * m.m12 + m12 * m.m22 + m13 * m.m32, m20 * m.m02 + m21 * m.m12 + m22 * m.m22 + m23 * m.m32, m30 * m.m02 + m31 * m.m12 + m32 * m.m22 + m33 * m.m32}, // Third column
				{m00 * m.m03 + m01 * m.m13 + m02 * m.m23 + m03 * m.m33, m10 * m.m03 + m11 * m.m13 + m12 * m.m23 + m13 * m.m33, m20 * m.m03 + m21 * m.m13 + m22 * m.m23 + m23 * m.m33, m30 * m.m03 + m31 * m.m30 + m32 * m.m23 + m33 * m.m33}, // Fourth column
			};
		}

		constexpr Matrix4x4<T>& operator*=(const Matrix4x4<T>& m)
		{
			T newM00 = m00 * m.m00 + m01 * m.m10 + m02 * m.m20 + m03 * m.m30;
			T newM10 = m10 * m.m00 + m11 * m.m10 + m12 * m.m20 + m13 * m.m30;
			T newM20 = m20 * m.m00 + m21 * m.m10 + m22 * m.m20 + m23 * m.m30;
			T newM30 = m30 * m.m00 + m31 * m.m10 + m32 * m.m20 + m33 * m.m30;
			T newM01 = m00 * m.m01 + m01 * m.m11 + m02 * m.m21 + m03 * m.m31;
			T newM11 = m10 * m.m01 + m11 * m.m11 + m12 * m.m21 + m13 * m.m31;
			T newM21 = m20 * m.m01 + m21 * m.m11 + m22 * m.m21 + m23 * m.m31;
			T newM31 = m30 * m.m01 + m31 * m.m11 + m32 * m.m21 + m33 * m.m31;
			T newM02 = m00 * m.m02 + m01 * m.m12 + m02 * m.m22 + m03 * m.m32;
			T newM12 = m10 * m.m02 + m11 * m.m12 + m12 * m.m22 + m13 * m.m32;
			T newM22 = m20 * m.m02 + m21 * m.m12 + m22 * m.m22 + m23 * m.m32;
			T newM32 = m30 * m.m02 + m31 * m.m12 + m32 * m.m22 + m33 * m.m32;
			T newM03 = m00 * m.m03 + m01 * m.m13 + m02 * m.m23 + m03 * m.m33;
			T newM13 = m10 * m.m03 + m11 * m.m13 + m12 * m.m23 + m13 * m.m33;
			T newM23 = m20 * m.m03 + m21 * m.m13 + m22 * m.m23 + m23 * m.m33;
			T newM33 = m30 * m.m03 + m31 * m.m30 + m32 * m.m23 + m33 * m.m33;
			m00 = newM00;
			m01 = newM01;
			m02 = newM02;
			m03 = newM03;
			m10 = newM10;
			m11 = newM11;
			m12 = newM12;
			m13 = newM13;
			m20 = newM20;
			m21 = newM21;
			m22 = newM22;
			m23 = newM23;
			m30 = newM30;
			m31 = newM31;
			m32 = newM32;
			m33 = newM33;
			return *this;
		}

		constexpr Vector4<T> operator*(const Vector4<T>& v) const
		{
			return Vector4<T> {m00* v.GetX() + m01 * v.GetY() + m02 * v.GetZ() + m03 * v.GetW(), m10* v.GetX() + m11 * v.GetY() + m12 * v.GetZ() + m13 * v.GetW(), m20* v.GetX() + m21 * v.GetY() + m22 * v.GetZ() + m23 * v.GetW(), m30 * v.GetX() + m31 * v.GetY() + m32 * v.GetZ() + m33 * v.GetW()};
		}

		// TODO : add TransformNormal
		constexpr Vector3<T> Transform(const Vector3<T>& v, bool applyTranslation = true) const
		{
			Vector4<T> result;
			if (applyTranslation)
			{
				// TODO : optimize this, either by manually computing 3x3 transformation or by optimizing the constructor
				result = *this * Vector4<T>{v, 1};
			}
			else
			{
				result = *this * Vector4<T>{v, 0};
			}
			return Vector3<T>{result.GetX(), result.GetY(), result.GetZ()};
		}

		constexpr Matrix4x4<T> operator/(T s) const
		{
			CHECK(!Equals(s, static_cast<T>(0)), "Can not divide by zero.");
			return Matrix4x4<T> {m00 / s, m10 / s, m20 / s, m30 / s, m01 / s, m11 / s, m21 / s, m31 / s, m02 / s, m12 / s, m22 / s, m32 / s, m03 / s, m13 / s, m23 / s, m33 / s};
		}

		constexpr Matrix4x4<T>& operator/=(T s)
		{
			CHECK(!Equals(s, static_cast<T>(0)), "Can not divide by zero.");
			m00 /= s;
			m01 /= s;
			m02 /= s;
			m03 /= s;
			m10 /= s;
			m11 /= s;
			m12 /= s;
			m13 /= s;
			m20 /= s;
			m21 /= s;
			m22 /= s;
			m23 /= s;
			m03 /= s;
			m13 /= s;
			m23 /= s;
			m33 /= s;
			return *this;
		}

		constexpr Matrix4x4<T> operator+(const Matrix4x4<T>& m) const
		{
			return Matrix4x4<T> {m00 + m.m00, m10 + m.m10, m20 + m.m20, m30 + m.m30, m01 + m.m01, m11 + m.m11, m21 + m.m21, m31 + m.m31, m02 + m.m02, m12 + m.m12, m22 + m.m22, m32 + m.m32, m03 + m.m03, m13 + m.m13, m23 + m.m23, m33 + m.m33 };
		}

		constexpr Matrix4x4<T>& operator+=(const Matrix4x4<T>& m)
		{
			m00 += m.m00;
			m01 += m.m01;
			m02 += m.m02;
			m03 += m.m03;
			m10 += m.m10;
			m11 += m.m11;
			m12 += m.m12;
			m13 += m.m13;
			m20 += m.m20;
			m21 += m.m21;
			m22 += m.m22;
			m23 += m.m23;
			m30 += m.m30;
			m31 += m.m31;
			m32 += m.m32;
			m33 += m.m33;
			return *this;
		}

		constexpr Matrix4x4<T> operator-(const Matrix4x4<T>& m) const
		{
			return Matrix4x4<T> {m00 - m.m00, m10 - m.m10, m20 - m.m20, m30 - m.m30, m01 - m.m01, m11 - m.m11, m21 - m.m21, m31 - m.m31 , m02 - m.m02, m12 - m.m12, m22 - m.m22, m32 - m.m32, m03 - m.m03, m13 - m.m13, m23 - m.m23, m33 - m.m33};
		}

		constexpr Matrix4x4<T>& operator-=(const Matrix4x4<T>& m)
		{
			m00 -= m.m00;
			m01 -= m.m01;
			m02 -= m.m02;
			m03 -= m.m03;
			m10 -= m.m10;
			m11 -= m.m11;
			m12 -= m.m12;
			m13 -= m.m13;
			m20 -= m.m20;
			m21 -= m.m21;
			m22 -= m.m22;
			m23 -= m.m23;
			m30 -= m.m30;
			m31 -= m.m31;
			m32 -= m.m32;
			m33 -= m.m33;
			return *this;
		}

		static Matrix4x4<T> CreatePerspectiveMatrix(T nearPlaneDistance, T farPlaneDistance, T horizontalFovDegrees, T aspectRatio)
		{
			// 1/tan = cot
			T s = 1 / tan(DegToRad(horizontalFovDegrees / 2));
			/*// https://solarianprogrammer.com/2013/05/22/opengl-101-matrices-projection-view-model/
			T top = nearPlaneDistance * std::tan(DegToRad(horizontalFovDegrees / 2));
			T bottom = -top;
			// T right = top * aspectRatio;
			T right = (width * (top - bottom)) / height;
			T left = -right;*/
			return Matrix4x4<T> {
				{s / aspectRatio, 0, 0, 0}, // First column
				{0, s, 0, 0}, // Second column
				{0, 0, farPlaneDistance / (nearPlaneDistance- farPlaneDistance), (farPlaneDistance * nearPlaneDistance) / (nearPlaneDistance - farPlaneDistance) }, // Third column
				{0, 0, -1, 0}, // Fourth column
			};
		}
		
		template <typename U, std::enable_if_t<std::is_arithmetic_v<U>, bool>>
		friend std::ostream& operator<<(std::ostream& os, const Matrix4x4<U>& m);
			
	private:
		T m00, m01, m02, m03;
		T m10, m11, m12, m13;
		T m20, m21, m22, m23;
		T m30, m31, m32, m33;
	};

	using Matrix4x4f = Matrix4x4<float>;
	using Matrix4x4i = Matrix4x4<int>;
	using Matrix4x4u = Matrix4x4<unsigned int>;
	using Matrix4x4d = Matrix4x4<double>;

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	std::ostream& operator<<(std::ostream& os, const Matrix4x4<T>& m) {
		os << "Matrix4x4(" << m.m00 << ", " << m.m10 << ", " << m.m20 << ", " << m.m30 << "| " << m.m01 << ", " << m.m11 << ", " << m.m21 << ", " << m.m31 << "| " << m.m02 << ", " << m.m12 << ", " << m.m22 << ", " << m.m32 << "| " << m.m03 << ", " << m.m13 << ", " << m.m23 << ", " << m.m33 << ")";
		return os;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Matrix4x4<T> operator+(const Matrix4x4<T>& m0, const Matrix4x4<T>& m1) {
		return m0 + m1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Matrix4x4<T> operator-(const Matrix4x4<T>& m0, const Matrix4x4<T>& m1) {
		return m0 - m1;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Matrix4x4<T> operator*(const Matrix4x4<T>& m, const T s) {
		return m * s;
	}
	
	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Vector4<T> operator*(const Matrix4x4<T>& m, const Vector4<T>& v) {
		return m * v;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Matrix4x4<T> operator/(const Matrix4x4<T>& m, const T s) {
		return m / s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Matrix4x4<T> operator*(const T s, const Matrix4x4<T>& m) {
		return m * s;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Matrix4x4<T>& operator+=(Matrix4x4<T>& m0, const Matrix4x4<T>& m1) {
		m0 += m1;
		return m0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Matrix4x4<T>& operator-=(Matrix4x4<T>& m0, const Matrix4x4<T>& m1) {
		m0 -= m1;
		return m0;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Matrix4x4<T>& operator*=(Matrix4x4<T>& m, T s) {
		m *= s;
		return m;
	}



	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Matrix4x4<T>& operator/=(Matrix4x4<T>& m, T s) {
		m /= s;
		return m;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Matrix4x4<T> operator-(const Matrix4x4<T>& m) {
		return -m;
	}

	template<typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr bool operator==(const Matrix4x4<T>& m0, const Matrix4x4<T>& m1) {
		return m0 == m1;
	}

} // namespace PT

#endif