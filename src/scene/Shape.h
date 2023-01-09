#ifndef PT_SHAPE_H
#define PT_SHAPE_H

#pragma once

#include "ray.h"

#include "PathTracer.h"

namespace PT
{
	class Shape
	{
	public:
		Shape() = delete;
		virtual ~Shape() = 0;

		bool Intersects(const Ray<Real>& ray);
	};
} // namespace PT

#endif