#include "color/Spectrum.h"

#include "generated/CIEMatchingFunctions.h"
#include "generated/ScottBurnsRGBMatchingFunctions.h"
#include "color/Smits1999.h"

using namespace PT;

const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::XYZ_X_MATCHING_FUNCTION{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ CIE_XYZ_WAVELENGTH }, std::span{ CIE_XYZ_X }, SpectrumUsage::ILLUMINANT) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::XYZ_Y_MATCHING_FUNCTION{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ CIE_XYZ_WAVELENGTH }, std::span{ CIE_XYZ_Y }, SpectrumUsage::ILLUMINANT) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::XYZ_Z_MATCHING_FUNCTION{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ CIE_XYZ_WAVELENGTH }, std::span{ CIE_XYZ_Z }, SpectrumUsage::ILLUMINANT) };
const Real PT::XYZ_Y_INTEGRAL{ PT::XYZ_Y_MATCHING_FUNCTION.Integral() };

const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SCOTT_BURNS_R_MATCHING_FUNCTION{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ SCOTT_BURNS_RGB_WAVELENGTH }, std::span{ SCOTT_BURNS_RGB_R }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SCOTT_BURNS_G_MATCHING_FUNCTION{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ SCOTT_BURNS_RGB_WAVELENGTH }, std::span{ SCOTT_BURNS_RGB_G }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SCOTT_BURNS_B_MATCHING_FUNCTION{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ SCOTT_BURNS_RGB_WAVELENGTH }, std::span{ SCOTT_BURNS_RGB_B }, SpectrumUsage::REFLECTANCE) };


const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_REFL_WHITE{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_REFL_WHITE }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_REFL_CYAN{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_REFL_CYAN }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_REFL_MAGENTA{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_REFL_MAGENTA }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_REFL_YELLOW{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_REFL_YELLOW }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_REFL_RED{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_REFL_RED }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_REFL_GREEN{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_REFL_GREEN }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_REFL_BLUE{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_REFL_BLUE }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_ILLU_WHITE{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_ILLU_WHITE }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_ILLU_CYAN{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_ILLU_CYAN }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_ILLU_MAGENTA{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_ILLU_MAGENTA }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_ILLU_YELLOW{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_ILLU_YELLOW }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_ILLU_RED{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_ILLU_RED }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_ILLU_GREEN{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_ILLU_GREEN }, SpectrumUsage::REFLECTANCE) };
const Spectrum<Real, NUM_SPECTRAL_SAMPLES> PT::SMITS_ILLU_BLUE{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::CreateSpectrum(std::span{ RGB_TO_S_WAVELENGTHS }, std::span{ RGB_TO_S_ILLU_BLUE }, SpectrumUsage::REFLECTANCE) };
