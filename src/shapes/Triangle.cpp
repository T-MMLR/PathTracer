#include "shapes/Triangle.h"

using namespace PT;


RayHit Triangle::Intersects(const SceneNode& holderNode, const Ray<float>& ray) const
{
	return RayHit::NoHit();
}

std::ostream& PT::Triangle::Print(std::ostream& os, const Shape& s) const
{
	const Triangle& triangle = dynamic_cast<const Triangle&>(s);
	os << "Triangle (" << triangle.p0 << ", " << triangle.p1 << ", " << triangle.p2 << ")";
	return os;
}
