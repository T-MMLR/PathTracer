#include "material/Material.h"

using namespace PT;

const std::string Material::DEFAULT_MATERIAL_NAME = "Default Material";

Material::Material(const std::string& name, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& albedo) : name{ name }, albedo{ albedo }, emissive{ std::nullopt }
{
}

Material::Material(const std::string& name, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& albedo,
	const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& emissive) : name{ name }, albedo{ albedo }, emissive{emissive}
{
	CHECK(emissive.GetUsage() == SpectrumUsage::ILLUMINANT, "An emissive spectrum should have usage SpectrumUsage::ILLUMINANT.");
}

Material::Material(const std::string& name, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& albedo,
	std::optional<Spectrum<Real, NUM_SPECTRAL_SAMPLES>> emissive) : name{ name }, albedo{ albedo }, emissive{ emissive }
{
	if (emissive.has_value())
	{
		CHECK(emissive.value().GetUsage() == SpectrumUsage::ILLUMINANT, "An emissive spectrum should have usage SpectrumUsage::ILLUMINANT.");
	}
}

Material::Material(const std::string& name, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& albedo,
	std::optional<Spectrum<Real, NUM_SPECTRAL_SAMPLES>> emissive,
	std::optional<Real> specular) : name{ name }, albedo{ albedo }, emissive{ emissive }, specular{ specular }
{
	if (emissive.has_value())
	{
		CHECK(emissive.value().GetUsage() == SpectrumUsage::ILLUMINANT, "An emissive spectrum should have usage SpectrumUsage::ILLUMINANT.");
	}

	if (specular.has_value())
	{
		CHECK(specular.value() >= 0 && specular.value() <= 1, "A specular value should be between 0 and 1.");
	}
}

const std::string& Material::GetName() const
{
	return name;
}

Spectrum<Real, NUM_SPECTRAL_SAMPLES> Material::GetAlbedo() const
{
	return albedo;
}

bool Material::HasEmissive() const
{
	return emissive.has_value();
}

Spectrum<Real, NUM_SPECTRAL_SAMPLES> Material::GetEmissive() const
{
	CHECK(emissive.has_value(), "You should first call HasEmissive before accessing the emissive.");
	return emissive.value();
}

bool Material::HasSpecular() const
{
	return specular.has_value();
}

Real Material::GetSpecular() const
{
	CHECK(specular.has_value(), "You should first call HasSpecular before accessing the specular.");
	return specular.value();
}

Vector3<Real> Material::WorldToLocal(RayHit& hit, const Vector3<Real>& v) const
{
	Vector3<Real> tangent{ 0 };
	Vector3<Real> bitangent{ 0 };
	Vector3<Real>::CoordinateSystem(hit.HitNormal, &tangent, &bitangent);
	return Vector3<Real>{v.Dot(tangent), v.Dot(bitangent), v.Dot(hit.HitNormal)};
}

Vector3<Real> Material::LocalToWorld(RayHit& hit, const Vector3<Real>& v) const
{
	Vector3<Real> tangent{ 0 };
	Vector3<Real> bitangent{ 0 };
	Vector3<Real>::CoordinateSystem(hit.HitNormal, &tangent, &bitangent);
	return Vector3f(tangent.GetX() * v.GetX() + bitangent.GetX() * v.GetY() + hit.HitNormal.GetX() * v.GetZ(),
	                tangent.GetY() * v.GetX() + bitangent.GetY() * v.GetY() + hit.HitNormal.GetY() * v.GetZ(),
	                tangent.GetZ() * v.GetX() + bitangent.GetZ() * v.GetY() + hit.HitNormal.GetZ() * v.GetZ());
}

Real Material::AbsCosTheta(const Vector3<Real>& v) const
{
	// Because we are in local coordinates frame relative to the surface element, the normal is (0, 1, 0). The dot product can be simplified to 1 * v.GetY() == v.GetY().
	return std::abs(v.GetY());
}

