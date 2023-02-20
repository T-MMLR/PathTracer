#ifndef PT_FILM_H
#define PT_FILM_H

#pragma once

#include <memory> // std::shared_ptr
#include <string> // std::string
#include <vector>
#include <utility> // std::move
#include <variant> // std::variant

#define NOMINMAX
#include <windows.h>
#include <wingdi.h>

#include "PathTracer.h"
#include "math/bounds.h"
#include "util/Semaphore.h"
#include "film/FilmTile.h"
#include "color/Color.h"
#include "film/AOV.h"

// TODO : https://vertexwahn.de/2021/02/28/imagereconstruction/
namespace PT
{
	enum class FilmOutput : uint32_t
	{
		WINDOW = 1,
		FILE = 2,
		BOTH = 3,
	};

	class Film
	{
	public:
		explicit Film(size_t width, size_t height, AOV aov = AOV::BEAUTY, size_t samplesPerPixel=1, FilmOutput output = FilmOutput::BOTH);
		~Film();
		void AddRenderedTile(const FilmTile& renderedTile);
		size_t GetWidth() const;
		size_t GetHeight() const;
		size_t GetNumTilesX() const;
		size_t GetNumTilesY() const;
		void Resize(size_t newWidth, size_t newHeight);
		void SetAOV(AOV newAOV);
		AOV GetAOV() const;
		Real GetAspectRatio() const;
		size_t GetSamplesPerPixel() const;
		[[nodiscard]] std::pair<size_t, size_t> NormalizedCoordinatesToPixel(Vector2<Real> normalizedCoordinates) const;
		// TODO : perform gamma correction
		void Resolve();
		void Clear();
		Bounds2<size_t> GetBounds() const;
		[[nodiscard]] uint32_t* GetBgrBuffer() const;
		[[nodiscard]] std::variant<uint8_t*, float*> GetImageBuffer() const;
		constexpr bool OutputsTo(FilmOutput out) const;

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
		AOV aov;
		size_t samplesPerPixel;
		FilmOutput output;
		/**
		 * \brief Display buffer, for windows. Array of BGR values, encoded in uint32_t
		 */
		uint32_t *bgrBuffer;
		/**
		 * \brief Output buffer, to image file.
		 */
		std::variant<uint8_t*, float*> imageBuffer;
		Vector3<Real>* accumulationBuffer;

	};
} // namespace PT

#endif