#ifndef PT_SPECTRUM_H
#define PT_SPECTRUM_H

#pragma once

#include <type_traits> // std::enable_if_t, std::is_arithmetic, std::is_floating_point_v
#include <algorithm>
#include <span>

#include "util/check.h"
#include "math/common.h"
#include "math/vector.h"
#include "PathTracer.h"

namespace PT
{
	template <typename T, size_t, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	class Spectrum;

	template <typename T, size_t numValues, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	constexpr Spectrum<T, numValues> operator*(const T s, const Spectrum<T, numValues>& spectrum);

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
	 * \brief Constant for the number of spectral samples used (between VISIBLE_WAVELENGTH_START and VISIBLE_WAVELENGTH_END).
	 * Here, a value of 20 indicates 20 equally-spaced samples of 20nm.
	 */
	constexpr size_t NUM_SPECTRAL_SAMPLES{ 20 };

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
	 * \brief Which method to use to convert linear [0 ; 1] RGB values to Spectrum.
	 *
	 * SCOTT_BURNS : http://scottburns.us/fast-rgb-to-spectrum-conversion-for-reflectances/
	 * (Only works on reflectance spectra)
	 *
	 * SMITS_1999 : 'An RGB to Spectrum Conversion for Reflectances', by Brian Smits, 1999
	 * (works on reflectance spectra and illuminants SPDs)
	 */
	enum class RGBSpectrumConversionMethod
	{
		SCOTT_BURNS,
		SMITS_1999,
	};

	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> XYZ_X_MATCHING_FUNCTION;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> XYZ_Y_MATCHING_FUNCTION;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> XYZ_Z_MATCHING_FUNCTION;
	extern const Real XYZ_Y_INTEGRAL;

	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SCOTT_BURNS_R_MATCHING_FUNCTION;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SCOTT_BURNS_G_MATCHING_FUNCTION;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SCOTT_BURNS_B_MATCHING_FUNCTION;

	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_REFL_WHITE;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_REFL_CYAN;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_REFL_MAGENTA;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_REFL_YELLOW;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_REFL_RED;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_REFL_GREEN;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_REFL_BLUE;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_ILLU_WHITE;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_ILLU_CYAN;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_ILLU_MAGENTA;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_ILLU_YELLOW;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_ILLU_RED;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_ILLU_GREEN;
	extern const Spectrum<Real, NUM_SPECTRAL_SAMPLES> SMITS_ILLU_BLUE;

