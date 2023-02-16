#include "shapes/CompoundShape.h"

using namespace PT;

CompoundShape::CompoundShape(std::optional<size_t> materialIndex, SceneNode* holderNode,
	std::vector<std::shared_ptr<Shape>> shapes) : Shape{ materialIndex, holderNode }, shapes{ std::move(shapes) }
{
}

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

RayHit CompoundShape::Sample(const Vector2<Real>& sample, Real *outPDF)
{
	size_t shape_index = static_cast<size_t>(std::floor(sample.GetX() * (shapes.size() - 1)));
	// The PDF is 1/n for the light that got selected
	Real pdf_selected_shape = static_cast<Real>(1) / static_cast<Real>(shapes.size());
	RayHit hit = shapes[shape_index]->Sample(sample, outPDF);
	*outPDF *= pdf_selected_shape;
	return hit;
}

Real CompoundShape::Area()
{
	Real area_sum{ 0 };
	for (size_t i = 0; i < shapes.size(); i++)
	{
		area_sum += shapes[i]->Area();
	}
	return area_sum;
}
