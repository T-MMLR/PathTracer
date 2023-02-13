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

BRDF Material::GetBRDF() const
{
	return brdf;
}

std::ostream& PT::operator<<(std::ostream& os, const Material& m)
{
	os << "Material (" << m.GetName() << ", albedo = " << m.GetAlbedo() << ")";
	return os;
}
