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

RayHit Shape::Sample(const RayHit& incoming, const Vector2<Real> sample, Real *outSampledPointPDF) const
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
