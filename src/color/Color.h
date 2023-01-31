#ifndef PT_COLOR_H
#define PT_COLOR_H

#pragma once

#include <type_traits> // std::enable_if_t, std::is_floating_point_v
#include <cstdint>

#include "math/vector.h"

namespace PT
{
	class RGBColor
	{
		explicit RGBColor(uint8_t r, uint8_t g, uint8_t b);
		template<typename T>
		explicit RGBColor(const Vector3<T>& linRgb255);

		template<typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
		static RGBColor From01(const Vector3<T> linRgb01);

		uint8_t r;
		uint8_t g;
		uint8_t b;
	};

	template <typename T>
	RGBColor::RGBColor(const Vector3<T>& linRgb255)
	{
		CHECK(linRgb255.GetX() >= 0 && linRgb255.GetX() <= 255, "The R component of the vector (x) is not within [0 ; 255].");
		CHECK(linRgb255.GetY() >= 0 && linRgb255.GetY() <= 255, "The G component of the vector (y) is not within [0 ; 255].");
		CHECK(linRgb255.GetZ() >= 0 && linRgb255.GetZ() <= 255, "The B component of the vector (z) is not within [0 ; 255].");
		r = linRgb255.GetX();
		g = linRgb255.GetY();
		b = linRgb255.GetZ();
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool>>
	RGBColor RGBColor::From01(const Vector3<T> linRgb01)
	{
		CHECK(linRgb01.GetX() >= 0 && linRgb01.GetX() <= 1, "The R component of the vector (x) is not within [0 ; 1].");
		CHECK(linRgb01.GetY() >= 0 && linRgb01.GetY() <= 1, "The G component of the vector (y) is not within [0 ; 1].");
		CHECK(linRgb01.GetZ() >= 0 && linRgb01.GetZ() <= 1, "The B component of the vector (z) is not within [0 ; 1].");
		return RGBColor{ Clamp(static_cast<uint8_t>(linRgb01.GetX() * 255), 0, 255), Clamp(static_cast<uint8_t>(linRgb01.GetY() * 255), 0, 255), Clamp(static_cast<uint8_t>(linRgb01.GetZ() * 255), 0, 255) };
	}
} // namespace PT

#endif