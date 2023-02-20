#include "film/Film.h"

using namespace PT;


Film::Film(size_t width, size_t height, AOV aov, size_t samplesPerPixel, FilmOutput output) : width{ width }, height{ height }, aov{ aov }, samplesPerPixel{ samplesPerPixel }, output{ output }, bgrBuffer{ nullptr }, imageBuffer{}, accumulationBuffer{ nullptr }
{
	CHECK(width > 0, "The buffer width should be > 1.");
	CHECK(height > 0, "The buffer height should be > 1.");
	CHECK(aov < AOV::AOV_NUM, "Invalid AOV value.");

	if (OutputsTo(FilmOutput::FILE))
	{
		AOVTypeDesc aov_type = GetAOVType(aov);
		CHECK(aov_type != AOVTypeDesc::INVALID, "Invalid type description for AOV.");
		if (aov_type == AOVTypeDesc::RGB255)
		{
			imageBuffer = static_cast<uint8_t*>(nullptr);
		}
		else
		{
			imageBuffer = static_cast<float*>(nullptr);
		}
	}

	Resize(width, height);

}

Film::~Film()
{
	if (OutputsTo(FilmOutput::WINDOW))
	{
		// TODO : check if still used for display
		delete[] bgrBuffer;
	}

	if (OutputsTo(FilmOutput::FILE))
	{
		AOVTypeDesc aov_type = GetAOVType(aov);
		CHECK(aov_type != AOVTypeDesc::INVALID, "Invalid type description for AOV.");
		if (aov_type == AOVTypeDesc::RGB255)
		{
			delete[] std::get<uint8_t*>(imageBuffer);
		}
		else
		{
			delete[] std::get<float*>(imageBuffer);
		}
	}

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
	// TODO : maybe add a lock
	width = newWidth;
	height = newHeight;

	if (OutputsTo(FilmOutput::WINDOW))
	{
		delete[] bgrBuffer;
		bgrBuffer = new uint32_t[width * height];
	}

	if (OutputsTo(FilmOutput::FILE))
	{
		AOVTypeDesc aov_type = GetAOVType(aov);
		CHECK(aov_type != AOVTypeDesc::INVALID, "Invalid type description for AOV.");
		if (aov_type == AOVTypeDesc::RGB255)
		{
			delete[] std::get<uint8_t*>(imageBuffer);
			imageBuffer = new uint8_t[width * height * 3];
		}
		else
		{
			delete[] std::get<float*>(imageBuffer);
			imageBuffer = new float[width * height * 3];
		}
	}

	delete[] accumulationBuffer;
	accumulationBuffer = new Vector3<Real>[width * height];

	Clear();
}

void Film::SetAOV(AOV newAOV)
{
	if (newAOV != aov)
	{
		if (OutputsTo(FilmOutput::WINDOW))
		{
			delete[] bgrBuffer;
			bgrBuffer = nullptr;
		}

		if (OutputsTo(FilmOutput::FILE))
		{
			AOVTypeDesc aov_type = GetAOVType(aov);
			CHECK(aov_type != AOVTypeDesc::INVALID, "Invalid type description for AOV.");
			if (aov_type == AOVTypeDesc::RGB255)
			{
				delete[] std::get<uint8_t*>(imageBuffer);
				imageBuffer = static_cast<uint8_t*>(nullptr);
			}
			else
			{
				delete[] std::get<float*>(imageBuffer);
				imageBuffer = static_cast<float*>(nullptr);
			}
		}

		aov = newAOV;

		Resize(width, height);
	}
}

AOV Film::GetAOV() const
{
	return aov;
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
	return { static_cast<size_t>(std::floor(normalizedCoordinates.GetX() * (width - 1))), static_cast<size_t>(std::floor(normalizedCoordinates.GetY() * (height - 1)))};
}

constexpr bool Film::OutputsTo(FilmOutput out) const
{
	CHECK(out != FilmOutput::BOTH, "OutputsTo should be called on single flags like FilmOutput::WINDOW or FilmOutput::FILE.");
	return (static_cast<uint32_t>(output) & static_cast<uint32_t>(out)) != 0;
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
			// This is the [0 ; 1] gamma-corrected (if needed), tonemapped (if needed) color
			Vector3<Real> resolved_color = accumulationBuffer[linear_index_reversed];

			if (OutputsTo(FilmOutput::WINDOW))
			{
				bgrBuffer[linear_index] = RGBToBGR((resolved_color * 255).Clamp(0, 255));
			}

			if (OutputsTo(FilmOutput::FILE))
			{
				AOVTypeDesc aov_type = GetAOVType(aov);
				CHECK(aov_type != AOVTypeDesc::INVALID, "Invalid type description for AOV.");
				if (aov_type == AOVTypeDesc::RGB255)
				{
					uint8_t* buffer = std::get<uint8_t*>(imageBuffer);
					// Gamma correction has already been performed, if needed
					SRGB255Color color{ SRGB255Color::From01(resolved_color) };
					buffer[linear_index * 3 + 0] = color.r;
					buffer[linear_index * 3 + 1] = color.g;
					buffer[linear_index * 3 + 2] = color.b;
				}
				else
				{
					float* buffer = std::get<float*>(imageBuffer);
					buffer[linear_index * 3 + 0] = static_cast<float>(resolved_color.GetX());
					buffer[linear_index * 3 + 1] = static_cast<float>(resolved_color.GetY());
					buffer[linear_index * 3 + 2] = static_cast<float>(resolved_color.GetZ());
				}
			}
		}
	}

	// The lock is unlocked automatically
}

void Film::Clear()
{
	std::fill_n(accumulationBuffer, width * height, DEFAULT_BUFFER_CLEAR_COLOR);

	if (OutputsTo(FilmOutput::WINDOW))
	{
		std::fill_n(bgrBuffer, width * height, DEFAULT_BUFFER_BGR_COLOR);
	}

	if (OutputsTo(FilmOutput::FILE))
	{
		AOVTypeDesc aov_type = GetAOVType(aov);
		CHECK(aov_type != AOVTypeDesc::INVALID, "Invalid type description for AOV.");
		if (aov_type == AOVTypeDesc::RGB255)
		{
			uint8_t* buffer = std::get<uint8_t*>(imageBuffer);
			std::fill_n(buffer, width * height * 3, static_cast<uint8_t>(0));
		}
		else
		{
			float* buffer = std::get<float*>(imageBuffer);
			std::fill_n(buffer, width * height * 3, static_cast<float>(0));
		}
	}
}

Bounds2<size_t> Film::GetBounds() const
{
	return Bounds2<size_t> {Vector2<size_t>{0}, Vector2<size_t>{GetWidth(), GetHeight()}};
}

uint32_t* Film::GetBgrBuffer() const
{
	return bgrBuffer;
}

std::variant<uint8_t*, float*> Film::GetImageBuffer() const
{
	return imageBuffer;
}

size_t Film::PixelCoordinatesToLinearIndex(size_t x, size_t y) const
{
	return x + y * width;
}
