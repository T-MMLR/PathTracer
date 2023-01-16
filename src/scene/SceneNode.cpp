#include "SceneNode.h"

#include "check.h"

using namespace PT;

const std::string SceneNode::DEFAULT_NODE_NAME = "Node";

bool PT::SceneNode::IsRootNode() const
{
	return parent == nullptr;
}

bool PT::SceneNode::IsLeafNode() const
{
	return GetNumChildren() == 0;
}

bool PT::SceneNode::HasShape() const
{
	return shape != nullptr;
}

std::string PT::SceneNode::GetName() const
{
	return name;
}

std::shared_ptr<Shape> PT::SceneNode::GetShape() const
{
	return shape;
}

size_t PT::SceneNode::GetNumChildren() const
{
	return children.size();
}

std::shared_ptr<SceneNode> PT::SceneNode::GetChild(size_t index) const
{
	CHECK(index >= 0 && index < GetNumChildren(), "The child index should be between 0 (inclusive) and GetNumChildren() (exclusive).");
	return children[index];
}

const Vector3<Real>& PT::SceneNode::GetTranslation() const
{
	return translation;
}

Real PT::SceneNode::GetUniformScale() const
{
	return uniformScale;
}

std::ostream& PT::operator<<(std::ostream& os, const SceneNode& m)
{
	os << "Node : " << m.GetName() << "\n";

	if (m.HasShape())
	{
		os << *m.GetShape() << "\n";
	}
	else
	{
		os << "No shape.\n";
	}
	os << " (" << m.GetNumChildren() << " child node(s)) {\n";
	for (unsigned int i = 0; i < m.GetNumChildren(); i++)
	{
		os << *m.GetChild(i) << "\n";
	}
	os << "}";
	return os;
}
