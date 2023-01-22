#include "Camera.h"

#include "SceneNode.h"

using namespace PT;

std::shared_ptr<SceneNode> Camera::GetNode() const
{
	return node;
}

Matrix4x4<Real> Camera::GetProjectionMatrix() const
{
	return projectionMatrix;
}

std::ostream& PT::operator<<(std::ostream& os, const Camera& c)
{
	os << "Camera(node = " << c.GetNode()->GetName() << ", projection matrix = " << c.GetProjectionMatrix() << ")";
	return os;
}
