#include "film/FilmTile.h"
#include "film/Film.h"

using namespace PT;

FilmTile::FilmTile(size_t start_x, size_t start_y, size_t end_x, size_t end_y) : startX{ start_x }, startY{ start_y }, width{ end_x - start_x }, height{ end_y - start_y }, accumulationBuffer{ nullptr }
{
	CHECK(end_x > start_x, "The tile width should be strictly greater than 0.");
	CHECK(end_y > start_y, "The tile height should be strictly greater than 0.");
	accumulationBuffer = new Vector3<Real>[width * height];
	std::fill_n(accumulationBuffer, width * height, Film::DEFAULT_BUFFER_CLEAR_COLOR);
}

size_t FilmTile::GetWidth() const
{
	return width;
}

size_t FilmTile::GetHeight() const
{
	return height;
}

size_t FilmTile::GetStartCoordinateX() const
{
	return startX;
}

size_t FilmTile::GetStartCoordinateY() const
{
	return startY;
}

size_t FilmTile::GetEndCoordinateX() const
{
	return startX + width;
}

size_t FilmTile::GetEndCoordinateY() const
{
	return startY + height;
}

bool FilmTile::IsSquare() const
{
	return width == height;
}

Vector3<Real> FilmTile::SampleLocalCoordinates(size_t x, size_t y) const
{
	CHECK(x < width, "The x coordinate in FilmTile::AddSample is a relative x coordinate that should be < tile's width.");
	CHECK(y < height, "The y coordinate in FilmTile::AddSample is a relative y coordinate that should be < tile's height.");
	return accumulationBuffer[PixelCoordinatesToLinearIndex(x, y)];
}

Vector3<Real> FilmTile::SampleFilmCoordinates(size_t x, size_t y) const
{
	size_t local_x = x - startX;
	size_t local_y = y - startY;
	return SampleLocalCoordinates(local_x, local_y);
}

void FilmTile::AddSampleLocalCoordinates(size_t x, size_t y, Vector3<Real> rgbColor)
{
	CHECK(x < width, "The x coordinate in FilmTile::AddSample is a relative x coordinate that should be < tile's width.");
	CHECK(y < height, "The y coordinate in FilmTile::AddSample is a relative y coordinate that should be < tile's height.");
	accumulationBuffer[PixelCoordinatesToLinearIndex(x, y)] += rgbColor;
}

void FilmTile::AddSampleFilmCoordinates(size_t x, size_t y, Vector3<Real> rgbColor)
{
	size_t local_x = x - startX;
	size_t local_y = y - startY;
	AddSampleLocalCoordinates(local_x, local_y, rgbColor);
}

size_t FilmTile::PixelCoordinatesToLinearIndex(size_t x, size_t y) const
{
	return x + y * width;
}
