#include "Camera.h"

using namespace PT;

std::shared_ptr<SceneNode> Camera::GetNode() const
{
	return node;
}

Matrix4x4<float> Camera::GetProjectionMatrix() const
{
	return projectionMatrix;
}
