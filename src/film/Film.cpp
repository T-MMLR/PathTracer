#include "film/Film.h"

using namespace PT;


Film::Film(size_t width, size_t height, size_t samplesPerPixel) : width{ width }, height{ height }, samplesPerPixel{samplesPerPixel}, bgrBuffer {nullptr}, accumulationBuffer {nullptr}
{
	CHECK(width > 0, "The buffer width should be > 1.");
	CHECK(height > 0, "The buffer height should be > 1.");
	Resize(width, height);
}

void Film::AddSample(std::pair<size_t, size_t> pixelCoordinates, Vector3<Real> rgbColor) const
{
	accumulationBuffer[PixelCoordinatesToLinearIndex(pixelCoordinates)] += rgbColor;
}

size_t Film::GetWidth() const
{
	return width;
}

size_t Film::GetHeight() const
{
	return height;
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
	std::fill_n(accumulationBuffer, width * height, Vector3<Real>{0, 0, 0});
}

Real Film::GetAspectRatio() const
{
	return static_cast<Real>(width) / static_cast<Real>(height);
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
	for (size_t x = 0; x < width; x++)
	{
		for (size_t y = 0; y < height; y++)
		{
			// The bitmap coordinate system have the origin in the top left corner, x axis pointing towards the right and y axis downwards, for the film coordinates, the origin is at the bottom left
			size_t linear_index_reversed = PixelCoordinatesToLinearIndex({ x, (height - 1) - y });
			size_t linear_index = PixelCoordinatesToLinearIndex({ x, y });
			accumulationBuffer[linear_index_reversed] /= static_cast<Real>(samplesPerPixel);
			// TODO : apply gamma correction
			Vector3<Real> resolved_color = accumulationBuffer[linear_index_reversed];
			bgrBuffer[linear_index] = RGBToBGR(resolved_color);
		}
	}
	// Clear buffer for next frame
	std::fill_n(accumulationBuffer, width * height, Vector3<Real>{0});
}

uint32_t* Film::GetBgrBuffer() const
{
	return bgrBuffer;
}

size_t Film::PixelCoordinatesToLinearIndex(std::pair<size_t, size_t> pixelCoordinates) const
{
	return pixelCoordinates.first + pixelCoordinates.second * width;
}
