#ifndef PT_RGB_UTIL_H
#define PT_RGB_UTIL_H

#pragma once

#include <random>
#include <type_traits> // std::enable_if_t, std::is_floating_point_v

#include "math/vector.h"
#include "color/Color.h"
#include "color/CIE.h"
#include "PathTracer.h"

namespace PT
{
	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr T SRGB_GAMMA = static_cast<Real>(2.4);
	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr T SRGB_INVERSE_GAMMA = static_cast<Real>(1 / SRGB_GAMMA<T>);
	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr T SRGB_A = static_cast<Real>(0.055);

	inline Vector3<Real> RandomRGBColor01(size_t seed)
	{
		/*
		 * The random number generator must be thread_local to avoid any race condition between the three calls to dis(mt) when using
		 * multi-threading. This is seen as random pixel colors within a shape.
		*/
		static thread_local std::mt19937_64 mt;
		static const std::uniform_real_distribution<Real> dis(0, 1);

		mt.seed(seed);
		return Vector3<Real>{ dis(mt), dis(mt), dis(mt) };
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr T LinearToGammaCorrected(T linear01)
	{
		CHECK(linear01 >= 0 && linear01 <= 1, "A color component to be converted from linear to gamma corrected should be in [0 ; 1].");
		if (linear01 <= 0.0031308)
		{
			return static_cast<T>(12.92 * linear01);
		}
		else
		{
			return static_cast<T>((1 + SRGB_A<T>) * std::pow(linear01, SRGB_INVERSE_GAMMA<T>) - SRGB_A<T>);
		}
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr Vector3<T> LinearToGammaCorrected(const Vector3<T>& linear01)
	{
		return Vector3<T> {LinearToGammaCorrected(linear01.GetX()), LinearToGammaCorrected(linear01.GetY()), LinearToGammaCorrected(linear01.GetZ()) };
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr T GammaCorrectedToLinear(T gammaCorrected01)
	{
		CHECK(gammaCorrected01 >= 0 && gammaCorrected01 <= 1, "A color component to be converted from gamma corrected to linear should be in [0 ; 1].");
		if (gammaCorrected01 <= 0.04045)
		{
			return static_cast<T>(gammaCorrected01 / 12.92);
		}
		else
		{
			return std::pow((gammaCorrected01 + SRGB_A<T>) / (1 + SRGB_A<T>), SRGB_GAMMA<T>);
		}
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr Vector3<T> GammaCorrectedToLinear(const Vector3<T>& gammaCorrected01)
	{
		return Vector3<T> {GammaCorrectedToLinear(gammaCorrected01.GetX()), GammaCorrectedToLinear(gammaCorrected01.GetY()), GammaCorrectedToLinear(gammaCorrected01.GetZ())};
	}

	constexpr Real RelativeLuminanceLinear(const Vector3<Real>& linear01)
	{
		return static_cast<Real>(CIE_LIN_RGB_TO_XYZ<Real>.GetElement(1, 0) * linear01.GetX() + CIE_LIN_RGB_TO_XYZ<Real>.GetElement(1, 1) * linear01.GetY() + CIE_LIN_RGB_TO_XYZ<Real>.GetElement(1, 2) * linear01.GetZ());
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr Vector3<T> ACESTonemapRGBLinear01(const Vector3<T>& hdrLinearRGB01)
	{
		// Source : https://knarkowicz.wordpress.com/2016/01/06/aces-filmic-tone-mapping-curve/
		// TODO : also implement https://github.com/TheRealMJP/BakingLab/blob/master/BakingLab/ACES.hlsl
		T a{ static_cast<T>(2.51) };
		Vector3<T> b{ static_cast<T>(0.03) };
		T c{ static_cast<T>(2.43) };
		Vector3<T> d{ static_cast<T>(0.59) };
		Vector3<T> e{ static_cast<T>(0.14) };
		return ((hdrLinearRGB01 * (a * hdrLinearRGB01 + b)) / (hdrLinearRGB01 * (c * hdrLinearRGB01 + d) + e)).Clamp(static_cast<T>(0), static_cast<T>(1));
	}


} // namespace PT

#endif