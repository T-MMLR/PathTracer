#ifndef PT_MATH_COMMON_H
#define PT_MATH_COMMON_H

#pragma once

#include <numbers>

#include "util/check.h"

namespace PT
{
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr inline T DEG_2_RAD{ std::numbers::pi_v<T> / static_cast<T>(180) };

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr inline T RAD_2_DEG{ static_cast<T>(180) / std::numbers::pi_v<T> };

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr T DegToRad(T degrees)
	{
		return degrees * DEG_2_RAD<T>;
	}
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr T RadToDeg(T radians)
	{
		return radians * RAD_2_DEG<T>;
	}


	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr T Clamp(T value, T minValue, T maxValue)
	{
		if (value < minValue)
		{
			return minValue;
		}
		else if (value > maxValue)
		{
			return maxValue;
		}
		return value;
	}

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr T Saturate(T value)
	{
		return Clamp(value, static_cast<T>(0), static_cast<T>(1));
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr T Lerp(T a, T b, T t)
	{
		CHECK(t >= 0 && t <= 1, "t value must be between 0 and 1.");
		return a + (b - a) * t;
	}

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr bool Equals(T a, T b, T epsFactor=5)
	{
		T min_a = a - (a - std::nextafter(a, std::numeric_limits<T>::lowest())) * epsFactor;
		T max_a = a + (std::nextafter(a, std::numeric_limits<T>::max()) - a) * epsFactor;

		return min_a <= b && max_a >= b;
	}

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true, std::enable_if_t<!std::is_floating_point_v<T>, bool> = true>
	constexpr bool Equals(T a, T b)
	{
		return a == b;
	}
} // namespace PT

#endif