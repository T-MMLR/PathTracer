#ifndef PT_MATH_COMMON_H
#define PT_MATH_COMMON_H

#pragma once


namespace PT
{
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
		return Clamp(value, 0, 1);
	}

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr inline bool RealEqual(T a, T b, T epsFactor=5)
	{
		T min_a = a - (a - std::nextafter(a, std::numeric_limits<T>::lowest())) * epsFactor;
		T max_a = a + (std::nextafter(a, std::numeric_limits<T>::max()) - a) * epsFactor;

		return min_a <= b && max_a >= b;
	}

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true, std::enable_if_t<!std::is_floating_point_v<T>, bool> = true>
	constexpr inline bool RealEqual(T a, T b)
	{
		return a == b;
	}
} // namespace PT

#endif