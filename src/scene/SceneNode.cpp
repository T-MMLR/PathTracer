#include "scene/SceneNode.h"

#include "check.h"

using namespace PT;

const std::string SceneNode::DEFAULT_NODE_NAME = "Node";

SceneNode::SceneNode(std::string name, std::shared_ptr<Shape> shape, Scene *scene, Matrix4x4<Real> localTransform,
	std::shared_ptr<SceneNode> parent, std::vector<std::shared_ptr<SceneNode>> children):
	name{ std::move(name) }, parent{ std::move(parent) }, scene{ scene }, children{ std::move(children) }, shape{ std::move(shape) },
	localTransform{std::move(localTransform)}
{
	CHECK(scene != nullptr, "Scene must not be null.");
}

static SceneNode* RecursiveNodeMatch(std::function<bool(const SceneNode&)> predicate, SceneNode *currentNode)
{
	if (predicate(*currentNode))
	{
		return currentNode;
	}
	else
	{
		for (size_t i = 0; i < currentNode->GetNumChildren(); i++)
		{
			SceneNode *matched = RecursiveNodeMatch(predicate, currentNode->GetChild(i).get());
			if (matched != nullptr)
			{
				return matched;
			}
		}
	}
	return nullptr;
}

SceneNode* SceneNode::GetFirstNodeMatching(std::function<bool(const SceneNode&)> predicate)
{
	return RecursiveNodeMatch(predicate, this);
}

static void RecursiveNodesMatch(std::function<bool(const SceneNode&)> predicate, SceneNode *currentNode, std::vector<SceneNode*>& matchingNodes)
{
	if (predicate(*currentNode))
	{
		matchingNodes.push_back(currentNode);
	}

	for (size_t i = 0; i < currentNode->GetNumChildren(); i++)
	{
		RecursiveNodesMatch(predicate, currentNode->GetChild(i).get(), matchingNodes);
	}
}

std::vector<SceneNode*> SceneNode::GetAllNodesMatching(
	std::function<bool(const SceneNode&)> predicate)
{
	std::vector<SceneNode*> matching_nodes{};
	RecursiveNodesMatch(predicate, this, matching_nodes);
	return matching_nodes;
}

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

Scene* SceneNode::GetScene() const
{
	return scene;
}

const std::string& PT::SceneNode::GetName() const
{
	return name;
}

std::shared_ptr<SceneNode> SceneNode::FindNodeByName(const std::string& nodeName)
{
	if (GetName() == nodeName)
	{
		return shared_from_this();
	}
	else if (!IsLeafNode())
	{
		for (std::shared_ptr<SceneNode> child : children)
		{
			std::shared_ptr<SceneNode> node_in_child = child->FindNodeByName(nodeName);
			if (node_in_child != nullptr)
			{
				return node_in_child;
			}
		}
	}
	return nullptr;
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
	CHECK(index < GetNumChildren(), "The child index should be between 0 (inclusive) and GetNumChildren() (exclusive).");
	return children[index];
}

Matrix4x4<Real> SceneNode::GetLocalTransform() const
{
	return localTransform;
}

Matrix4x4<Real> SceneNode::GetGlobalTransform() const
{
	return globalTransform;
}

RayHit SceneNode::TraceNode(const Ray<Real>& ray)
{
	RayHit shape_ray_hit = RayHit::NoHit();
	if (HasShape())
	{
		shape_ray_hit = GetShape()->Intersects(ray);
		/*if (shape_ray_hit)
		{
			return shape_ray_hit;
		}*/
	}

	RayHit closest = shape_ray_hit;

	if (!IsLeafNode())
	{
		for (std::shared_ptr<SceneNode> child : children)
		{
			RayHit child_ray_hit = child->TraceNode(ray);
			if (child_ray_hit && (!closest || child_ray_hit.tValue < closest.tValue))
			{
				closest = child_ray_hit;
			}
		}
	}
	return closest;
}

void SceneNode::UpdateGlobalTransformDownwards()
{
	if (IsRootNode())
	{
		globalTransform = localTransform;
	}
	else
	{
		globalTransform = parent->GetGlobalTransform() * localTransform;
	}

	if (!IsLeafNode())
	{
		for (const std::shared_ptr<SceneNode>& child : children)
		{
			child->UpdateGlobalTransformDownwards();
		}
	}
}

std::ostream& PT::operator<<(std::ostream& os, const SceneNode& m)
{
	os << "Node : " << m.GetName() << "\n";
	os << "LocalTransform : " << m.GetLocalTransform() << "\n";
	os << "GlobalTransform : " << m.GetGlobalTransform() << "\n";

	if (m.HasShape())
	{
		os << *m.GetShape() << "\n";
	}
	else
	{
		os << "No shape.\n";
	}
	if (!m.IsLeafNode())
	{
		os << "(" << m.GetNumChildren() << " child node(s)) {\n";
		for (unsigned int i = 0; i < m.GetNumChildren(); i++)
		{
			os << *m.GetChild(i) << "\n";
		}
		os << "}";
	}
	return os;
}
