#ifndef PT_SHAPE_H
#define PT_SHAPE_H

#pragma once

#include <memory>
#include <optional>

#include "PathTracer.h"
#include "scene/SceneNode.h"
#include "ray.h"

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

		/**
		 * \brief Intersection testing between a ray and the shape. If there is no intersection, return RayHit::NoHit().
		 * \param ray The incoming ray.
		 * \return The surface element where the intersection happened, or RayHit::NoHit() if no intersection was found.
		 */
		[[nodiscard]] virtual RayHit Intersects(const Ray<Real>& ray) = 0;
		virtual std::ostream& Print(std::ostream& os) const = 0;
		/**
		 * \brief Samples a point on the surface of the shape, return it and its associated PDF.
		 * \param sample The parameters of the point on the surface.
		 * \param outSampledPointPDF The PDF value of the sampled point.
		 * \return The sampled point.
		 */
		virtual RayHit Sample(const Vector2<Real>& sample, _Out_ Real *outSampledPointPDF) = 0;
		/**
		 * \brief Computes the total area of the shape.
		 * \return The area of the shape.
		 */
		virtual Real Area() = 0;
		/**
		 * \brief Computes the PDF of sampling a point on the surface, given an incoming direction vector (towards this surface), using solid angles.
		 * \param hit The surface element.
		 * \param wi The incoming vector.
		 * \return The PDF.
		 */
		Real PDF(const RayHit& hit, const Vector3<Real>& wi);
		/**
		 * \brief Samples a point, using a sample in [0 ; 1]², on the surface of the shape, return it and its associated PDF.
		 * \param incoming The incoming vector.
		 * \param sample The sample in [0 ; 1]².
		 * \param outSampledPointPDF The PDF of the sampled point.
		 * \return The sampled point on the surface.
		 */
		virtual RayHit Sample(const RayHit& incoming, const Vector2<Real> sample, _Out_ Real *outSampledPointPDF);

		/**
		 * \brief Indicates whether or not this shape has a Material, which can be obtained from the Scene instance and the material index (see GetMaterialIndex).
		 * \return true if the shape has a Material, false otherwise.
		 */
		bool HasMaterial() const;

		/**
		 * \brief Returns the material index to use to get the Material from the scene. Always call HasMaterial first and handle the case where the shape has no material.
		 * \return 
		 */
		size_t GetMaterialIndex() const;
		void SetMaterialIndex(size_t newMaterialIndex);

		friend std::ostream& operator<<(std::ostream& os, const Shape& s);
	protected:
		std::optional<size_t> materialIndex;
		SceneNode *const holderNode;
	};
} // namespace PT

#endif