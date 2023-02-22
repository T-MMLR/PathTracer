#pragma once

#include <limits>

/**
 * \brief Common type for all numerical computations.
 */
using Real = float;
#define REAL_EPSILON std::numeric_limits<Real>::epsilon()