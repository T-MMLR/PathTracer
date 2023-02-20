#ifndef PT_MATH_COMMON_H
#define PT_MATH_COMMON_H

#pragma once

#include <numbers>

#include "util/check.h"

namespace PT
{
	/**
	 * \brief Template constant to convert between degrees and radians (pi / 180). Just multiply a number with DEG_2_RAD.
	 * \tparam T The numerical type to get the result in.
	 */
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr inline T DEG_2_RAD{ std::numbers::pi_v<T> / static_cast<T>(180) };

	/**
	 * \brief Template constant to convert between radians and degrees (180 / pi). Just multiply a number with DEG_2_RAD.
	 * \tparam T The numerical type to get the result in.
	 */
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr inline T RAD_2_DEG{ static_cast<T>(180) / std::numbers::pi_v<T> };

	/**
	 * \brief Planck's constant, in Joule.Hertz^-1.
	 * \tparam T The numerical type to get the result in.
	 */
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr inline T PLANCK_CONSTANT = static_cast<T>(6.62607015e-34);

	/**
	 * \brief Speed of light in vacuum, in Meters.Second^-1.
	 * \tparam T The numerical type to get the result in.
	 */
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr inline T SPEED_LIGHT_VACUUM = static_cast<T>(299'792'458);

	/**
	 * \brief Boltzmann's constant, in Joule.Kelvin^-1.
	 * \tparam T The numerical type to get the result in.
	 */
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr inline T BOLTZMANN_CONSTANT = static_cast<T>(1.380649e-23);

	/**
	 * \brief Index of refraction of vacuum (1). Unitless.
	 * \tparam T The numerical type to get the result in.
	 */
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr inline T REFRACTIVE_VACUUM = static_cast<T>(1);

	/**
	 * \brief Utility function to convert between degrees and radians. Avoids manually multiplying by DEG_2_RAD.
	 * \tparam T The numerical type to get the result in.
	 * \param degrees The angle in degrees.
	 * \return The angle in radians
	 */
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr T DegToRad(T degrees)
	{
		return degrees * DEG_2_RAD<T>;
	}

	/**
	 * \brief Utility function to convert between radians and degrees. Avoids manually multiplying by RAD_2_DEG.
	 * \tparam T The numerical type to get the result in.
	 * \param radians The angle in radians.
	 * \return The angle in degrees
	 */
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr T RadToDeg(T radians)
	{
		return radians * RAD_2_DEG<T>;
	}

	/**
	 * \brief Restricts a value within a certain range.
	 * \tparam T The numerical type to get the result in.
	 * \param value The value to restrict.
	 * \param minValue The minimum allowed value. This will be returned if value < minValue.
	 * \param maxValue The maximum allowed value. This will be returned if value > maxValue.
	 * \return The value, unchanged if it is within the range [minValue ; maxValue] or clamped to one of the bounds if it is outside.
	 */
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

	/**
	 * \brief Utility function that clamps a value within [0 ; 1]. Equivalent to Clamp(value, static_cast<T>(0), static_cast<T>(1)).
	 * \tparam T The numerical type to get the result in.
	 * \param value The value to restrict.
	 * \return The value, clamped within [0 ; 1].
	 */
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr T Saturate(T value)
	{
		return Clamp(value, static_cast<T>(0), static_cast<T>(1));
	}

	/**
	 * \brief 1D linear interpolation.
	 * \tparam T The numerical type to get the result in.
	 * \param a First value.
	 * \param b Second value, usually > a.
	 * \param t Interpolation parameter. Should be within [0 ; 1].
	 * \return The linear interpolated value between a and b, by an interpolation parameter t.
	 */
	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr T Lerp(T a, T b, T t)
	{
		CHECK(t >= 0 && t <= 1, "t value must be between 0 and 1.");
		return a + (b - a) * t;
	}

	/**
	 * \brief Floating point equality function.
	 * \tparam T The numerical type to get the result in, floating point type.
	 * \param a The first floating point number.
	 * \param b The second floating point number.
	 * \param epsFactor The epsilon used for the comparison, allows for tolerance instead of strict equality.
	 * \return true if the two floating point numbers are equal with respect to an epsilon factor, false otherwise.
	 */
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr bool Equals(T a, T b, T epsFactor=500)
	{
		T min_a = a - (a - std::nextafter(a, std::numeric_limits<T>::lowest())) * epsFactor;
		T max_a = a + (std::nextafter(a, std::numeric_limits<T>::max()) - a) * epsFactor;

		return min_a <= b && max_a >= b;
	}

