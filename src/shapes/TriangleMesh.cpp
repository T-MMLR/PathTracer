#include "shapes/TriangleMesh.h"

#include "SceneNode.h"

using namespace PT;

TriangleMesh::TriangleMesh(SceneNode* holderNode, std::vector<Triangle> triangles): Shape{ holderNode }, triangles{ std::move(triangles) }
{
}

TriangleMesh::TriangleMesh(const std::optional<size_t>& materialIndex, SceneNode* holderNode,
	std::vector<Triangle> triangles): Shape{ materialIndex, holderNode }, triangles{ std::move(triangles) }
{
}

RayHit TriangleMesh::Intersects(const Ray<Real>& ray)
{
	RayHit closest = RayHit::NoHit();
	for (Triangle& triangle : triangles)
	{
		RayHit hit = triangle.Intersects(holderNode, ray);
		if (hit && (!closest || hit.tValue < closest.tValue))
		{
			closest = hit;
		}
	}
	return closest;
}

std::ostream& PT::TriangleMesh::Print(std::ostream& os) const
{
	os << "TriangleMesh : " << triangles.size() << " triangle(s) {\n";
	for (const Triangle& triangle : triangles)
	{
		triangle.Print(os);
		os << "\n";
	}
	os << "}";
	return os;
}
