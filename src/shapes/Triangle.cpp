#include <utility>

#include "shapes/Triangle.h"

#include "SceneNode.h"

using namespace PT;


RayHit Triangle::Intersects(const Ray<Real>& ray)
{
	/*
	 * Möller-Trumbore algorithm
	 * https://cadxfem.org/inf/Fast%20MinimumStorage%20RayTriangle%20Intersection.pdf
	 * https://fr.wikipedia.org/wiki/Algorithme_d%27intersection_de_M%C3%B6ller%E2%80%93Trumbore
	 *
	 * A triangle is defined by three points in local node space : p0, p1, p2.
	 * It expects the points to be in counter-clockwise order :
	 *
	 * p2
	 * | \
	 * |  \
	 * p0--p1
	 * p0->p1->p2 goes counter-clockwise.
	 *
	 * First, we need to transform them to world space.
	 *
	 * Barycentric coordinates allow to express the position of any point P on the triangle with*
	 * a triplet of real values (u, v, w), which verify u+v+w=1.
	 *
	 * P = u*p0 + v*p1 + w*p2
	 *
	 * We can express w as :
	 *
	 * w = 1 - u - v
	 *
	 * P becomes :
	 *
	 * P = p0 + u * p0p1 + v * p0p2 with u + v <= 1
	 * P = p0 + u * (p1 - p0) + v * (p2 - p0)
	 * P = p0 + u * p1 - u * p0 + v * p2 - v * p0
	 * P = (1 - u - v) * p0 + u * p1 + v * p2
	 *
	 * All the coordinates u, v, w must be within [0 ; 1], otherwise the point will be outside the triangle.
	 *
	 *	Vector3<Real> non_normalized_normal = p0p1.Cross(p0p2);
	 *	The cross product length is the area of the parallelogram (||p0p1||*||p0p2||*sin(angle(p0p1, p0p2))), the triangle area is half of the parallelogram area
	 *	Real triangle_area = non_normalized_normal.Length() / 2;
	 *
	 * The ray parametric equation is :
	 *
	 * P = O + t * D
	 *
	 * (O is the origin point and D is the normalized direction vector)
	 *
	 * We get :
	 *
	 * O + t * D = p0 + u * (p1 - p0) + v * (p2 - p0)
	 *
	 */

	// Swap points p2 and p1 from clock-wise to counter-clockwise for the algorithm
	Vector3<Real> p0_world = holderNode->GetGlobalTransform().Transform(p0);
	Vector3<Real> p1_world = holderNode->GetGlobalTransform().Transform(p2);
	Vector3<Real> p2_world = holderNode->GetGlobalTransform().Transform(p1);
	// First edge
	Vector3<Real> p0p1 = p1_world - p0_world;
	// Second edge
	Vector3<Real> p0p2 = p2_world - p0_world;

	Vector3<Real> h = ray.GetNormalizedDirection().Cross(p0p2);

	Real edge_dot_dir = p0p1.Dot(h);
	// If the ray direction is parallel to the triangle, h is a normal vector, therefore dot(h, p0p1) is close to 0 (perpendicular)
	// Remove the abs to enable backface culling
	if (std::abs(edge_dot_dir) < REAL_EPSILON)
	{
		return RayHit::NoHit();
	}

	// We know that edge_dot_dir is not zero
	Real f = 1 / edge_dot_dir;

	Vector3<Real> s = ray.GetOrigin() - p0_world;
	Real u = f * s.Dot(h);

	if (u < 0 || u > 1)
	{
		// Outside the triangle
		return RayHit::NoHit();
	}

	Vector3<Real> q = s.Cross(p0p1);
	Real v = f * ray.GetNormalizedDirection().Dot(q);
	if (v < 0 || u + v > 1)
	{
		// Outside the triangle
		return RayHit::NoHit();
	}

	Real tValue = f * p0p2.Dot(q);
	if (tValue > REAL_EPSILON)
	{
		Vector3<Real> local_normal = InterpolateNormal(u, v).AsNormalized();
		Vector3<Real> world_normal = holderNode->GetGlobalTransform().Transform(local_normal, false).AsNormalized();
		CHECK(world_normal.IsNormalized(), "The world space normal vector should be normalized.");
		return RayHit{ tValue, ray(tValue), world_normal, Vector2<Real>{u, v}, holderNode, shared_from_this() };
	}
	else
	{
		// The triangle is on the opposite side if the ray, there is an intersection in -ray.GetNormalizedDirection()
		return RayHit::NoHit();
	}
}

std::ostream& Triangle::Print(std::ostream& os) const
{
	os << "Triangle (" << p0 << ", " << p1 << ", " << p2 << ")";
	return os;
}

Vector3<Real> Triangle::GetVertex0() const
{
	return p0;
}

Vector3<Real> Triangle::GetVertex1() const
{
	return p1;
}

Vector3<Real> Triangle::GetVertex2() const
{
	return p2;
}

Vector3<Real> Triangle::GetNormal0() const
{
	return normal0;
}

Vector3<Real> Triangle::GetNormal1() const
{
	return normal1;
}

Vector3<Real> Triangle::GetNormal2() const
{
	return normal2;
}

Vector3<Real> Triangle::InterpolateNormal(Real u, Real v) const
{
	// Barycentric interpolation
	Real w = 1 - u - v;
	CHECK(Equals(u + v + w, static_cast<Real>(1)), "u + v + w should be equal to 1.");
	return normal0 * w + u * normal2 + v * normal1;
}

Vector3<Real> Triangle::InterpolateNormal(const Vector2<Real>& uv) const
{
	return InterpolateNormal(uv.GetX(), uv.GetY());
}

Vector3<Real> Triangle::InterpolatePosition(Real u, Real v) const
{
	Real w = 1 - u - v;
	CHECK(Equals(u + v + w, static_cast<Real>(1)), "u + v + w should be equal to 1.");
	return p0 * w + u * p2 + v * p1;
}

Vector3<Real> Triangle::InterpolatePosition(const Vector2<Real>& uv) const
{
	return InterpolatePosition(uv.GetX(), uv.GetY());
}

Vector2<Real> Triangle::UniformSampleToBarycentricCoordinates(const Vector2<Real>& uv) const
{
	Real s_x = std::sqrt(uv.GetX());
	return Vector2<Real>{1 - s_x, uv.GetY() * s_x};
}

RayHit Triangle::Sample(const Vector2<Real>& sample, Real *outSampledPointPDF)
{
	Vector2<Real> barycentric_coordinates = UniformSampleToBarycentricCoordinates(sample);

	Vector3<Real> interpolated_position_ws = holderNode->GetGlobalTransform().Transform(InterpolatePosition(barycentric_coordinates));
	Vector3<Real> interpolated_normal_ws = holderNode->GetGlobalTransform().Transform(InterpolateNormal(barycentric_coordinates).AsNormalized()).AsNormalized();
	// TODO : maybe interpolated_normal_ws = Faceforward(cross_product_normals, interpolated_normal_ws);
	*outSampledPointPDF = static_cast<Real>(1) / Area();
	return RayHit{ 0, interpolated_position_ws, interpolated_normal_ws, barycentric_coordinates, holderNode, shared_from_this() };
}

Real Triangle::Area()
{
	Vector3<Real> p0_world = holderNode->GetGlobalTransform().Transform(p0);
	Vector3<Real> p1_world = holderNode->GetGlobalTransform().Transform(p2);
	Vector3<Real> p2_world = holderNode->GetGlobalTransform().Transform(p1);
	return (p1_world - p0_world).Cross(p2_world - p0_world).Length() / static_cast<Real>(2);
}
