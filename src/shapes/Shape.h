#ifndef PT_SHAPE_H
#define PT_SHAPE_H

#pragma once

#include <iostream>

#include "ray.h"

#include "PathTracer.h"

namespace PT
{
	class Shape
	{
	public:
		Shape() = default;
		virtual ~Shape() {};

		// TODO : add const
		virtual bool Intersects(const Ray<Real>& ray) = 0;
		virtual std::ostream& Print(std::ostream& os, const Shape& s) const = 0;

		friend std::ostream& operator<<(std::ostream& os, const Shape& s);
	};
} // namespace PT

#endif