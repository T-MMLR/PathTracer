#ifndef PT_FILM_H
#define PT_FILM_H

#pragma once

#include <memory> // std::shared_ptr
#include <string> // std::string
#include <vector>
#include <utility> // std::move

#define NOMINMAX
#include <windows.h>
#include <wingdi.h>

#include "PathTracer.h"
#include "shapes/Shape.h"
#include "math/matrix4.h"

// TODO : https://vertexwahn.de/2021/02/28/imagereconstruction/
namespace PT
{
	class Film
	{
	public:
		explicit Film(size_t width, size_t height, size_t samplesPerPixel=1);
		void AddSample(std::pair<size_t, size_t> pixelCoordinates, Vector3<Real> rgbColor) const;
		size_t GetWidth() const;
		size_t GetHeight() const;
		void Resize(size_t newWidth, size_t newHeight);
		Real GetAspectRatio() const;
		[[nodiscard]] std::pair<size_t, size_t> NormalizedCoordinatesToPixel(Vector2<Real> normalizedCoordinates) const;
		// TODO : perform gamma correction
		void Resolve();
		uint32_t* GetBgrBuffer() const;

		static constexpr uint32_t RGBToBGR(Vector3<Real> rgb);

		static constexpr uint32_t DEFAULT_BUFFER_BGR_COLOR = RGB(0, 100, 25);
	private:
		size_t PixelCoordinatesToLinearIndex(std::pair<size_t, size_t> pixelCoordinates) const;
		size_t width;
		size_t height;
		size_t samplesPerPixel;
		uint32_t *bgrBuffer;
		Vector3<Real>* accumulationBuffer;

	};
} // namespace PT

#endif