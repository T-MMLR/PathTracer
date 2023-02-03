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
#include "math/bounds.h"
#include "util/Semaphore.h"
#include "film/FilmTile.h"
#include "color/Color.h"

// TODO : https://vertexwahn.de/2021/02/28/imagereconstruction/
namespace PT
{
	class Film
	{
	public:
		explicit Film(size_t width, size_t height, size_t samplesPerPixel=1);
		~Film();
		void AddRenderedTile(const FilmTile& renderedTile);
		size_t GetWidth() const;
		size_t GetHeight() const;
		size_t GetNumTilesX() const;
		size_t GetNumTilesY() const;
		void Resize(size_t newWidth, size_t newHeight);
		Real GetAspectRatio() const;
		size_t GetSamplesPerPixel() const;
		[[nodiscard]] std::pair<size_t, size_t> NormalizedCoordinatesToPixel(Vector2<Real> normalizedCoordinates) const;
		// TODO : perform gamma correction
		void Resolve();
		void Clear();
		Bounds2<size_t> GetBounds() const;
		[[nodiscard]] uint32_t* GetBgrBuffer() const;

		// TODO : move to a color file
		static constexpr uint32_t RGBToBGR(Vector3<Real> rgb);

		static constexpr uint32_t DEFAULT_BUFFER_BGR_COLOR{ RGB(0, 100, 25) };
		static constexpr Vector3<Real> DEFAULT_BUFFER_CLEAR_COLOR{ 0 };
		static constexpr Vector3<Real> ERROR_COLOR{ 255, 0, 255 };
		static constexpr size_t TILE_SIZE{ 16 };
	private:
		size_t PixelCoordinatesToLinearIndex(size_t x, size_t y) const;
		
	private:
		std::mutex accumulationBufferMutex;
		size_t width;
		size_t height;
		size_t samplesPerPixel;
		uint32_t *bgrBuffer;
		Vector3<Real>* accumulationBuffer;

	};
} // namespace PT

#endif