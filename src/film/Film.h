#ifndef PT_FILM_H
#define PT_FILM_H

#pragma once

#include <memory> // std::shared_ptr
#include <string> // std::string
#include <vector>
#include <utility> // std::move

#include "PathTracer.h"
#include "shapes/Shape.h"
#include "scene/SceneLoader.h"
#include "math/matrix4.h"

// TODO : https://vertexwahn.de/2021/02/28/imagereconstruction/
namespace PT
{
	class Film
	{
	public:
		void AddSample(std::pair<size_t, size_t> pixelCoordinates, Vector3<Real> rgbColor) const;
		size_t GetWidth() const;
		size_t GetHeight() const;
		Real GetAspectRatio() const;
		std::pair<size_t, size_t> NormalizedCoordinatesToPixel(Vector2<T> normalizedCoordinates) const;
		// TODO : perform gamma correction
		uint32_t* ConvertToDisplayBuffer();
	private:
		void Resolve();
		size_t width;
		size_t height;

	};
} // namespace PT

#endif