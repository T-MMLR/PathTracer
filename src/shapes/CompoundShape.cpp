#include "shapes/CompoundShape.h"

using namespace PT;

RayHit CompoundShape::Intersects(const SceneNode& holderNode, const Ray<float>& ray) const
{
	for (std::shared_ptr<Shape> shape : shapes)
	{
		RayHit hit = shape->Intersects(holderNode, ray);
		if (hit)
		{
			return hit;
		}
	}
	return RayHit::NoHit();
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
