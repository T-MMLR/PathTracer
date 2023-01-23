#include <cstdlib>
#include <cassert>
#include <iostream>

#include "vector.h"
#include "matrix2.h"
#include "matrix4.h"
#include "check.h"

using namespace PT;

#ifdef NDEBUG
#undef NDEBUG
#endif

int main()
{
	Vector2<float> a{0.5f, 1.0f};
	Matrix2x2<float> matA{ Vector2<float>{1.0f, 0.0f}, Vector2<float>{0.0f, 1.0f} };
	Matrix2x2<float> matB{ Vector2<float>{1.0f, 4.0f}, Vector2<float>{-8.0f, 0.5f} };
	Matrix2x2<float> matB_list{ 1.0f, 4.0f, -8.0f, 0.5f };
	Matrix2x2<float> matB_times_two{ 2.0f, 8.0f, -16.0f, 1.0f };
	CHECK_EQ(matB, matB_list);
	Matrix2x2<float> matB_transposed{ 1.0 };
	Matrix2x2<float> identity = Matrix2x2<float>::Identity();
	CHECK(!identity.IsZero(), "The identity matrix isn't a zero matrix.");
	CHECK(!identity.IsSingular(), "The identity matrix isn't singular.");
	CHECK_EQ(matA * identity, matA);
	CHECK_EQ(identity.Determinant(), 1);
	CHECK_EQ(matB.Determinant(), 32.5f);
	CHECK_EQ(identity * matA, matA);
	CHECK_EQ(matB * 2.0f, 2.0f * matB);
	CHECK_EQ(matB * 2.0f, matB_times_two);
	CHECK_EQ(matB * 2.0f, matB + matB);
	CHECK_EQ(matB * identity, matB);
	CHECK_EQ(identity * matB, matB);
	Matrix2x2<float> identity_transposed{Matrix2x2<float>::Identity()};
	CHECK_EQ(identity, identity_transposed);
	CHECK_EQ(identity.Inverse(), identity_transposed);
	CHECK_EQ(matA, identity);
	CHECK_EQF(matA.GetElement(0, 0), 1.0f);
	CHECK_EQF(matA.GetElement(1, 0), 0.0f);
	CHECK_EQF(matA.GetElement(0, 1), 0.0f);
	CHECK_EQF(matA.GetElement(1, 1), 1.0f);
	CHECK_EQ(matA * a, a);
	Matrix2x2<float> zero = Matrix2x2<float>::Zero();
	CHECK(zero.IsZero(), "The zero matrix should have IsZero() == true.");
	CHECK(zero.IsSingular(), "The zero matrix is singular.");
	Matrix4x4<float> c{
		{1, 0, 0, 0},
		{0, 0, -1, 0},
		{0, 1, 0, 0 },
		{0, 0, 0, 1},
	};
	Matrix4x4<float> d{
		{-1, 0, 0, 0},
		{0, 1, 0, 0},
		{0, 0, -1, 0},
		{0, 0, 0, 1},
	};
	Matrix4x4<float> c_times_d{
		{-1, 0, 0, 0},
		{0, 0, -1, 0},
		{0, -1, 0, 0},
		{0, 0, 0, 1},
	};
	CHECK_EQ(c * d, c_times_d);
	std::cout << Matrix4x4<float>::CreatePerspectiveMatrix(0.1f, 1000.0f, 10.0f, 1.0f) << std::endl;
	std::cout << Matrix4x4<float>::CreatePerspectiveMatrix(0.1f, 1000.0f, 90.0f, 1.0f) << std::endl;
	return -1;
	// return EXIT_SUCCESS;
}