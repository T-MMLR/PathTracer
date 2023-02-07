#include "shapes/Shape.h"

using namespace PT;

std::ostream& PT::operator<<(std::ostream& os, const Shape& s)
{
	return s.Print(os, s);
}

bool Shape::HasMaterial() const
{
	return materialIndex.has_value();
}

size_t Shape::GetMaterialIndex() const
{
	CHECK(materialIndex.has_value(), "You should first call HasMaterial before accessing the material index.");
	return materialIndex.value();
}

void Shape::SetMaterialIndex(size_t newMaterialIndex)
{
	materialIndex = newMaterialIndex;
}
