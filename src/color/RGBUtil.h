#ifndef PT_RGB_UTIL_H
#define PT_RGB_UTIL_H

#pragma once

#include <random>

#include "math/vector.h"
#include "color/Color.h"
#include "PathTracer.h"

namespace PT
{
	inline Vector3<Real> RandomRGBColor(size_t seed)
	{
		/*
		 * The random number generator must be thread_local to avoid any race condition between the three calls to dis(mt) when using
		 * multi-threading. This is seen as random pixel colors within a shape.
		*/
		static thread_local std::mt19937_64 mt;
		static const std::uniform_real_distribution<Real> dis(0, 255);

		mt.seed(seed);
		return Vector3<Real>{ dis(mt), dis(mt), dis(mt) };
	}
} // namespace PT

#endif