	/**
	 * \brief Strict equality function, fallback function when T is not a floating point type, uses the == operator.
	 * \tparam T The numerical type to get the result in.
	 * \param a The first number.
	 * \param b The second number.
	 * \return true if the two  numbers are equal, false otherwise.
	 */
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true, std::enable_if_t<!std::is_floating_point_v<T>, bool> = true>
	constexpr bool Equals(T a, T b)
	{
		return a == b;
	}

	/**
	 * \brief Computes the spectral radiance for a specific wavelength of a blackbody emitter with a temperature (in Kelvin) in a medium. The return value is in Watts.Steradian^-1.Meters^-3 or unitless if normalizeRadiance is true.
	 * \tparam T The type of values for the parameters and the return type.
	 * \param wavelengthNM The wavelength, in nanometers, the conversion in meters is handled inside the function.
	 * \param tempKelvin The temperature of the blackbody emitter, in Kelvin (must be strictly greater than 0).
	 * \param normalizeRadiance Whether or not to normalize the radiance by the maximum radiance, in which case the values are within [0 ; 1] and unitless.
	 * \param refractiveIndexMedium The refractive index of the medium, defaults to REFRACTIVE_VACUUM<T> (1, refractive index of vacuum).
	 * \return The spectral radiance for the wavelength of a blackbody emitter with a temperature in a medium.
	 */
	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr T PlanckLawBlackbody(T wavelengthNM, T tempKelvin, bool normalizeRadiance=true, T refractiveIndexMedium=REFRACTIVE_VACUUM<T>)
	{
		// If the temperature was zero, there would be a division by zero
		CHECK(tempKelvin > 0, "The temperature must be strictly positive.");
		CHECK(refractiveIndexMedium >= 1, "The refractive index must be greater or equal to one.");

		// Perform computations in IEEE754 double precision floating point numbers to avoid precision issues
		double wavelength_meters = wavelengthNM * 1e-9;

		// Using float, this would yield 0 for the wavelength that maximizes the blackbody radiance
		double wavelength_pow_5 = std::pow(wavelength_meters, 5);

		// (2*h*c²) / lambda^5
		double first_term = (2 * PLANCK_CONSTANT<double> * SPEED_LIGHT_VACUUM<double> * SPEED_LIGHT_VACUUM<double>) / wavelength_pow_5;
		// 1 / (e^((hc) / (lambda*k*temp)) - 1)
		double second_term = 1 / (std::expm1((PLANCK_CONSTANT<double> * SPEED_LIGHT_VACUUM<double>) / (wavelength_meters * BOLTZMANN_CONSTANT<double> * tempKelvin)));
		if (!normalizeRadiance)
		{
			CHECK(!isnan(first_term * second_term), "The radiance shouldn't be NaN.");
			return static_cast<T>(first_term * second_term);
		}
		else
		{
			// Normalization ensures that the maximum value can't exceed 1, it uses Wien's displacement law.
			// The wavelength that maximizes the blackbody radiance depends on the temperature.
			// The product of the two is constant : max_wavelength*tempKelvin = 2.898e-3 (Meters.Kelvin).
			// The result is in meters, it needs to be converted to nanometers before it gets converted back into meters inside of the call to PlanckLawBlackbody.
			double max_wavelength = (2.898e-3 / tempKelvin) * 1e9;
			// TODO : precompute
			double max_radiance = PlanckLawBlackbody<double>(max_wavelength, tempKelvin, false, refractiveIndexMedium);
			CHECK(!isnan(max_radiance), "Max radiance shouldn't be NaN.");
			CHECK(!isnan(first_term * second_term), "The radiance shouldn't be NaN.");
			CHECK(!isinf(static_cast<T>((first_term * second_term) / max_radiance)), "The normalized radiance shouldn't be NaN.");
			return static_cast<T>((first_term * second_term) / max_radiance);
		}
	}
} // namespace PT

#endif