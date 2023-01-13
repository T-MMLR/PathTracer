#include "CompoundShape.h"

using namespace PT;

bool PT::CompoundShape::Intersects(const Ray<Real>& ray)
{
	for (Shape& shape : shapes)
	{
		if (shape.Intersects(ray))
		{
			return true;
		}
	}
	return false;
}
