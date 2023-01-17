#include "shapes/CompoundShape.h"

using namespace PT;

bool CompoundShape::Intersects(const SceneNode& holderNode, const Ray<float>& ray) const
{
	for (std::shared_ptr<Shape> shape : shapes)
	{
		if (shape->Intersects(holderNode, ray))
		{
			return true;
		}
	}
	return false;
}

std::ostream& PT::CompoundShape::Print(std::ostream& os, const Shape& s) const
{
	const CompoundShape& compound = dynamic_cast<const CompoundShape&>(s);
	os << "CompoundShape : " << compound.shapes.size() + " shape(s) {\n";
	for (std::shared_ptr<Shape> shape : compound.shapes)
	{
		os << *shape << "\n";
	}
	os << "}";
	return os;
}
