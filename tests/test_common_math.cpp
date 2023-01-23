#include <numbers>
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
	CHECK_EQ(Equals<int>(0, 0), true);
	CHECK_EQ(Equals<int>(1, 1), true);
	CHECK_EQ(Equals<int>(-10, -10), true);
	CHECK_EQ(Equals<int>(-1, 0), false);
	CHECK_EQ(Equals<int>(1, 2), false);
	CHECK_EQ(Equals<float>(static_cast<float>(0.99999982125), 1), true);
	CHECK_EQF(DegToRad<float>(180), std::numbers::pi_v<float>);
	CHECK_EQF(DegToRad<float>(0), 0);
	CHECK_EQF(DegToRad<float>(90), std::numbers::pi_v<float> / 2);
	return EXIT_SUCCESS;
}