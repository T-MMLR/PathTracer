#include "color/Color.h"

using namespace PT;

constexpr RGB255Color::RGB255Color(uint8_t r, uint8_t g, uint8_t b) : r{ r }, g{ g }, b{ b } {}

constexpr RGB255Color::RGB255Color(const SRGB255Color& sRgbColor) : r{0}, g{0}, b{0}
{
	RGB255Color rgb{ GammaCorrectedToLinear(sRgbColor.To01<Real>()) };
	this->r = rgb.r;
	this->g = rgb.g;
	this->b = rgb.b;
}

constexpr SRGB255Color::SRGB255Color(uint8_t r, uint8_t g, uint8_t b) : r{ r }, g{ g }, b{ b } {}

constexpr SRGB255Color::SRGB255Color(const RGB255Color& linearColor) : r{0}, g{0}, b{0}
{
	SRGB255Color srgb{ From01(LinearToGammaCorrected(linearColor.To01<Real>())) };
	this->r = srgb.r;
	this->g = srgb.g;
	this->b = srgb.b;
}
