#include "Camera.h"

#include "scene/SceneNode.h"

using namespace PT;

std::shared_ptr<SceneNode> Camera::GetNode() const
{
	return node;
}

Matrix4x4<Real> Camera::GetProjectionMatrix() const
{
	return projectionMatrix;
}

void Camera::UpdateProjectionMatrix()
{
	CHECK(nearPlaneDistance >= 0, "The near plane distance needs to be initialized to a valid value.");
	CHECK(farPlaneDistance >= 0, "The far plane distance needs to be initialized to a valid value.");
	CHECK(nearPlaneDistance < farPlaneDistance, "The near plane distance should be strictly lower than the far plane distance.");
	CHECK(horizontalFOV >= 0, "The horizontal FOV needs to be initialized to a valid value.");
	CHECK(aspectRatio >= 0, "The aspect ratio needs to be initialized to a valid value.");
	if (dirty)
	{
		this->projectionMatrix = Matrix4x4<Real>::CreatePerspectiveMatrix(nearPlaneDistance, farPlaneDistance, horizontalFOV, aspectRatio);
		dirty = false;
	}
}

Real Camera::GetNearPlaneDistance() const
{
	return nearPlaneDistance;
}

Real Camera::GetFarPlaneDistance() const
{
	return farPlaneDistance;
}

Real Camera::GetHorizontalFOV() const
{
	return horizontalFOV;
}

Real Camera::GetAspectRatio() const
{
	return aspectRatio;
}

void Camera::SetNearPlaneDistance(Real newNearPlaneDistance)
{
	CHECK(newNearPlaneDistance >= 0, "The near plane distance needs to be initialized to a valid value.");
	CHECK(farPlaneDistance < 0 || newNearPlaneDistance < farPlaneDistance, "The near plane distance should be strictly lower than the far plane distance.");
	dirty = true;
	this->nearPlaneDistance = newNearPlaneDistance;
}

void Camera::SetFarPlaneDistance(Real newFarPlaneDistance)
{
	CHECK(newFarPlaneDistance >= 0, "The far plane distance needs to be initialized to a valid value.");
	CHECK(nearPlaneDistance < 0 || nearPlaneDistance < newFarPlaneDistance, "The near plane distance should be strictly lower than the far plane distance.");
	dirty = true;
	this->farPlaneDistance = newFarPlaneDistance;
}

void Camera::SetHorizontalFOV(Real newHorizontalFOV)
{
	CHECK(newHorizontalFOV >= 0, "The horizontal FOV needs to be initialized to a valid value.");
	dirty = true;
	this->horizontalFOV = newHorizontalFOV;
}

void Camera::SetAspectRatio(Real newAspectRatio)
{
	CHECK(newAspectRatio >= 0, "The aspect ratio needs to be initialized to a valid value.");
	dirty = true;
	this->aspectRatio = newAspectRatio;
}

bool Camera::IsDirty() const
{
	return dirty;
}

std::ostream& PT::operator<<(std::ostream& os, const Camera& c)
{
	os << "Camera(node = " << c.GetNode()->GetName() << ", projection matrix = " << c.GetProjectionMatrix() << ", near plane distance = " << c.GetNearPlaneDistance() << ", far plane distance = " << c.GetFarPlaneDistance() << ", horizontal FOV (degrees) = " << c.GetHorizontalFOV() << ", aspect ratio = " << c.GetAspectRatio() << ")";
	return os;
}
