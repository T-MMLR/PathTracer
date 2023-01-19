#include "Camera.h"

using namespace PT;

std::shared_ptr<SceneNode> Camera::GetNode() const
{
	return node;
}

Matrix4x4<Real> Camera::GetProjectionMatrix() const
{
	// TODO : replace
	return Matrix4x4<Real>::CreatePerspectiveMatrix(0.1f, 1000.0f, 45.0f)/*projectionMatrix*/;
}
