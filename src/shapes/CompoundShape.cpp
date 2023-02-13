#include "shapes/CompoundShape.h"

using namespace PT;

CompoundShape::CompoundShape(SceneNode* holderNode, std::vector<std::shared_ptr<Shape>> shapes) : Shape{holderNode}, shapes{ std::move(shapes) }
{
}

RayHit CompoundShape::Intersects(const Ray<Real>& ray)
{
	RayHit closest = RayHit::NoHit();
	for (const std::shared_ptr<Shape>& shape : shapes)
	{
		RayHit hit = shape->Intersects(ray);
		if (hit && (!closest || hit.tValue < closest.tValue))
		{
			closest = hit;
		}
	}
	return closest;
}

std::ostream& CompoundShape::Print(std::ostream& os) const
{
	os << "CompoundShape : " << shapes.size() << " shapes(s) {\n";
	for (const std::shared_ptr<Shape>& shape : shapes)
	{
		os << *shape << "\n";
	}
	os << "}";
	return os;
}
