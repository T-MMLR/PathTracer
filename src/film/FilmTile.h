#ifndef PT_FILM_TILE_H
#define PT_FILM_TILE_H

#pragma once

#include <PathTracer.h>
#include <math/vector.h>

namespace PT
{
	class FilmTile
	{
	public:
		explicit FilmTile(size_t start_x, size_t start_y, size_t end_x, size_t end_y);

		size_t GetWidth() const;
		size_t GetHeight() const;
		size_t GetStartCoordinateX() const;
		size_t GetStartCoordinateY() const;
		size_t GetEndCoordinateX() const;
		size_t GetEndCoordinateY() const;
		bool IsSquare() const;
		Vector3<Real> SampleLocalCoordinates(size_t x, size_t y) const;
		Vector3<Real> SampleFilmCoordinates(size_t x, size_t y) const;
		void AddSampleLocalCoordinates(size_t x, size_t y, Vector3<Real> rgbColor);
		void AddSampleFilmCoordinates(size_t x, size_t y, Vector3<Real> rgbColor);

		~FilmTile()
		{
			delete[] accumulationBuffer;
		}

	private:
		size_t PixelCoordinatesToLinearIndex(size_t x, size_t y) const;

	private:
		size_t startX;
		size_t startY;
		size_t width;
		size_t height;
		Vector3<Real>* accumulationBuffer;
	};
} // namespace PT

#endif