	/**
	 * \brief Generic class for representing spectra.
	 * \tparam T The underlying numeric type used for the values. Most of the time, the Wavelength type will be used.
	 * \tparam numValues The number of discrete values in the spectrum.
	 */
	template <typename T, size_t numValues, std::enable_if_t<std::is_arithmetic_v<T>, bool>>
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
			std::copy(std::begin(values), std::end(values), std::begin(spectrumValues));
		}

		constexpr Spectrum(const Spectrum<T, numValues>& s) : usage{s.usage}
		{
			std::copy(std::begin(s.spectrumValues), std::end(s.spectrumValues), std::begin(spectrumValues));
		}

		constexpr Spectrum(Spectrum<T, numValues>&& s) : usage{ s.usage }
		{
			std::copy(std::begin(s.spectrumValues), std::end(s.spectrumValues), std::begin(spectrumValues));
			std::fill_n(s.spectrumValues, numValues, static_cast<T>(0));
		}

		constexpr SpectrumUsage GetUsage() const
		{
			return usage;
		}

		/**
		 * \brief Samples the spectrum at the closest integer index, given a floating point index.
		 * \tparam U Type of the wavelength.
		 * \param index The index.
		 * \return The intensity at the index, using nearest neighbour sampling.
		 */
		template<typename U, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
		constexpr T SampleNearestNeighbour(U index) const
		{
			U nearestNeighbourIndex = std::round(index);
			CHECK(nearestNeighbourIndex >= 0, "The spectrum index must be positive or zero.");
			CHECK(nearestNeighbourIndex < numValues, "The spectrum index must be strictly lower than the number of elements in the spectrum.");
			return (*this)[static_cast<size_t>(nearestNeighbourIndex)];
		}

		/**
		 * \brief Samples the spectrum given a floating point index, by linearly interpolating between the closest integer indices.
		 * \tparam U Type of the wavelength.
		 * \param index The index.
		 * \return The intensity at the index, using linear sampling.
		 */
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
				return (*this)[index0];
			}

			size_t index1 = index0 + 1;

			T val0 = (*this)[index0];
			T val1 = (*this)[index1];
			T t = index - index0;

			return Lerp(val0, val1, t);
		}

		/**
		 * \brief Samples the spectrum at a given wavelength, by linearly interpolating between the closest wavelengths.
		 * \param wavelength The wavelength.
		 * \return The intensity at the wavelength, using linear sampling.
		 */
		constexpr T SampleAtWavelength(T wavelength) const
		{
			CHECK(wavelength >= VISIBLE_WAVELENGTH_START, "The wavelength is below the visible spectrum range.");
			CHECK(wavelength <= VISIBLE_WAVELENGTH_END, "The wavelength is above the visible spectrum range.");

			T visible_spectrum_range = static_cast<T>(VISIBLE_WAVELENGTH_END - VISIBLE_WAVELENGTH_START);

			return SampleLinear(static_cast<T>((wavelength - VISIBLE_WAVELENGTH_START) / visible_spectrum_range));
		}

		constexpr bool IsZero() const
		{
			for (size_t i = 0; i < numValues; i++)
			{
				if (!Equals(spectrumValues[i], static_cast<T>(0)))
				{
					return false;
				}
			}
			return true;
		}

		constexpr T MaxValue() const
		{
			return *std::max_element(std::begin(spectrumValues), std::end(spectrumValues));
		}

		constexpr T Integral() const
		{
			T step = (VISIBLE_WAVELENGTH_END - VISIBLE_WAVELENGTH_START) / NUM_SPECTRAL_SAMPLES;

			T sum{ 0 };

			for (size_t i = 0; i < numValues - 1; i++)
			{
				T val_start = spectrumValues[i];
				T val_end = spectrumValues[i + 1];
				T rectangle_height = std::min(val_start, val_end);
				T triangle_height = std::max(val_start, val_end) - rectangle_height;
				T rectangle_area = step * rectangle_height + (triangle_height * step) / 2;
				sum += rectangle_area;
			}

			return sum;
		}

		constexpr Vector3<T> ToXYZ() const
		{
			T x{ 0 };
			T y{ 0 };
			T z{ 0 };
			for (size_t i = 0; i < numValues; i++)
			{
				x += XYZ_X_MATCHING_FUNCTION[i] * spectrumValues[i];
				y += XYZ_Y_MATCHING_FUNCTION[i] * spectrumValues[i];
				z += XYZ_Z_MATCHING_FUNCTION[i] * spectrumValues[i];
			}
			// SPD
			if (usage == SpectrumUsage::ILLUMINANT)
			{
				return Vector3<T>{x, y, z};
			}
			// Reflectance
			else
			{
				// https://en.wikipedia.org/wiki/CIE_1931_color_space#Reflective_and_transmissive_cases
				T divisor = (XYZ_Y_INTEGRAL * numValues) / static_cast<T>(VISIBLE_WAVELENGTH_END - VISIBLE_WAVELENGTH_START);
				return Vector3<T>{x / divisor, y / divisor, z / divisor};
			}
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

		constexpr void ZeroOutNegativeValues()
		{
			// Set negative values to 0
			for (size_t i = 0; i < numValues; i++)
			{
				spectrumValues[i] = std::max(static_cast<T>(0), spectrumValues[i]);
			}
		}

		constexpr static Spectrum<T, numValues> FromLinearRGB01(const Vector3<T>& linearRGB01, SpectrumUsage usage, RGBSpectrumConversionMethod conversionMethod=RGBSpectrumConversionMethod::SCOTT_BURNS)
		{
			if (conversionMethod == RGBSpectrumConversionMethod::SCOTT_BURNS)
			{
				CHECK(usage == SpectrumUsage::REFLECTANCE, "The Scott Burns method only works for reflectance spectra.");
				// http://scottburns.us/fast-rgb-to-spectrum-conversion-for-reflectances/
				Spectrum<T, numValues> spectrum{ 0, usage };
				for (size_t i = 0; i < numValues; i++)
				{
					spectrum.spectrumValues[i] = Saturate(SCOTT_BURNS_R_MATCHING_FUNCTION[i] * linearRGB01.GetX() + SCOTT_BURNS_G_MATCHING_FUNCTION[i] * linearRGB01.GetY() + SCOTT_BURNS_B_MATCHING_FUNCTION[i] * linearRGB01.GetZ());
				}
				return spectrum;
			}
			else if(conversionMethod == RGBSpectrumConversionMethod::SMITS_1999)
			{
				Spectrum<T, numValues> spectrum{ 0, usage };
				Real r = linearRGB01.GetX();
				Real g = linearRGB01.GetY();
				Real b = linearRGB01.GetZ();
				if (usage == SpectrumUsage::REFLECTANCE) {
					// Convert reflectance spectrum to RGB

					// r is the minimum component
					if (r <= g && r <= b) {
						spectrum += r * SMITS_REFL_WHITE;
						if (g <= b) {
							spectrum += (g - r) * SMITS_REFL_CYAN;
							spectrum += (b - g) * SMITS_REFL_BLUE;
						}
						else {
							spectrum += (b - r) * SMITS_REFL_CYAN;
							spectrum += (g - b) * SMITS_REFL_GREEN;
						}
					}
					else if (g <= r && g <= b) {
						spectrum += g * SMITS_REFL_WHITE;
						if (r <= b) {
							spectrum += (r - g) * SMITS_REFL_MAGENTA;
							spectrum += (b - r) * SMITS_REFL_BLUE;
						}
						else {
							spectrum += (b - g) * SMITS_REFL_MAGENTA;
							spectrum += (r - b) * SMITS_REFL_RED;
						}
					}
					else {
						spectrum += b * SMITS_REFL_WHITE;
						if (r <= g) {
							spectrum += (r - b) * SMITS_REFL_YELLOW;
							spectrum += (g - r) * SMITS_REFL_GREEN;
						}
						else {
							spectrum += (g - b) * SMITS_REFL_YELLOW;
							spectrum += (r - g) * SMITS_REFL_RED;
						}
					}
					// Source : https://github.com/LuxCoreRender/LuxCore/blob/e54bcf3ffb7feac5964e023c19ca3e7c4b98f530/include/luxrays/core/color/spds/data/rgbE_32.h
					spectrum *= static_cast<T>(0.94);
				}
				else {
					if (r <= g && r <= b) {
						spectrum += r * SMITS_ILLU_WHITE;
						if (g <= b) {
							spectrum += (g - r) * SMITS_ILLU_CYAN;
							spectrum += (b - g) * SMITS_ILLU_BLUE;
						}
						else {
							spectrum += (b - r) * SMITS_ILLU_CYAN;
							spectrum += (g - b) * SMITS_ILLU_GREEN;
						}
					}
					else if (g <= r && g <= b) {
						spectrum += g * SMITS_ILLU_WHITE;
						if (r <= b) {
							spectrum += (r - g) * SMITS_ILLU_MAGENTA;
							spectrum += (b - r) * SMITS_ILLU_BLUE;
						}
						else {
							spectrum += (b - g) * SMITS_ILLU_MAGENTA;
							spectrum += (r - b) * SMITS_ILLU_RED;
						}
					}
					else {
						spectrum += b * SMITS_ILLU_WHITE;
						if (r <= g) {
							spectrum += (r - b) * SMITS_ILLU_YELLOW;
							spectrum += (g - r) * SMITS_ILLU_GREEN;
						}
						else {
							spectrum += (g - b) * SMITS_ILLU_YELLOW;
							spectrum += (r - g) * SMITS_ILLU_RED;
						}
					}
					// Source : https://github.com/LuxCoreRender/LuxCore/blob/e54bcf3ffb7feac5964e023c19ca3e7c4b98f530/include/luxrays/core/color/spds/data/rgbD65_32.h
					spectrum *= static_cast<T>(0.86445);
				}

				spectrum.ZeroOutNegativeValues();
				return spectrum;
			}
			else
			{
				CHECK(false, "Not implemented.");
			}
		}

		constexpr static Spectrum<T, numValues> FromBlackbody(T tempKelvin, bool normalizeRadiance=true, T refractiveIndexMedium=REFRACTIVE_VACUUM<T>)
		{
			Spectrum<T, numValues> spectrum{ 0, SpectrumUsage::ILLUMINANT };
			for (size_t i = 0; i < numValues; i++)
			{
				spectrum.spectrumValues[i] = PlanckLawBlackbody(GetWavelength(i), tempKelvin, normalizeRadiance, refractiveIndexMedium);
			}
			return spectrum;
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
			CHECK(wavelengthStart < wavelengthEnd, "Start wavelength should be strictly lower than end wavelength.");
			CHECK(wavelengths.size() == values.size(), "The number of wavelengths must be the same as the number of values.");

			// If spectrum data is outside the spectrum wavelength range, return a constant value
			if (wavelengths[0] >= wavelengthEnd)
			{
				return values[0];
			}
			else if (wavelengths[wavelengths.size() - 1] <= wavelengthStart)
			{
				return values[values.size() - 1];
			}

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
				return Spectrum<Real, numValues>{values[values.size() - 1], usage};
			}
			else if (wavelengths[0] >= VISIBLE_WAVELENGTH_END)
			{
				// The first value is supposed to be constant from the first wavelength, towards -inf
				return Spectrum<Real, numValues>{values[0], usage};
			}

			// The next step is to re-sample the input data to match numValues samples

			Spectrum<Real, numValues> spectrum{ 0, usage };
			for (size_t i = 0; i < numValues; i++)
			{
				Real wavelength_start = Lerp(VISIBLE_WAVELENGTH_START, VISIBLE_WAVELENGTH_END, static_cast<Real>(i) / static_cast<Real>(numValues));
				Real wavelength_end = Lerp(VISIBLE_WAVELENGTH_START, VISIBLE_WAVELENGTH_END, static_cast<Real>(i + 1) / static_cast<Real>(numValues));

				spectrum.spectrumValues[i] = Average(wavelengths, values, wavelength_start, wavelength_end);

			}
			return spectrum;
		}

		constexpr Spectrum<T, numValues>& operator=(const Spectrum<T, numValues>& s)
		{
			usage = s.usage;
			std::copy(std::begin(s.spectrumValues), std::end(s.spectrumValues), std::begin(spectrumValues));
			return *this;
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
				T sum_value = (*this)[i] + s[i];
				sum.spectrumValues[i] = sum_value;
			}
			return sum;
		}

		constexpr Spectrum<T, numValues>& operator+=(const Spectrum<T, numValues>& s)
		{
			// CHECK(usage == s.usage, "Can't add together two spectra with different usages.");
			for (size_t i = 0; i < numValues; i++)
			{
				this->spectrumValues[i] += s[i];
			}
			return *this;
		}

		constexpr Spectrum<T, numValues> operator-(const Spectrum<T, numValues>& s) const
		{
			// CHECK(usage == s.usage, "Can't subtract together two spectra with different usages.");
			Spectrum<T, numValues> difference{ 0, usage };
			for (size_t i = 0; i < numValues; i++)
			{
				T difference_value = (*this)[i] - s[i];
				difference.spectrumValues[i] = difference_value;
			}
			return difference;
		}

		constexpr Spectrum<T, numValues>& operator-=(const Spectrum<T, numValues>& s)
		{
			CHECK(usage == s.usage, "Can't subtract together two spectra with different usages.");
			for (size_t i = 0; i < numValues; i++)
			{
				this->spectrumValues[i] -= s[i];
			}
			return *this;
		}

		constexpr Spectrum<T, numValues> operator*(T s) const
		{
			Spectrum<T, numValues> product{ 0, usage };
			for (size_t i = 0; i < numValues; i++)
			{
				T product_value = (*this)[i] * s;
				product.spectrumValues[i] = product_value;
			}
			return product;
		}

		constexpr Spectrum<T, numValues>& operator*=(T s)
		{
			for (size_t i = 0; i < numValues; i++)
			{
				this->spectrumValues[i] *= s;
			}
			return *this;
		}

		constexpr Spectrum<T, numValues> operator*(const Spectrum<T, numValues>& s) const
		{
			// If any (or both) of the operands are illuminant spectra, the result is an illuminant spectrum
			Spectrum<T, numValues> product{ 0, usage == SpectrumUsage::ILLUMINANT || s.usage == SpectrumUsage::ILLUMINANT ? SpectrumUsage::ILLUMINANT : SpectrumUsage::REFLECTANCE };
			for (size_t i = 0; i < numValues; i++)
			{
				T product_value = (*this)[i] * s[i];
				product.spectrumValues[i] = product_value;
			}
			return product;
		}

		constexpr Spectrum<T, numValues>& operator*=(const Spectrum<T, numValues>& s)
		{
			for (size_t i = 0; i < numValues; i++)
			{
				this->spectrumValues[i] *= s[i];
			}
			return *this;
		}

		constexpr Spectrum<T, numValues> operator/(T s) const
		{
			CHECK(!Equals(s, static_cast<T>(0)), "Can not divide by zero.");
			Spectrum<T, numValues> quotient{ 0, SpectrumUsage::ILLUMINANT };
			for (size_t i = 0; i < numValues; i++)
			{
				T quotient_value = (*this)[i] / s;
				// CHECK(ValidValue(quotient_value, usage), "Invalid value result of quotient of spectrum and scalar.");
				quotient.spectrumValues[i] = quotient_value;
			}
			return quotient;
		}

		constexpr Spectrum<T, numValues>& operator/=(T s)
		{
			CHECK(!Equals(s, static_cast<T>(0)), "Can not divide by zero.");
			for (size_t i = 0; i < numValues; i++)
			{
				this->spectrumValues[i] /= s;
				// CHECK(ValidValue((*this)[i], usage), "Invalid value result of quotient of spectrum and scalar.");
			}
			return *this;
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

	template <typename T, size_t numValues, std::enable_if_t<std::is_arithmetic_v<T>, bool>>
	constexpr Spectrum<T, numValues> operator*(const T s, const Spectrum<T, numValues>& spectrum) {
		return spectrum * s;
	}
} // namespace PT

#endif