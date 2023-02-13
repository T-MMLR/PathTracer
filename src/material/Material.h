#ifndef PT_MATERIAL_H
#define PT_MATERIAL_H

#pragma once

#include <string>
#include <optional>

#include "color/Spectrum.h"

namespace PT
{
	class Material
	{
	public:
		explicit Material(const std::string& name, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& albedo);
		explicit Material(const std::string& name, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& albedo, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& emissive);
		explicit Material(const std::string& name, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& albedo, std::optional<Spectrum<Real, NUM_SPECTRAL_SAMPLES>> emissive);

		[[nodiscard]] const std::string& GetName() const;
		[[nodiscard]] Spectrum<Real, NUM_SPECTRAL_SAMPLES> GetAlbedo() const;
		bool HasEmissive() const;
		Spectrum<Real, NUM_SPECTRAL_SAMPLES> GetEmissive() const;


		static const std::string DEFAULT_MATERIAL_NAME;

		friend std::ostream& operator<<(std::ostream& os, const Material& m);
	private:
		std::string name;
		Spectrum<Real, NUM_SPECTRAL_SAMPLES> albedo;
		std::optional<Spectrum<Real, NUM_SPECTRAL_SAMPLES>> emissive;
	};
} // namespace PT

#endif