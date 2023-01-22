#include "shapes/CompoundShape.h"

#include "SceneNode.h"

using namespace PT;

RayHit CompoundShape::Intersects(SceneNode& holderNode, const Ray<Real>& ray)
{
	RayHit closest = RayHit::NoHit();
	for (std::shared_ptr<Shape> shape : shapes)
	{
		RayHit hit = shape->Intersects(holderNode, ray);
		if (hit && (!closest || hit.tValue < closest.tValue))
		{
			closest = hit;
		}
	}
	return closest;
}

std::ostream& PT::CompoundShape::Print(std::ostream& os, const Shape& s) const
{
	const CompoundShape& compound = dynamic_cast<const CompoundShape&>(s);
	os << "CompoundShape : " << compound.shapes.size() << " shape(s) {\n";
	for (const std::shared_ptr<Shape>& shape : compound.shapes)
	{
		os << *shape << "\n";
	}
	os << "}";
	return os;
}
