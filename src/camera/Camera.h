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
		explicit Camera(std::shared_ptr<SceneNode> node, Matrix4x4<Real> projectionMatrix) : node{std::move(node)}, projectionMatrix{
			std::move(projectionMatrix)
		}
		{
			CHECK(this->node != nullptr, "The camera's node shouldn't be null.");
		}

		[[nodiscard]] std::shared_ptr<SceneNode> GetNode() const;
		[[nodiscard]] Matrix4x4<Real> GetProjectionMatrix() const;
		
		friend std::ostream& operator<<(std::ostream& os, const Camera& c);
	private:
		std::shared_ptr<SceneNode> node;
		Matrix4x4<Real> projectionMatrix;
	};
} // namespace PT

#endif