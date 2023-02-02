#ifndef PT_SPECTRUM_H
#define PT_SPECTRUM_H

#pragma once

#include <type_traits> // std::enable_if_t, std::is_arithmetic, std::is_floating_point_v
#include <algorithm>
#include <span>

#include "util/check.h"
#include "math/common.h"
#include "PathTracer.h"
#include "vector.h"

namespace PT
{
	/**
	 * \brief Constant for the start of the human visible wavelength spectrum (in nanometers).
     */
	constexpr Real VISIBLE_WAVELENGTH_START{ 380 };
	/**
	 * \brief Constant for the end of the human visible wavelength spectrum (in nanometers), should be strictly greater than VISIBLE_WAVELENGTH_START.
	 */
	constexpr Real VISIBLE_WAVELENGTH_END{ 780 };

	static_assert(VISIBLE_WAVELENGTH_START < VISIBLE_WAVELENGTH_END);

	/**
	 * \brief The use of the spectrum.
	 *
	 * REFLECTANCE is used for surface reflectance, the values should be in [0 ; 1].
	 * ILLUMINANT is used for illuminants, the values don't have range constraints.
	 */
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

		constexpr T SampleAtWavelength(T wavelength) const
		{
			CHECK(wavelength >= VISIBLE_WAVELENGTH_START, "The wavelength is below the visible spectrum range.");
			CHECK(wavelength <= VISIBLE_WAVELENGTH_END, "The wavelength is above the visible spectrum range.");

			T visible_spectrum_range = static_cast<T>(VISIBLE_WAVELENGTH_END - VISIBLE_WAVELENGTH_START);

			return SampleLinear(static_cast<T>((wavelength - VISIBLE_WAVELENGTH_START) / visible_spectrum_range));
		}

		void WriteToStream(std::ostream& os) const
		{
			for (size_t i = 0; i < numValues; i++)
			{
				os << spectrumValues[i];
				if (i != numValues - 1)
				{
					os << ",";
				}
			}
		}

