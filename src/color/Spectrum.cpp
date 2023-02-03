#include "color/Spectrum.h"

#include "generated/CIEMatchingFunctions.h"
#include "generated/ScottBurnsRGBMatchingFunctions.h"

using namespace PT;

const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::XYZ_X_MATCHING_FUNCTION{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ CIE_XYZ_WAVELENGTH }, std::span{ CIE_XYZ_X }, SpectrumUsage::ILLUMINANT) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::XYZ_Y_MATCHING_FUNCTION{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ CIE_XYZ_WAVELENGTH }, std::span{ CIE_XYZ_Y }, SpectrumUsage::ILLUMINANT) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::XYZ_Z_MATCHING_FUNCTION{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ CIE_XYZ_WAVELENGTH }, std::span{ CIE_XYZ_Z }, SpectrumUsage::ILLUMINANT) };
const Real PT::XYZ_Y_INTEGRAL{ PT::XYZ_Y_MATCHING_FUNCTION.Integral() };

const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SCOTT_BURNS_R_MATCHING_FUNCTION{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ SCOTT_BURNS_RGB_WAVELENGTH }, std::span{ SCOTT_BURNS_RGB_R }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SCOTT_BURNS_G_MATCHING_FUNCTION{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ SCOTT_BURNS_RGB_WAVELENGTH }, std::span{ SCOTT_BURNS_RGB_G }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SCOTT_BURNS_B_MATCHING_FUNCTION{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ SCOTT_BURNS_RGB_WAVELENGTH }, std::span{ SCOTT_BURNS_RGB_B }, SpectrumUsage::REFLECTANCE) };