#include "material/Material.h"

using namespace PT;

const std::string Material::DEFAULT_MATERIAL_NAME = "Default Material";

Material::Material(const std::string& name, const Spectrum<Real, NUM_SPECTRAL_SAMPLES>& albedo) : name{ name },
albedo{ albedo }
{
}

const std::string& Material::GetName() const
{
	return name;
}

Spectrum<Real, NUM_SPECTRAL_SAMPLES> Material::GetAlbedo() const
{
	return albedo;
}

std::ostream& PT::operator<<(std::ostream& os, const Material& m)
{
	os << "Material (" << m.GetName() << ", albedo = " << m.GetAlbedo() << ")";
	return os;
}
