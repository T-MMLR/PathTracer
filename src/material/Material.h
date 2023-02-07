#ifndef PT_MATERIAL_H
#define PT_MATERIAL_H

#pragma once

#include <string>

#include "color/Spectrum.h"

namespace PT
{
	class Material
	{
	public:
		explicit Material(const std::string& name, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& albedo);

		[[nodiscard]] const std::string& GetName() const;
		[[nodiscard]] Spectrum<Real, NUM_SPECTRAL_SAMPLES> GetAlbedo() const;


		static const std::string DEFAULT_MATERIAL_NAME;

		friend std::ostream& operator<<(std::ostream& os, const Material& m);
	private:
		std::string name;
		Spectrum<Real, NUM_SPECTRAL_SAMPLES> albedo;
	};
} // namespace PT

#endif