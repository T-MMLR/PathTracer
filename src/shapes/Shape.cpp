#include "shapes/Shape.h"

using namespace PT;

std::ostream& PT::operator<<(std::ostream& os, const Shape& s)
{
	os << "[Material = ";
	if (s.HasMaterial())
	{
		os << s.GetMaterialIndex();
	}
	else
	{
		os << "None";
	}
	os << "] ";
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

Real Shape::PDF(const RayHit& hit, const Vector3<Real>& wi)
{
	// Intersect sample ray with area light geometry
	Ray<Real> ray = hit.RayTowards(wi);

	RayHit light_intersection{ hit.HitNode->GetScene()->TraceScene(ray) };
	if (!light_intersection.HasHit())
	{
		return static_cast<Real>(0);
	}

	// Convert light sample weight to solid angle measure
	Real pdf = (hit.HitPosition - light_intersection.HitPosition).SqrLength() /
		(std::abs(light_intersection.HitNormal.Dot(-wi)) * Area());
	if (std::isinf(pdf))
	{
		pdf = static_cast<Real>(0);
	}
	return pdf;
}

RayHit Shape::Sample(const RayHit& incoming, const Vector2<Real> sample, Real *outSampledPointPDF)
{
    // Sample writes to outSampledDirectionPDF, initializing it
    RayHit output = Sample(sample, outSampledPointPDF);
    Vector3<Real> wi = output.HitPosition - incoming.HitPosition;
    if (Equals(wi.SqrLength(), static_cast<Real>(0)))
    {
        *outSampledPointPDF = 0;
    }
    else {
        wi = wi.AsNormalized();
        // Convert from area measure, as returned by the Sample() call
        // above, to solid angle measure.

        Real abs_dot = std::abs(output.HitNormal.Dot(-wi));
        Real distance_squared = (incoming.HitPosition - output.HitPosition).SqrLength();
        // We can use *= here because outSampledDirectionPDF was initialized by the overridden Sample
        *outSampledPointPDF *= distance_squared / abs_dot;
        if (std::isinf(*outSampledPointPDF))
        {
            *outSampledPointPDF = 0;
        }
    }
    return output;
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