Spectrum<Real, NUM_SPECTRAL_SAMPLES> Material::f(RayHit& hit, const Vector3<Real>& outgoing,
                                                 const Vector3<Real>& incoming, MaterialFlags flags) const
{
	Vector3<Real> wi = WorldToLocal(hit, incoming), wo = WorldToLocal(hit, outgoing);

	// albedo is the reflectance
	Real matched{ 0 };

	Spectrum<Real, NUM_SPECTRAL_SAMPLES> refl{0, SpectrumUsage::REFLECTANCE};
	if ((flags | MaterialFlags::SPECULAR_REFL) != MaterialFlags::NONE && HasSpecular())
	{
		// Reflectance for specular reflection is dirac delta, set it to 0
		matched += 1;
	}
	if ((flags | MaterialFlags::DIFFUSE_REFL) != MaterialFlags::NONE)
	{
		refl += albedo / std::numbers::pi_v<Real>;
		matched += 1;
	}

	CHECK(!Equals(matched, static_cast<Real>(0)), "No BRDF matches the flags.");

	return refl / matched;
}

Real Material::PDF(RayHit& hit, const Vector3<Real>& outgoing, const Vector3<Real>& incoming, MaterialFlags flags) const
{
	Vector3<Real> wi = WorldToLocal(hit, incoming), wo = WorldToLocal(hit, outgoing);
	Real pdf{ 0 };
	Real matched{ 0 };
	if ((flags | MaterialFlags::SPECULAR_REFL) != MaterialFlags::NONE && HasSpecular())
	{
		pdf += 0;
		matched += 1;
	}
	if ((flags | MaterialFlags::DIFFUSE_REFL) != MaterialFlags::NONE)
	{
		pdf += wo.IsInSameHemisphere(wi) ? AbsCosTheta(wi) / std::numbers::pi_v<Real> : 0;
		matched += 1;
	}

	CHECK(!Equals(matched, static_cast<Real>(0)), "No BRDF matches the flags.");

	return pdf / matched;
}

Vector2<Real> Material::ConcentricSampleDisk(const Vector2<Real>& u) const
{
	// [0 ; 1]² to [-1 ; 1]²
	Vector2<Real> uOffset = static_cast<Real>(2) * u - Vector2<Real>{1, 1};

	// If the point is at the origin, avoid mapping to disk (because a division by zero will occur).
	if (Equals(uOffset.GetX(), static_cast<Real>(0)) && Equals(uOffset.GetY(), static_cast<Real>(0)))
	{
		return Vector2<Real>{0, 0};
	}

	// Apply concentric mapping to point
	Real theta, r;
	if (std::abs(uOffset.GetX()) > std::abs(uOffset.GetY())) {
		r = uOffset.GetX();
		theta = (std::numbers::pi_v<Real> / 4) * (uOffset.GetY() / uOffset.GetX());
	}
	else {
		r = uOffset.GetY();
		theta = (std::numbers::pi_v<Real> / 2) - (std::numbers::pi_v<Real> / 4) * (uOffset.GetX() / uOffset.GetY());
	}
	return r * Vector2<Real>{std::cos(theta), std::sin(theta)};
}

Vector3<Real> Material::CosineSampleHemisphere(const Vector2<Real>& u) const
{
	Vector2<Real> d = ConcentricSampleDisk(u);
	// CHECK(d.SqrLength() <= 1, "A point sampled on a disk must be within a radius of 1.");
	/* height (y) = 1 - x² - z²
	 * Samples the hemisphere, with cosine importance sampling (the points will be more distributed towards the top of the hemisphere).
	 * This skew in the distribution is well-suited because samples will be weighted by the cosine of the angle.
	 * This way, we sample more points towards the top of the hemisphere, where the contribution is at its maximum.*/
	Real h = std::sqrt(std::max(static_cast<Real>(0), 1 - d.GetX() * d.GetX() - d.GetY() * d.GetY()));
	return Vector3<Real>{d.GetX(), h, d.GetY()}.AsNormalized();
}

