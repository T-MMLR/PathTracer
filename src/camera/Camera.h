#ifndef PT_CAMERA_H
#define PT_CAMERA_H

#pragma once

#include <memory> // std::shared_ptr
#include <string> // std::string
#include <vector>
#include <utility> // std::move

#include "PathTracer.h"
#include "math/matrix4.h"

namespace PT
{
	class SceneNode;

	class Camera
	{
	public:
		/**
		 * \brief Constructs a Camera instance, transformed by a node of the scene and using an explicit projection matrix.
		 * In this case, the fields nearPlaneDistance, farPlaneDistance, horizontalFOV and aspectRatio will be initialized to -1,
		 * which means that they can not be used to update the camera matrix.
		 * \param node The node that transforms the camera.
		 * \param projectionMatrix An explicit projection matrix.
		 */
		explicit Camera(std::shared_ptr<SceneNode> node, Matrix4x4<Real> projectionMatrix) : node{std::move(node)}, projectionMatrix{
			                                                                                     std::move(projectionMatrix)
		                                                                                     }, nearPlaneDistance{-1}, farPlaneDistance{-1}, horizontalFOV{-1}, aspectRatio{-1}, dirty{false}
		{
			CHECK(this->node != nullptr, "The camera's node shouldn't be null.");
		}

		explicit Camera(std::shared_ptr<SceneNode> node, Real nearPlaneDistance, Real farPlaneDistance, Real horizontalFOVDegrees, Real aspectRatio) : node{ std::move(node) }, nearPlaneDistance{ nearPlaneDistance }, farPlaneDistance{ farPlaneDistance }, horizontalFOV{ horizontalFOVDegrees }, aspectRatio{ aspectRatio }, dirty{true}
		{
			CHECK(this->node != nullptr, "The camera's node shouldn't be null.");
			UpdateProjectionMatrix();
		}

		[[nodiscard]] std::shared_ptr<SceneNode> GetNode() const;
		[[nodiscard]] Matrix4x4<Real> GetProjectionMatrix() const;
		void UpdateProjectionMatrix();
		Real GetNearPlaneDistance() const;
		Real GetFarPlaneDistance() const;
		Real GetHorizontalFOV() const;
		Real GetAspectRatio() const;
		void SetNearPlaneDistance(Real nearPlaneDistance);
		void SetFarPlaneDistance(Real farPlaneDistance);
		void SetHorizontalFOV(Real horizontalFOV);
		void SetAspectRatio(Real aspectRatio);
		bool IsDirty() const;

		static constexpr Real DEFAULT_HORIZONTAL_FOV{ 90.0f };
		static constexpr Real DEFAULT_NEAR_PLANE_DISTANCE{ 0.1f };
		static constexpr Real DEFAULT_FAR_PLANE_DISTANCE{ 0.1f };
		
		friend std::ostream& operator<<(std::ostream& os, const Camera& c);

	private:
		std::shared_ptr<SceneNode> node;
		Matrix4x4<Real> projectionMatrix;
		Real nearPlaneDistance;
		Real farPlaneDistance;
		Real horizontalFOV;
		Real aspectRatio;
		bool dirty;
	};
} // namespace PT

#endif;