#ifndef PT_MATH_COMMON_H
#define PT_MATH_COMMON_H

#pragma once

#include <memory> // std::shared_ptr
#include <string> // std::string
#include <vector>
#include <utility> // std::move

#include "PathTracer.h"
#include "shapes/Shape.h"
#include "scene/SceneLoader.h"
#include "math/matrix4.h"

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
} // namespace PT

#endif