Spectrum<Real, NUM_SPECTRAL_SAMPLES> Material::Sample_f(RayHit& hit, const Vector3<Real>& outgoing,
                                                        const Vector2<Real>& samplePosition, Vector3<Real>* outIncoming, Real* outPDF, bool* outSampledSpecular, MaterialFlags flags) const
{
	Vector3<Real> wo = WorldToLocal(hit, outgoing);
	// If the outgoing direction is parallel to the surface, we know that the cosine term cos theta will cancel it
	if (Equals(wo.GetY(), static_cast<Real>(0)))
	{
		return Spectrum<Real, NUM_SPECTRAL_SAMPLES>{0, SpectrumUsage::REFLECTANCE};
	}
	*outPDF = 0;

	Spectrum<Real, NUM_SPECTRAL_SAMPLES> reflectance{ static_cast<Real>(0), SpectrumUsage::REFLECTANCE };
	
	// BEGIN BRDF::Sample_f

	// Inside this block, all computations are done within a local coordinate system relative to the surface element (for instance, the normal vector of the surface is (0, 1, 0)).

	// Only sample specular
	if (flags == MaterialFlags::SPECULAR_REFL)
	{
		CHECK(HasSpecular(), "No specular BRDF found.");
		*outIncoming = Vector3<Real>{ -wo.GetX(), -wo.GetY(), wo.GetZ() };
		*outPDF = 1;
		reflectance = albedo / AbsCosTheta(*outIncoming);
		*outSampledSpecular = true;
	}
	// Only sample diffuse
	else if (flags == MaterialFlags::DIFFUSE_REFL || !HasSpecular())
	{
		*outIncoming = CosineSampleHemisphere(samplePosition);
		if (outgoing.GetY() < 0)
		{
			*outIncoming = Vector3<Real>{ outIncoming->GetX(), -outIncoming->GetY(), outIncoming->GetZ() };
		}
		*outPDF = PDF(hit, outgoing, *outIncoming, flags);
		reflectance = f(hit, outgoing, *outIncoming, flags);
		*outSampledSpecular = false;
	}
	// Sample both
	else
	{
		// GetSpecular()% chances to sample specular, 100 - GetSpecular()% chanced to sample diffuse
		if (samplePosition.GetX() < GetSpecular())
		{
			*outSampledSpecular = true;
			*outIncoming = Vector3<Real>{ -wo.GetX(), -wo.GetY(), wo.GetZ() };
		}
		else
		{
			*outSampledSpecular = false;
			*outIncoming = CosineSampleHemisphere(samplePosition);
			if (outgoing.GetY() < 0)
			{
				*outIncoming = Vector3<Real>{ outIncoming->GetX(), -outIncoming->GetY(), outIncoming->GetZ() };
			}
		}

		// Specular
		// Can't call f(hit, outgoing, *outIncoming, MaterialFlags::SPECULAR_REFL) directly because the reflectance would be 0 
		reflectance = albedo;
		// Diffuse
		reflectance += f(hit, outgoing, *outIncoming, MaterialFlags::DIFFUSE_REFL);
		reflectance /= 2;

		// Specular
		*outPDF = 1;
		// Diffuse
		*outPDF += PDF(hit, outgoing, *outIncoming, flags);
		*outPDF /= 2;		
	}

	// END BRDF::Sample_f

	if (Equals(*outPDF, static_cast<Real>(0)))
	{
		return Spectrum<Real, NUM_SPECTRAL_SAMPLES>{0, SpectrumUsage::REFLECTANCE};
	}


	// Finally, convert the sampled incoming vector from local space to world space
	*outIncoming = LocalToWorld(hit, *outIncoming).AsNormalized();
	return reflectance;
}

std::ostream& PT::operator<<(std::ostream& os, const Material& m)
{
	os << "Material (" << m.GetName() << ", albedo = " << m.GetAlbedo() << ", ";
	if (m.HasEmissive())
	{
		os << "emissive = " << m.GetEmissive();
	}
	else
	{
		os << "no emissive";
	}
	os << ", ";
	if (m.HasSpecular())
	{
		os << "specular = " << m.GetSpecular();
	}
	else
	{
		os << "no specular";
	}
	os << ")";
	return os;
}
