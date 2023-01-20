#include "Camera.h"

using namespace PT;

std::shared_ptr<SceneNode> Camera::GetNode() const
{
	return node;
}

Matrix4x4<Real> Camera::GetProjectionMatrix() const
{
	return projectionMatrix;
}
