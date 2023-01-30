#ifndef PT_SPECTRUM_H
#define PT_SPECTRUM_H

#pragma once

#include <type_traits> // std::enable_if_t, std::is_arithmetic

#include "PathTracer.h"

namespace PT
{
	using Wavelength = Real;

	template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = true>
	class Spectrum
	{
	public:
		/**
		 * \brief Constant for the start of the human visible wavelength spectrum (in nanometers).
		 */
		static constexpr Wavelength VISIBLE_WAVELENGTH_START{ 380 };
		/**
		 * \brief Constant for the end of the human visible wavelength spectrum (in nanometers).
		 */
		static constexpr Wavelength VISIBLE_WAVELENGTH_END{ 780 };
	};
} // namespace PT

#endif