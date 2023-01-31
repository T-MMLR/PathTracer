#ifndef PT_SPECTRUM_H
#define PT_SPECTRUM_H

#pragma once

#include <type_traits> // std::enable_if_t, std::is_arithmetic, std::is_floating_point_v
#include <algorithm>

#include "util/check.h"
#include "math/common.h"
#include "PathTracer.h"

namespace PT
{
	/**
	 * \brief Type used for wavelengths.
	 */
	using Wavelength = Real;

	/**
	 * \brief Constant for the start of the human visible wavelength spectrum (in nanometers).
     */
	constexpr Wavelength VISIBLE_WAVELENGTH_START{ 380 };
	/**
	 * \brief Constant for the end of the human visible wavelength spectrum (in nanometers), should be strictly greater than VISIBLE_WAVELENGTH_START.
	 */
	constexpr Wavelength VISIBLE_WAVELENGTH_END{ 780 };

	static_assert(VISIBLE_WAVELENGTH_START < VISIBLE_WAVELENGTH_END);

	enum class SpectrumUsage
	{
		REFLECTANCE,
		ILLUMINANT
	};

	/**
	 * \brief Generic class for representing spectra.
	 * \tparam T The underlying numeric type used for the values. Most of the time, the Wavelength type will be used.
	 * \tparam numValues The number of discrete values in the spectrum.
	 */
	template <typename T, size_t numValues, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	class Spectrum
	{
	public:
		constexpr explicit Spectrum(T constantValue, SpectrumUsage usage) : usage{usage}
		{
			CHECK(ValidValue(constantValue, usage), "Invalid spectrum constant value for this spectrum usage.");
			std::fill_n(spectrumValues, numValues, constantValue);
		}

		constexpr explicit Spectrum(std::array<T, numValues> values, SpectrumUsage usage) : usage{usage}
		{
			std::for_each_n(std::begin(values), numValues, [usage](T val)
				{
					CHECK(ValidValue(val, usage), "Invalid spectrum constant value for this spectrum usage.");
				});
			std::copy(std::begin(values), std::end(values), std::begin(spectrumValues), std::end(spectrumValues));
		}

		template<typename U, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
		constexpr T SampleNearestNeighbour(U index) const
		{
			U nearestNeighbourIndex = std::round(index);
			CHECK(nearestNeighbourIndex >= 0, "The spectrum index must be positive or zero.");
			CHECK(nearestNeighbourIndex < numValues, "The spectrum index must be strictly lower than the number of elements in the spectrum.");
			return this[static_cast<size_t>(nearestNeighbourIndex)];
		}

		template<typename U, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
		constexpr T SampleLinear(U index) const
		{
			U nearestNeighbourIndex = std::floor(index);
			CHECK(nearestNeighbourIndex >= 0, "The spectrum index must be positive or zero.");
			CHECK(nearestNeighbourIndex < numValues, "The spectrum index must be strictly lower than the number of elements in the spectrum.");

			size_t index0 = static_cast<size_t>(nearestNeighbourIndex);
			if (numValues == 1)
			{
				// If there is only one value, return it
				return this[index0];
			}

			size_t index1 = index0 + 1;

			T val0 = this[index0];
			T val1 = this[index1];
			T t = index - index0;

			return Lerp(val0, val1, t);
		}

		constexpr static bool ValidValue(T value, SpectrumUsage usage)
		{
			CHECK(usage == SpectrumUsage::REFLECTANCE || usage == SpectrumUsage::ILLUMINANT, "Spectrum usage not implemented.");
			switch (usage) {
			case SpectrumUsage::REFLECTANCE:
				return value >= 0 && value <= 1;
			case SpectrumUsage::ILLUMINANT:
				return true;
			}
			return false;
		}

		constexpr const T& operator[](size_t index) const
		{
			CHECK(index < numValues, "The spectrum index must be strictly lower than the number of elements in the spectrum.");
			return spectrumValues[index];
		}

		constexpr Spectrum<T, numValues> operator+(const Spectrum<T, numValues>& s) const
		{
			CHECK(usage == s.usage, "Can't add together two spectra with different usages.");
			Spectrum<T, numValues> sum{ 0, usage };
			for (size_t i = 0; i < numValues; i++)
			{
				sum.spectrumValues[i] = this[i] + s[i];
			}
			return sum;
		}

		constexpr Spectrum<T, numValues> operator-(const Spectrum<T, numValues>& s) const
		{
			CHECK(usage == s.usage, "Can't subtract together two spectra with different usages.");
			Spectrum<T, numValues> difference{ 0, usage };
			for (size_t i = 0; i < numValues; i++)
			{
				T difference_value = this[i] - s[i];
				CHECK(ValidValue(difference_value, usage), "Invalid value result of subtraction of two spectra.");
				difference.spectrumValues[i] = difference_value;
			}
			return difference;
		}

	private:
		T spectrumValues[numValues];
		SpectrumUsage usage;
	};

	template <typename T, size_t numValues, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	using ConstantSpectrum = Spectrum<T, 1>;
} // namespace PT

#endif