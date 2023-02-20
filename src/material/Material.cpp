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

Spectrum<Real, NUM_SPECTRAL_SAMPLES> Material::f(RayHit& hit, const Vector3<Real>& outgoing,
	const Vector3<Real>& incoming) const
{
	Vector3<Real> wi = WorldToLocal(hit, incoming), wo = WorldToLocal(hit, outgoing);
	// albedo is the reflectance
	// return albedo / std::numbers::pi_v<Real>;

	return Spectrum<Real, NUM_SPECTRAL_SAMPLES>{0, SpectrumUsage::REFLECTANCE};
}

Real Material::PDF(RayHit& hit, const Vector3<Real>& outgoing, const Vector3<Real>& incoming) const
{
	Vector3<Real> wi = WorldToLocal(hit, incoming), wo = WorldToLocal(hit, outgoing);
	// return wo.IsInSameHemisphere(wi) ? AbsCosTheta(wi) / std::numbers::pi_v<Real> : 0;
	return 0;
}

Vector2<Real> Material::ConcentricSampleDisk(const Vector2<Real>& u) const
{
	// Map uniform random numbers to $[-1,1]^2$
	Vector2<Real> uOffset = static_cast<Real>(2) * u - Vector2<Real>{1, 1};

	// Handle degeneracy at the origin
	if (Equals(uOffset.GetX(), static_cast<Real>(0)) && Equals(uOffset.GetY(), static_cast<Real>(0))) return Vector2<Real>{0, 0};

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
	CHECK(d.SqrLength() <= 1, "A point sampled on a disk must be within a radius of 1.");
	// height (y) = 1 - x² - z²
	// Samples the hemisphere, with cosine importance sampling
	Real h = std::sqrt(std::max(static_cast<Real>(0), 1 - d.GetX() * d.GetX() - d.GetY() * d.GetY()));
	return Vector3<Real>{d.GetX(), h, d.GetY()}.AsNormalized();
}

Spectrum<Real, NUM_SPECTRAL_SAMPLES> Material::Sample_f(RayHit& hit, const Vector3<Real>& outgoing,
                                                        const Vector2<Real>& samplePosition, Vector3<Real>* outIncoming, Real* outPDF, bool* outSampledSpecular) const
{
	Vector3<Real> wo = WorldToLocal(hit, outgoing);
	// If the outgoing direction is parallel to the surface, we know that the cosine term cos theta will cancel it
	if (Equals(wo.GetY(), static_cast<Real>(0)))
	{
		return Spectrum<Real, NUM_SPECTRAL_SAMPLES>{0, SpectrumUsage::REFLECTANCE};
	}
	*outPDF = 0;

	// TODO : update https://github.com/mmp/pbrt-v3/blob/aaa552a4b9cbf9dccb71450f47b268e0ed6370e2/src/core/reflection.cpp#L757
	// BEGIN BRDF::Sample_f
	/**outIncoming = CosineSampleHemisphere(samplePosition);
	if (outgoing.GetY() < 0)
	{
		*outIncoming = Vector3<Real>{outIncoming->GetX(), -outIncoming->GetY(), outIncoming->GetZ()};
	}
	*outPDF = PDF(hit, outgoing, *outIncoming);
	Spectrum<Real, NUM_SPECTRAL_SAMPLES> reflectance = f(hit, outgoing, *outIncoming);
	*outSampledSpecular = false;*/
	*outIncoming = Vector3<Real>{ -wo.GetX(), wo.GetY(), -wo.GetZ() };
	*outPDF = 1;
	Spectrum<Real, NUM_SPECTRAL_SAMPLES> reflectance = albedo; // / AbsCosTheta(*outIncoming);
	*outSampledSpecular = true;
	// END BRDF::Sample_f

	if (Equals(*outPDF, static_cast<Real>(0)))
	{
		return Spectrum<Real, NUM_SPECTRAL_SAMPLES>{0, SpectrumUsage::REFLECTANCE};
	}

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
	os << ")";
	return os;
}
