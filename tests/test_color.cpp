#include <cstdlib>
#include <cassert>

#include "vector.h"
#include "CIE.h"
#include "RGBUtil.h"
#include "Color.h"
#include "check.h"

using namespace PT;

#ifdef NDEBUG
#undef NDEBUG
#endif

int main()
{
	RGB255Color orange{ Vector3<Real>{255, 178, 51} };
	CHECK_EQ(orange.r, 255);
	CHECK_EQ(orange.g, 178);
	CHECK_EQ(orange.b, 51);
	Vector3<float> orange01 = orange.To01<float>();
	CHECK_EQF(orange01.GetX(), 1.0f);
	CHECK_EQF(orange01.GetY(), 0.698039f);
	CHECK_EQF(orange01.GetZ(), 0.2f);
	Vector3<float> orange01_linear = GammaCorrectedToLinear(orange01);
	CHECK_EQF(orange01_linear.GetX(), 1.0f);
	CHECK_EQF(orange01_linear.GetY(), 0.4452012481f);
	CHECK_EQF(orange01_linear.GetZ(), 0.03310476656f);
	Vector3<float> xyz = LinearRGBToXYZ(orange01_linear);
	CHECK_EQF(xyz.GetX(), 0.577579379f);
	CHECK_EQF(xyz.GetY(), 0.533398032f);
	CHECK_EQF(xyz.GetZ(), 0.103834063f);
	return EXIT_SUCCESS;
}