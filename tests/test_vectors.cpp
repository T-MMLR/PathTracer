#include <cstdlib>
#include <cassert>

#include "vector.h"
#include "check.h"

using namespace PT;

#ifdef NDEBUG
#undef NDEBUG
#endif

int main()
{
	Vector2<float> a{0.5f, 1.0f};
	CHECK_EQF(a.GetX(), 0.5f);
	CHECK_EQF(a.GetY(), 1.0f);
	CHECK_EQF(a.SqrLength(), 1.25f);
	CHECK_EQF(a.Length(), 1.11803399);
	CHECK_EQ(a.IsZero(), false);
	Vector2<float> normalized_a = a.AsNormalized();
	CHECK_EQF(normalized_a.GetX(), 0.447213595);
	CHECK_EQF(normalized_a.GetY(), 0.89442719f);
	CHECK_EQF(normalized_a.SqrLength(), 1.0f);
	CHECK_EQF(normalized_a.Length(), 1.0f);
	Vector2<float> zero{ 0.0f };
	CHECK_EQ(zero.IsZero(), true);
	CHECK_EQF(zero.SqrLength(), 0.0f);
	CHECK_EQF(zero.Length(), 0.0f);
	Vector2<float> b{ -0.5f, 0.8f };
	CHECK_EQF(a.Dot(b), 0.55f);
	Vector2<float> c{ -0.5f, 0.8f };
	CHECK_EQ(b, c);
	Vector2<float> bPlusC{ -1.0f, 1.6f };
	CHECK_EQ(b + c, bPlusC);
	CHECK_EQ(c + b, bPlusC);
	CHECK_EQ(bPlusC - c, b);
	CHECK_EQ(bPlusC - b, c);
	CHECK_EQ(2.0f * b, bPlusC);
	CHECK_EQ(Vector3<float>::Right().Cross(Vector3<float>::Up()), -Vector3<float>::Forward());
	return EXIT_SUCCESS;
}