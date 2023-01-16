#include "CompoundShape.h"

using namespace PT;

bool PT::CompoundShape::Intersects(const Ray<Real>& ray)
{
	for (std::shared_ptr<Shape> shape : shapes)
	{
		if (shape->Intersects(ray))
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