		constexpr static T GetWavelength(size_t index)
		{
			CHECK(index < numValues, "The spectrum index must be strictly lower than the number of elements in the spectrum.");
			return Lerp(static_cast<T>(VISIBLE_WAVELENGTH_START), static_cast<T>(VISIBLE_WAVELENGTH_END), index / static_cast<T>(numValues - 1));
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

		constexpr static Real Average(std::span<const Real> wavelengths, std::span<const Real> values, Real wavelengthStart=VISIBLE_WAVELENGTH_START, Real wavelengthEnd=VISIBLE_WAVELENGTH_END)
		{
			CHECK(wavelengths[wavelengths.size() - 1] > wavelengthStart, "Average shouldn't be called on spectrum data that is outside the spectrum wavelength range.");
			CHECK(wavelengths[0] < wavelengthEnd, "Average shouldn't be called on spectrum data that is outside the visible wavelength range.");


			Real sum{ 0 };
			
			// Case 2 : if the spectrum data starts after wavelengthStart
			if (wavelengths[0] > wavelengthStart)
			{
				// Add a constant value for the range [wavelengthStart ; first wavelength of the data].
				sum += values[0] * (wavelengths[0] - wavelengthStart);
			}

			// Case 3 : if the spectrum data ends before wavelengthEnd
			if (wavelengths[wavelengths.size() - 1] < wavelengthEnd)
			{
				// Add a constant value for the range [last wavelength of the data ; wavelengthEnd].
				sum += values[values.size() - 1] * (wavelengthEnd - wavelengths[wavelengths.size() - 1]);
			}

			/*
			 * Advance the index in the sequence while the wavelength of the data is < wavelengthStart.
			 * This is needed, except for case 2, where we already know that wavelengths[0] (and therefore wavelengths[1]) >= wavelengthStart.
			 */
			size_t wavelength_index{ 0 };
			while (wavelength_index < wavelengths.size() - 1 && wavelengths[wavelength_index + 1] < wavelengthStart)
			{
				wavelength_index++;
			}

			CHECK(wavelength_index < wavelengths.size() - 1, "This should have been handled in case 1.");

			// Now, wavelength_index points at a wavelength that is greater or equal to wavelengthStart or just below it
			while (wavelength_index < wavelengths.size() - 1 && wavelengths[wavelength_index] <= wavelengthEnd)
			{
				Real wavelength_start = wavelengths[wavelength_index];
				Real wavelength_end = wavelengths[wavelength_index + 1];

				Real inter_0 = Lerp(values[wavelength_index], values[wavelength_index + 1], (std::max(wavelengthStart, wavelength_start) - wavelength_start) / (wavelength_end - wavelength_start));
				Real inter_1 = Lerp(values[wavelength_index], values[wavelength_index + 1], (std::min(wavelengthEnd, wavelength_end) - wavelength_start) / (wavelength_end - wavelength_start));


				sum += ((inter_0 + inter_1) * (std::min(wavelengthEnd, wavelength_end) - std::max(wavelengthStart, wavelength_start))) / 2;
				CHECK(!isnan(sum), "NaN sum.");
				wavelength_index++;
			}

			return sum / (wavelengthEnd - wavelengthStart);
		}

		constexpr static Spectrum<Real, numValues> CreateSpectrum(std::span<const Real> wavelengths, std::span<const Real> values, SpectrumUsage usage)
		{
			CHECK(std::ranges::is_sorted(wavelengths.begin(), wavelengths.end()), "The wavelengths must be in increasing order.");
			CHECK(wavelengths.size() == values.size(), "The number of wavelengths must be the same as the number of values.");

			// Case 1 : the spectrum is outside the visible spectrum wavelength range

			// If the spectrum to load is completely disjoint from the visible spectrum wavelength range, return a constant spectrum
			if (wavelengths[wavelengths.size() - 1] <= VISIBLE_WAVELENGTH_START)
			{
				// The last value is supposed to be constant from the last wavelength, towards +inf
				return Spectrum<Real, numValues>{wavelengths[wavelengths.size() - 1], usage};
			}
			else if (wavelengths[0] >= VISIBLE_WAVELENGTH_END)
			{
				// The first value is supposed to be constant from the first wavelength, towards -inf
				return Spectrum<Real, numValues>{wavelengths[0], usage};
			}

			// The next step is to re-sample the input data to match numValues samples

			Spectrum<Real, numValues> spectrum{ 0, usage };
			for (size_t i = 0; i < numValues; i++)
			{
				/*if (i == 0)
				{
					spectrum.spectrumValues[i] = Average(wavelengths, values, VISIBLE_WAVELENGTH_START, Lerp(VISIBLE_WAVELENGTH_START, GetWavelength(i + 1), static_cast<Real>(0.5)));
				}
				else if (i == numValues - 1)
				{
					spectrum.spectrumValues[i] = Average(wavelengths, values, Lerp(GetWavelength(i - 1), GetWavelength(i), static_cast<Real>(0.5)), VISIBLE_WAVELENGTH_END);
				}
				else
				{
					spectrum.spectrumValues[i] = Average(wavelengths, values, Lerp(GetWavelength(i - 1), GetWavelength(i), static_cast<Real>(0.5)), Lerp(GetWavelength(i), GetWavelength(i + 1), static_cast<Real>(0.5)));
				}*/

				Real wavelength_start = Lerp(VISIBLE_WAVELENGTH_START, VISIBLE_WAVELENGTH_END, static_cast<Real>(i) / static_cast<Real>(numValues));
				Real wavelength_end = Lerp(VISIBLE_WAVELENGTH_START, VISIBLE_WAVELENGTH_END, static_cast<Real>(i + 1) / static_cast<Real>(numValues));

				spectrum.spectrumValues[i] = Average(wavelengths, values, wavelength_start, wavelength_end);

			}
			return spectrum;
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

		template <typename U, size_t numVals, std::enable_if_t<std::is_arithmetic_v<U>, bool>>
		friend std::ostream& operator<<(std::ostream& os, const Spectrum<U, numVals>& s);

	private:
		T spectrumValues[numValues];
		SpectrumUsage usage;
	};

	template <typename T, size_t numValues, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	using ConstantSpectrum = Spectrum<T, 1>;

	template <typename T, size_t numValues, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	std::ostream& operator<<(std::ostream& os, const Spectrum<T, numValues>& s) {
		os << "Spectrum(" << (s.usage == SpectrumUsage::ILLUMINANT ? "Illuminant" : "Reflectance") << ", " << numValues << " value(s), {";
		for (size_t i = 0; i < numValues; i++)
		{
			os << s.spectrumValues[i] << ",";
		}
		os << "}";
		return os;
	}
} // namespace PT

#endif