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
	CHECK_EQ(RealEqual<int>(0, 0), true);
	CHECK_EQ(RealEqual<int>(1, 1), true);
	CHECK_EQ(RealEqual<int>(-10, -10), true);
	CHECK_EQ(RealEqual<int>(-1, 0), false);
	CHECK_EQ(RealEqual<int>(1, 2), false);
	CHECK_EQ(RealEqual<float>(static_cast<float>(0.99999982125), 1), false);
	return EXIT_SUCCESS;
}