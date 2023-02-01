#ifndef PT_CIE_H
#define PT_CIE_H

#pragma once

#include <type_traits> // std::enable_if_t, std::is_floating_point_v

#include "math/matrix3.h"
#include "color/Spectrum.h"
#include "generated/CIEMatchingFunctions.h"

namespace PT
{
	// Source : http://www.brucelindbloom.com/index.html?Eqn_RGB_XYZ_Matrix.html
	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr Matrix3x3<T> CIE_LIN_RGB_TO_XYZ{
		{0.4124f, 0.2126f, 0.0193f}, // First column
		{0.3576f, 0.7152f, 0.1192f}, // Second column
		{0.1805f, 0.0722f, 0.9505f}, // Third column
	};

	// Source : http://www.brucelindbloom.com/index.html?Eqn_RGB_XYZ_Matrix.html
	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr Matrix3x3<T> CIE_LIN_XYZ_TO_RGB{
		{3.2406f, -0.9689f, 0.0557f}, // First column
		{-1.5372f, 1.8758f, -0.2040f}, // Second column
		{-0.4986f, 0.0415f, 1.0570f}, // Third column
	};

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr Vector3<T> LinearRGBToXYZ(const Vector3<T>& linear01)
	{
		return CIE_LIN_RGB_TO_XYZ<T> * linear01;
	}

	template <typename T, std::enable_if_t<std::is_floating_point_v<T>, bool> = true>
	constexpr Vector3<T> XYZToLinearRGB(const Vector3<T>& xyz01)
	{
		return CIE_LIN_XYZ_TO_RGB<T> * xyz01;
	}

	
	static const Spectrum<Real, 60> XYZ_X = Spectrum<Real, 60>::CreateSpectrum(std::span{ CIE_XYZ_WAVELENGTH }, std::span{ CIE_XYZ_X }, SpectrumUsage::ILLUMINANT);
	static const Spectrum<Real, 60> XYZ_Y = Spectrum<Real, 60>::CreateSpectrum(std::span{ CIE_XYZ_WAVELENGTH }, std::span{ CIE_XYZ_Y }, SpectrumUsage::ILLUMINANT);
	static const Spectrum<Real, 60> XYZ_Z = Spectrum<Real, 60>::CreateSpectrum(std::span{ CIE_XYZ_WAVELENGTH }, std::span{ CIE_XYZ_Z }, SpectrumUsage::ILLUMINANT);

} // namespace PT

#endif