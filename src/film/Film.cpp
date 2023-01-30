#include "film/Film.h"

using namespace PT;


Film::Film(size_t width, size_t height, size_t samplesPerPixel) : width{ width }, height{ height }, samplesPerPixel{samplesPerPixel}, bgrBuffer {nullptr}, accumulationBuffer {nullptr}
{
	CHECK(width > 0, "The buffer width should be > 1.");
	CHECK(height > 0, "The buffer height should be > 1.");
	Resize(width, height);
}

Film::~Film()
{
	// TODO : check if still used for display
	delete[] bgrBuffer;
	delete[] accumulationBuffer;
}

void Film::AddRenderedTile(const FilmTile& renderedTile)
{
	std::scoped_lock lock{ accumulationBufferMutex };
	CHECK(renderedTile.GetEndCoordinateX() <= GetWidth(), "The tile does not fit on the film.");
	CHECK(renderedTile.GetEndCoordinateY() <= GetHeight(), "The tile does not fit on the film.");

	for (size_t x = renderedTile.GetStartCoordinateX(); x < renderedTile.GetEndCoordinateX(); x++)
	{
		for (size_t y = renderedTile.GetStartCoordinateY(); y < renderedTile.GetEndCoordinateY(); y++)
		{
			accumulationBuffer[PixelCoordinatesToLinearIndex( x, y )] += renderedTile.SampleFilmCoordinates(x, y);
		}
	}
	// The lock is unlocked automatically
}

size_t Film::GetWidth() const
{
	return width;
}

size_t Film::GetHeight() const
{
	return height;
}

size_t Film::GetNumTilesX() const
{
	return static_cast<size_t>(std::ceil(GetWidth() / static_cast<double>(Film::TILE_SIZE)));
}

size_t Film::GetNumTilesY() const
{
	return static_cast<size_t>(std::ceil(GetHeight() / static_cast<double>(Film::TILE_SIZE)));
}

void Film::Resize(size_t newWidth, size_t newHeight)
{
	width = newWidth;
	height = newHeight;
	delete[] bgrBuffer;
	bgrBuffer = new uint32_t[width * height];
	std::fill_n(bgrBuffer, width * height, DEFAULT_BUFFER_BGR_COLOR);
	delete[] accumulationBuffer;
	accumulationBuffer = new Vector3<Real>[width * height];
	std::fill_n(accumulationBuffer, width * height, DEFAULT_BUFFER_CLEAR_COLOR);
}

Real Film::GetAspectRatio() const
{
	return static_cast<Real>(width) / static_cast<Real>(height);
}

size_t Film::GetSamplesPerPixel() const
{
	return samplesPerPixel;
}

std::pair<size_t, size_t> Film::NormalizedCoordinatesToPixel(Vector2<Real> normalizedCoordinates) const
{
	// TODO : implement
	return { 0, 0 };
}

constexpr uint32_t Film::RGBToBGR(Vector3<Real> rgb)
{
	return RGB(rgb.GetZ(), rgb.GetY(), rgb.GetX());
}


void Film::Resolve()
{
	std::scoped_lock lock{ accumulationBufferMutex };
	for (size_t x = 0; x < width; x++)
	{
		for (size_t y = 0; y < height; y++)
		{
			// The bitmap coordinate system have the origin in the top left corner, x axis pointing towards the right and y axis downwards, for the film coordinates, the origin is at the bottom left
			size_t linear_index_reversed = PixelCoordinatesToLinearIndex( x, (height - 1) - y );
			size_t linear_index = PixelCoordinatesToLinearIndex( x, y );
			accumulationBuffer[linear_index_reversed] /= static_cast<Real>(samplesPerPixel);
			// TODO : apply gamma correction
			Vector3<Real> resolved_color = accumulationBuffer[linear_index_reversed];
			bgrBuffer[linear_index] = RGBToBGR(resolved_color);
		}
	}
	// Clear buffer for next frame
	// TODO : manual clearing
	// std::fill_n(accumulationBuffer, width * height, DEFAULT_BUFFER_CLEAR_COLOR);

	// The lock is unlocked automatically
}

void Film::Clear()
{
	std::fill_n(accumulationBuffer, width * height, DEFAULT_BUFFER_CLEAR_COLOR);
	std::fill_n(bgrBuffer, width * height, DEFAULT_BUFFER_BGR_COLOR);
}

Bounds2<size_t> Film::GetBounds() const
{
	return Bounds2<size_t> {Vector2<size_t>{0}, Vector2<size_t>{GetWidth(), GetHeight()}};
}

uint32_t* Film::GetBgrBuffer() const
{
	return bgrBuffer;
}

size_t Film::PixelCoordinatesToLinearIndex(size_t x, size_t y) const
{
	return x + y * width;
}
