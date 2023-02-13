#ifndef PT_SHAPE_H
#define PT_SHAPE_H

#pragma once

#include <iostream>
#include <memory>
#include <optional>

#include "PathTracer.h"
#include "ray.h"
#include "SceneNode.h"

namespace PT
{
	// Forward declaration of SceneNode, to avoid recursive header inclusions
	class SceneNode;

	/**
	 * \brief Abstract class for all classes representing a visual shape in the scene, held by a scene node.
	 *
	 * Can contain geometry, meaning that the Intersects method must be overriden.
	 * Can contain a material index (referring to a Material instance in the Scene), as a std::optional.
	 */
	class Shape : public std::enable_shared_from_this<Shape>
	{
	public:
		explicit Shape(const std::optional<size_t>& materialIndex, SceneNode* holderNode);

		explicit Shape(SceneNode* holderNode);

		virtual ~Shape() = default;

		[[nodiscard]] virtual RayHit Intersects(const Ray<Real>& ray) = 0;
		virtual std::ostream& Print(std::ostream& os) const = 0;
		/**
		 * \brief Samples a point on the surface of the shape, return it and its associated PDF.
		 * \param sample The parameters of the point on the surface.
		 * \param outSampledPointPDF The PDF value of the sampled point.
		 * \return The sampled point.
		 */
		virtual RayHit Sample(const Vector2<Real> sample, _Out_ Real *outSampledPointPDF) const = 0;
		virtual Real Area() const = 0;
		Real PDF(const RayHit& hit, const Vector3<Real>& wi) const
		{
			// Intersect sample ray with area light geometry
			Ray ray = hit.RayTowards(wi);

			RayHit light_intersection = holderNode->GetScene()->TraceScene(ray);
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
		virtual RayHit Sample(const RayHit& incoming, const Vector2<Real> sample, _Out_ Real *outSampledPointPDF) const;
		bool HasMaterial() const;
		size_t GetMaterialIndex() const;
		void SetMaterialIndex(size_t newMaterialIndex);

		friend std::ostream& operator<<(std::ostream& os, const Shape& s);
	protected:
		std::optional<size_t> materialIndex;
		SceneNode *const holderNode;
	};
} // namespace PT

#endif