#include <cstdlib>
#include <cassert>

#include "vector.h"
#include "check.h"
#include "SceneNode.h"
#include "Triangle.h"

using namespace PT;

#ifdef NDEBUG
#undef NDEBUG
#endif

int main()
{
	std::shared_ptr<Triangle> triangle = std::make_shared<Triangle>(Vector3<Real>{-10, -10, 0}, Vector3<Real>{-10, 10, 0}, Vector3<Real>{10, -10, 0});
	CHECK_EQ(triangle->GetNormal0(), triangle->GetNormal1());
	CHECK_EQ(triangle->GetNormal1(), triangle->GetNormal2());
	// Verify transitive property
	CHECK_EQ(triangle->GetNormal2(), triangle->GetNormal0());
	CHECK(triangle->GetNormal0().IsNormalized(), "The triangle normal should be normalized.");

	std::shared_ptr<SceneNode> node = std::make_shared<SceneNode>("Node", triangle, Matrix4x4<Real>::Identity());
	node->UpdateGlobalTransformDownwards();
	Ray ray{ Vector3<Real>{-5, -5, 2}, Vector3<Real>::Forward() };
	RayHit hit = node->TraceNode(ray);
	CHECK(hit, "There should be a hit.");
	CHECK_EQF(hit.tValue, 2);
	return EXIT_SUCCESS;
}