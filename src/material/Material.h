#ifndef PT_MATERIAL_H
#define PT_MATERIAL_H

#pragma once

#include <string>
#include <optional>

#include "color/Spectrum.h"
#include "material/BRDF.h"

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

		Vector3<Real> WorldToLocal(const Vector3<Real>& v) const {
			/*
			 * ns(si.shading.n),
          ss(Normalize(si.shading.dpdu)),
          ts(Cross(ns, ss))
			 */
			return Vector3<Real>(Dot(v, ss), Dot(v, ts), Dot(v, ns));
		}

		constexpr Spectrum<Real, NUM_SPECTRAL_SAMPLES> f(const Vector3<Real>& outgoing, const Vector3<Real>& incoming) const
		{
			Vector3<Real> wi = WorldToLocal(incoming), wo = WorldToLocal(outgoing);
			// albedo is the reflectance
			return albedo / std::numbers::pi_v<Real>;
		}
		constexpr Real PDF(const Vector3<Real>& outgoing, const Vector3<Real>& incoming) const
		{
			Vector3<Real> wi = WorldToLocal(incoming), wo = WorldToLocal(outgoing);
			wo.Dot(wi) ? AbsCosTheta(wi) / std::numbers::pi_v<Real> : 0;
		}
		constexpr Spectrum<Real, NUM_SPECTRAL_SAMPLES> Sample_f(const Vector3<Real>& outgoing, _Out_ const Vector3<Real>* outIncoming, _Out_ Real* outPDF, _Out_ bool* outSampledSpecular) const
		{
			// TODO : update
			https://github.com/mmp/pbrt-v3/blob/aaa552a4b9cbf9dccb71450f47b268e0ed6370e2/src/core/reflection.cpp#L757
			*outIncoming = CosineSampleHemisphere(u);
			if (outgoing.z < 0) outIncoming->z *= -1;
			*outPDF = PDF(outgoing, *outIncoming);
			return f(outgoing, *outIncoming);
		}


		static const std::string DEFAULT_MATERIAL_NAME;

		friend std::ostream& operator<<(std::ostream& os, const Material& m);
	private:
		std::string name;
		Spectrum<Real, NUM_SPECTRAL_SAMPLES> albedo;
		std::optional<Spectrum<Real, NUM_SPECTRAL_SAMPLES>> emissive;
	};
} // namespace PT

#endif