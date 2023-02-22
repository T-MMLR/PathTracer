#ifndef PT_MATERIAL_H
#define PT_MATERIAL_H

#pragma once

#include <string>
#include <optional>

#include "color/Spectrum.h"
#include "math/ray.h"

namespace PT
{
	enum class MaterialFlags
	{
		NONE = 0,
		DIFFUSE_REFL = 1,
		SPECULAR_REFL = 2,
		ALL = 3,
	};

	inline MaterialFlags operator|(MaterialFlags a, MaterialFlags b)
	{
		return static_cast<MaterialFlags>(static_cast<int>(a) | static_cast<int>(b));
	}

	inline MaterialFlags operator&(MaterialFlags a, MaterialFlags b)
	{
		return static_cast<MaterialFlags>(static_cast<int>(a) & static_cast<int>(b));
	}


	class Material
	{
	public:
		explicit Material(const std::string& name, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& albedo);
		explicit Material(const std::string& name, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& albedo, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& emissive);
		explicit Material(const std::string& name, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& albedo, std::optional<Spectrum<Real, NUM_SPECTRAL_SAMPLES>> emissive);
		explicit Material(const std::string& name, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& albedo, std::optional<Spectrum<Real, NUM_SPECTRAL_SAMPLES>> emissive, std::optional<Real> specular);


		[[nodiscard]] const std::string& GetName() const;
		[[nodiscard]] Spectrum<Real, NUM_SPECTRAL_SAMPLES> GetAlbedo() const;
		bool HasEmissive() const;
		[[nodiscard]] Spectrum<Real, NUM_SPECTRAL_SAMPLES> GetEmissive() const;
		bool HasSpecular() const;
		Real GetSpecular() const;

		Vector3<Real> WorldToLocal(RayHit& hit, const Vector3<Real>& v) const {
			/*
			 * ns(si.shading.n),
          ss(Normalize(si.shading.dpdu)),
          ts(Cross(ns, ss))
			 */
			Vector3<Real> tangent{ 0 };
			Vector3<Real> bitangent{ 0 };
			Vector3<Real>::CoordinateSystem(hit.HitNormal, &tangent, &bitangent);
			return Vector3<Real>{v.Dot(tangent), v.Dot(bitangent), v.Dot(hit.HitNormal)};
		}

		Vector3<Real> LocalToWorld(RayHit& hit, const Vector3<Real>& v) const {
			Vector3<Real> tangent{ 0 };
			Vector3<Real> bitangent{ 0 };
			Vector3<Real>::CoordinateSystem(hit.HitNormal, &tangent, &bitangent);
			return Vector3f(tangent.GetX() * v.GetX() + bitangent.GetX() * v.GetY() + hit.HitNormal.GetX() * v.GetZ(),
				tangent.GetY() * v.GetX() + bitangent.GetY() * v.GetY() + hit.HitNormal.GetY() * v.GetZ(),
				tangent.GetZ() * v.GetX() + bitangent.GetZ() * v.GetY() + hit.HitNormal.GetZ() * v.GetZ());
		}

		Real AbsCosTheta(const Vector3<Real>& v) const { return std::abs(v.GetY()); }

		Spectrum<Real, NUM_SPECTRAL_SAMPLES> f(RayHit& hit, const Vector3<Real>& outgoing, const Vector3<Real>& incoming, MaterialFlags flags) const;
		Real PDF(RayHit& hit, const Vector3<Real>& outgoing, const Vector3<Real>& incoming, MaterialFlags flags) const;

		Vector2<Real> ConcentricSampleDisk(const Vector2<Real>& u) const;

		Vector3<Real> CosineSampleHemisphere(const Vector2<Real>& u) const;

		Spectrum<Real, NUM_SPECTRAL_SAMPLES> Sample_f(RayHit& hit, const Vector3<Real>& outgoing, const Vector2<Real>& samplePosition, _Out_ Vector3<Real>* outIncoming, _Out_ Real* outPDF, _Out_ bool* outSampledSpecular, MaterialFlags flags) const;


		static const std::string DEFAULT_MATERIAL_NAME;

		friend std::ostream& operator<<(std::ostream& os, const Material& m);
	private:
		std::string name;
		Spectrum<Real, NUM_SPECTRAL_SAMPLES> albedo;
		std::optional<Spectrum<Real, NUM_SPECTRAL_SAMPLES>> emissive;
		std::optional<Real> specular;
	};
} // namespace PT

#endif