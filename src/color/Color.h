#ifndef PT_COLOR_H
#define PT_COLOR_H

#pragma once

#include <type_traits> // std::enable_if_t, std::is_floating_point_v
#include <cstdint>

#include "math/vector.h"
#include "color/CIE.h"
#include "color/RGBUtil.h"

namespace PT
{
	class SRGB255Color;

	class RGB255Color
	{
	public:
		constexpr explicit RGB255Color(uint8_t r, uint8_t g, uint8_t b);
		template<typename T>
		constexpr explicit RGB255Color(const Vector3<T>& linearRgb255);
		constexpr explicit RGB255Color(const SRGB255Color& sRgbColor);

		template<typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
		constexpr Vector3<T> To01() const;
		template<typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
		constexpr Vector3<T> ToXYZ() const;

		template<typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
		constexpr static RGB255Color From01(const Vector3<T>& linRgb01);

		uint8_t r;
		uint8_t g;
		uint8_t b;
	};

	template <typename T>
	constexpr RGB255Color::RGB255Color(const Vector3<T>& linearRgb255)
	{
		CHECK(linearRgb255.GetX() >= 0 && linearRgb255.GetX() <= 255, "The R component of the vector (x) is not within [0 ; 255].");
		CHECK(linearRgb255.GetY() >= 0 && linearRgb255.GetY() <= 255, "The G component of the vector (y) is not within [0 ; 255].");
		CHECK(linearRgb255.GetZ() >= 0 && linearRgb255.GetZ() <= 255, "The B component of the vector (z) is not within [0 ; 255].");
		r = static_cast<uint8_t>(linearRgb255.GetX());
		g = static_cast<uint8_t>(linearRgb255.GetY());
		b = static_cast<uint8_t>(linearRgb255.GetZ());
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool>>
	constexpr Vector3<T> RGB255Color::To01() const
	{
		return Vector3<T> { Saturate(static_cast<T>(r / static_cast<T>(255))), Saturate(static_cast<T>(g / static_cast<T>(255))), Saturate(static_cast<T>(b / static_cast<T>(255)))};
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool>>
	constexpr Vector3<T> RGB255Color::ToXYZ() const
	{
		return LinearRGBToXYZ(To01<T>());
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool>>
	constexpr RGB255Color RGB255Color::From01(const Vector3<T>& linRgb01)
	{
		CHECK(linRgb01.GetX() >= 0 && linRgb01.GetX() <= 1, "The R component of the vector (x) is not within [0 ; 1].");
		CHECK(linRgb01.GetY() >= 0 && linRgb01.GetY() <= 1, "The G component of the vector (y) is not within [0 ; 1].");
		CHECK(linRgb01.GetZ() >= 0 && linRgb01.GetZ() <= 1, "The B component of the vector (z) is not within [0 ; 1].");
		return RGB255Color{ Clamp(static_cast<uint8_t>(linRgb01.GetX() * 255), 0, 255), Clamp(static_cast<uint8_t>(linRgb01.GetY() * 255), 0, 255), Clamp(static_cast<uint8_t>(linRgb01.GetZ() * 255), 0, 255) };
	}

	class SRGB255Color
	{
	public:
		constexpr explicit SRGB255Color(uint8_t r, uint8_t g, uint8_t b);
		template<typename T>
		constexpr explicit SRGB255Color(const Vector3<T>& sRgb255);
		constexpr explicit SRGB255Color(const RGB255Color& linearColor);

		template<typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
		constexpr Vector3<T> To01() const;
		template<typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
		constexpr Vector3<T> ToXYZ() const;

		template<typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
		constexpr static SRGB255Color From01(const Vector3<T>& sRgb01);

		uint8_t r;
		uint8_t g;
		uint8_t b;
	};

	template <typename T>
	constexpr SRGB255Color::SRGB255Color(const Vector3<T>& sRgb255)
	{
		CHECK(sRgb255.GetX() >= 0 && sRgb255.GetX() <= 255, "The R component of the vector (x) is not within [0 ; 255].");
		CHECK(sRgb255.GetY() >= 0 && sRgb255.GetY() <= 255, "The G component of the vector (y) is not within [0 ; 255].");
		CHECK(sRgb255.GetZ() >= 0 && sRgb255.GetZ() <= 255, "The B component of the vector (z) is not within [0 ; 255].");
		r = static_cast<uint8_t>(sRgb255.GetX());
		g = static_cast<uint8_t>(sRgb255.GetY());
		b = static_cast<uint8_t>(sRgb255.GetZ());
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool>>
	constexpr Vector3<T> SRGB255Color::To01() const
	{
		return Vector3<T> { Saturate(static_cast<T>(r / static_cast<T>(255))), Saturate(static_cast<T>(g / static_cast<T>(255))), Saturate(static_cast<T>(b / static_cast<T>(255)))};
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool>>
	constexpr Vector3<T> SRGB255Color::ToXYZ() const
	{
		return LinearRGBToXYZ(GammaCorrectedToLinear(To01<T>()));
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool>>
	constexpr SRGB255Color SRGB255Color::From01(const Vector3<T>& sRgb01)
	{
		CHECK(sRgb01.GetX() >= 0 && sRgb01.GetX() <= 1, "The R component of the vector (x) is not within [0 ; 1].");
		CHECK(sRgb01.GetY() >= 0 && sRgb01.GetY() <= 1, "The G component of the vector (y) is not within [0 ; 1].");
		CHECK(sRgb01.GetZ() >= 0 && sRgb01.GetZ() <= 1, "The B component of the vector (z) is not within [0 ; 1].");
		return SRGB255Color{ Clamp(static_cast<uint8_t>(sRgb01.GetX() * 255), static_cast<uint8_t>(0), static_cast<uint8_t>(255)), Clamp(static_cast<uint8_t>(sRgb01.GetY() * 255), static_cast<uint8_t>(0), static_cast<uint8_t>(255)), Clamp(static_cast<uint8_t>(sRgb01.GetZ() * 255), static_cast<uint8_t>(0), static_cast<uint8_t>(255)) };
	}
} // namespace PT

#endif