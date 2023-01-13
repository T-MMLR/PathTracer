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
		Shape() = default;
		virtual ~Shape() = 0;

		// TODO : add const
		virtual bool Intersects(const Ray<Real>& ray) = 0;
	};
} // namespace PT

#endif