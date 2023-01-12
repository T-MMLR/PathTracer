#include <cstdlib>
#include <cassert>

#include "vector.h"
#include "matrix2.h"
#include "check.h"

using namespace PT;

#ifdef NDEBUG
#undef NDEBUG
#endif

int main()
{
	Vector2<float> a{0.5f, 1.0f};
	Matrix2x2<float> matA{ Vector2<float>{1.0f, 0.0f}, Vector2<float>{0.0f, 1.0f} };
	Matrix2x2<float> identity = Matrix2x2<float>::Identity();
	CHECK_EQ(matA, identity);
	CHECK_EQF(matA.GetElement(0, 0), 1.0f);
	CHECK_EQF(matA.GetElement(1, 0), 0.0f);
	CHECK_EQF(matA.GetElement(0, 1), 0.0f);
	CHECK_EQF(matA.GetElement(1, 1), 1.0f);
	CHECK_EQ(matA * a, a);
	return EXIT_SUCCESS;
}