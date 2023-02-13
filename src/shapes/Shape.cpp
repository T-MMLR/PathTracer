#include "shapes/Shape.h"

using namespace PT;

std::ostream& PT::operator<<(std::ostream& os, const Shape& s)
{
	return s.Print(os);
}

Shape::Shape(const std::optional<size_t>& materialIndex, SceneNode* holderNode): materialIndex{ materialIndex },
	holderNode{ holderNode }
{
	CHECK(holderNode != nullptr, "The holder node of a Shape instance must not be null.");
}

Shape::Shape(SceneNode* holderNode): materialIndex{ std::nullopt },
                                     holderNode{ holderNode }
{
	CHECK(holderNode != nullptr, "The holder node of a Shape instance must not be null.");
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
