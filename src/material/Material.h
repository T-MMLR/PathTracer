#ifndef PT_MATERIAL_H
#define PT_MATERIAL_H

#pragma once

#include <string>
#include <optional>

#include "color/Spectrum.h"
#include "math/ray.h"

namespace PT
{
	/**
	 * \brief Material flags that represent which part of the BRDF to sample.
	 */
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

		/**
		 * \brief Converts a world space vector to a local coordinate frame on the surface element, for BRDF computations.
		 * \param hit The surface element.
		 * \param v The world space vector.
		 * \return The vector in surface local coordinates.
		 */
		Vector3<Real> WorldToLocal(RayHit& hit, const Vector3<Real>& v) const;

		/**
		 * \brief Converts a local space vector on the surface element to world space.
		 * \param hit The surface element.
		 * \param v The local space vector.
		 * \return The vector in world space.
		 */
		Vector3<Real> LocalToWorld(RayHit& hit, const Vector3<Real>& v) const;

		/**
		 * \brief Returns abs(cos(theta)) with theta being the angle between the surface normal and the vector (in local coordinates on the surface).
		 * Because the normal is (0, 1, 0), the dot product can be simplified to just 1 * v.GetY() == v.GetY().
		 * \param v The local space vector.
		 * \return The absolute value of the cosine of the angle between the vector and the surface normal, in local space.
		 */
		Real AbsCosTheta(const Vector3<Real>& v) const;

		/**
		 * \brief Evaluates the BRDF, given a surface element (for local coordinates reference), an incoming vector in world space (omega_i) and an outgoing vector in world space (omega_o).
		 * The BRDF can be evaluated for specific components. See also PDF.
		 * \param hit The surface element.
		 * \param outgoing The world space outgoing vector.
		 * \param incoming The world space incoming vector.
		 * \param flags The BRDF flags.
		 * \return The reflectance spectrum.
		 */
		Spectrum<Real, NUM_SPECTRAL_SAMPLES> f(RayHit& hit, const Vector3<Real>& outgoing, const Vector3<Real>& incoming, MaterialFlags flags) const;

		/**
		 * \brief Computes the PDF associated with a reflectance value, given a surface element (for local coordinates reference), an incoming vector in world space (omega_i) and an outgoing vector in world space (omega_o).
		 * The BRDF can be evaluated for specific components. See also f.
		 * \param hit The surface element.
		 * \param outgoing The world space outgoing vector.
		 * \param incoming The world space incoming vector.
		 * \param flags The BRDF flags.
		 * \return The PDF value of the reflectance spectrum.
		 */
		Real PDF(RayHit& hit, const Vector3<Real>& outgoing, const Vector3<Real>& incoming, MaterialFlags flags) const;

		/**
		 * \brief Maps a 2D sample in [0 ; 1]² to a unit disk, distributing the samples in a concentric manner, avoiding any area stretch. Using a simple cartesian -> polar coordinate
		 * transformation and skewing the radius using the square root provides a uniform distribution but scales the area when going from the center towards the edges.
		 * \param u The 2D sample.
		 * \return A 2D position on the unit disk.
		 */
		[[nodiscard]] Vector2<Real> ConcentricSampleDisk(const Vector2<Real>& u) const;

		/**
		 * \brief Maps a 2D sample in [0 ; 1]² to a 3D position in local space on the surface of a unit hemisphere centered at (0, 0, 0), facing towards the normal (0, 1, 0). This is useful for sampling a
		 * BRDF in local space. This method calls ConcentricSampleDisk.
		 *
		 * The distribution of points is skewed to use a cosine weighted distribution. This basic form of importance sampling is useful for sampling BRDF because the reflectance will be multiplied by
		 * the cosine of the angle between the sampling direction and the normal. This distributes more samples towards the part that contribute the most : the top of the hemisphere.
		 * \param u The 2D sample.
		 * \return The 3D position of a point on the surface of the hemisphere.
		 */
		[[nodiscard]] Vector3<Real> CosineSampleHemisphere(const Vector2<Real>& u) const;

		/**
		 * \brief Samples the BRDF given a 2D sample in [0 ; 1]².
		 * \param hit The surface element.
		 * \param outgoing The world space outgoing vector.
		 * \param samplePosition The 2D sample in [0 ; 1]²
		 * \param outIncoming Returned sampled world space incoming vector.
		 * \param outPDF Returned PDF of the sampled incoming vector.
		 * \param outSampledSpecular Whether or not a specular component of the BRDF was sampled. This is always false if the flags parameter doesn't include MaterialFlags::SPECULAR_REFL.
		 * \param flags The BRDF flags.
		 * \return The reflectance spectrum sampled from the incoming and outgoing vectors.
		 */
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