import matplotlib.pyplot as plt
import colormath
from colormath.color_conversions import convert_color
from colormath.color_objects import SpectralColor, XYZColor, sRGBColor
from colour import sd_blackbody, SpectralShape, RGB_to_XYZ, CCS_ILLUMINANTS, XYZ_to_sd, sd_to_XYZ, MSDS_CMFS, \
    SDS_ILLUMINANTS
from colour.models import RGB_COLOURSPACE_CIE_RGB

CPP_PRINTED_SPECTRUM = """Spectrum(Illuminant, 60 value(s), {0.00467765,0.00715056,0.0136731,0.0339286,0.0736542,0.168938,0.358388,0.516574,0.752499,0.820163,0.804955,0.660631,0.667105,0.514322,0.33709,0.189792,0.0816211,0.0366471,0.00897578,0.0197186,0.0684251,0.192817,0.364262,0.563608,0.783354,0.880275,1.24771,1.52179,1.79768,2.05828,2.25094,2.41783,2.49943,2.47322,2.05544,2.1359,1.82185,1.4696,1.14563,0.763899,0.639474,0.439692,0.288572,0.165449,0.126058,0.0786649,0.0470434,0.0289665,0.0163559,0.0120682,0.00743742,0.00456673,0.00250713,0.00178071,0.00106121,0.000645058,0.000397261,0.000220793,0.000161313,0.000136599,}"""

SPECTRA_PRINTED_PATHS = ["../out/build/x64-debug/spectra.txt"]
SPECTRA_BLACKBODY_PATHS = ["../out/build/x64-debug/spectra_blackbody.txt"]
SPECTRA_MATERIAL_PATHS = ["../out/build/x64-debug/spectra_materials.txt"]
SPECTRA_PRINTED_NAMES = ["X", "Y", "Z", "R", "G", "B", "Green Sphere", "Red Material Icosphere", "Blue Material Cube", "Default Material"]
SPECTRA_PRINTED_COLORS = ["red", "green", "blue", "red", "green", "blue", "green", "red", "blue", "gray"]
SPECTRA_PRINTED_LINESTYLE = ["solid", "solid", "solid", "dashed", "dashed", "dashed", "solid", "solid", "solid", "solid"]

MATERIAL_RGB = [(0, 0.8, 0.0131045), (0.8, 0, 0.00196966), (0, 0.0133478, 0.8), (1, 1, 1)]

if __name__ == "__main__":
    # values_start_index = CPP_PRINTED_SPECTRUM.index("{")
    # values_end_index = CPP_PRINTED_SPECTRUM.index("}")
    #
    # if values_start_index == -1 or values_end_index == -1:
    #     raise RuntimeError("Invalid C++ printed string representation of Spectrum")
    #
    # values_str = CPP_PRINTED_SPECTRUM[values_start_index + 1:values_end_index]
    i = 0

    for spectra_path in SPECTRA_PRINTED_PATHS:
        with open(spectra_path, "rt") as file:
            lines = file.readlines()
            for line in lines:
                values_list = line.split(",")

                values = []
                for value_str in values_list:
                    if not value_str:
                        continue
                    values.append(float(value_str))
                plt.plot(list(range(len(values))), values, label=f"{SPECTRA_PRINTED_NAMES[i]} matching function (resampled)", c=SPECTRA_PRINTED_COLORS[i], linestyle=SPECTRA_PRINTED_LINESTYLE[i])
                i += 1
        plt.title(f"Power")
        plt.xlabel("Wavelength")
        plt.ylabel("Chromatic response")
        plt.legend()
        plt.show()

    for spectra_path in SPECTRA_BLACKBODY_PATHS:
        with open(spectra_path, "rt") as file:
            lines = file.readlines()
            for j, line in enumerate(lines):
                values_comma_separated, vector_comma_separated = line.split("|")

                values_list = values_comma_separated.split(",")
                xyz_values = vector_comma_separated.split(",")
                x = float(xyz_values[0])
                y = float(xyz_values[1])
                z = float(xyz_values[2])

                xyz_sum = x + y + z
                x /= xyz_sum
                y /= xyz_sum
                z /= xyz_sum

                xyz = XYZColor(x, y, z)
                rgb = convert_color(xyz, sRGBColor)

                temp = 30000 * (j / 20) + 2000
                # The value is in nanometers, it must be converted back into meters
                blackbody = sd_blackbody(temperature=temp, shape=SpectralShape(380, 780, 21)) * 1e9

                print(f"Blackbody {j} : temp {temp}, XYZ = {vector_comma_separated}, sRGB = {rgb.clamped_rgb_r}, {rgb.clamped_rgb_g}, {rgb.clamped_rgb_b}")
                values = []
                for value_str in values_list:
                    if not value_str:
                        continue
                    values.append(float(value_str))
                plt.plot(list(range(len(values))), values, c=(rgb.clamped_rgb_r, rgb.clamped_rgb_g, rgb.clamped_rgb_b))
                plt.plot(list(range(len(values))), blackbody.values, c="black", linestyle="dashed")
                # i += 1
        plt.title(f"Blackbody emission")
        plt.xlabel("Wavelength")
        plt.ylabel("Chromatic response")
        plt.legend()
        plt.show()

    for spectra_path in SPECTRA_MATERIAL_PATHS:
        with open(spectra_path, "rt") as file:
            lines = file.readlines()
            for material_index, line in enumerate(lines):
                values_list = line.split(",")

                values = []
                for value_str in values_list:
                    if not value_str:
                        continue
                    values.append(float(value_str))
                xyz = RGB_to_XYZ(MATERIAL_RGB[material_index], illuminant_RGB=CCS_ILLUMINANTS['CIE 1931 2 Degree Standard Observer']['D65'], illuminant_XYZ=CCS_ILLUMINANTS['CIE 1931 2 Degree Standard Observer']['D65'], matrix_RGB_to_XYZ=RGB_COLOURSPACE_CIE_RGB.matrix_RGB_to_XYZ)
                plt.plot(list(range(len(values))), values,
                         label=f"{SPECTRA_PRINTED_NAMES[i]} {xyz}", c=SPECTRA_PRINTED_COLORS[i],
                         linestyle=SPECTRA_PRINTED_LINESTYLE[i])
                sd = XYZ_to_sd(XYZ=xyz, method="Smits 1999").align(SpectralShape(380, 780, 20))
                xyz_reconstructed = sd_to_XYZ(sd, MSDS_CMFS["CIE 1931 2 Degree Standard Observer"], SDS_ILLUMINANTS["D65"])
                # sd = sd.trim(SpectralShape(380, 780, 20))
                print(f"Material {material_index} : \n\tRGB color = {MATERIAL_RGB[material_index]}\n\tXYZ color = {xyz}\n\tXYZ color = {xyz_reconstructed}")
                plt.plot(list(range(len(sd.values))), sd.values, c=SPECTRA_PRINTED_COLORS[i], linestyle="dashed")
                i += 1
        plt.title(f"Materials")
        plt.xlabel("Wavelength")
        plt.ylabel("Chromatic response")
        plt.legend(bbox_to_anchor=(1, 1.5))
        plt.show()

    # Try using : https://colour.readthedocs.io/en/v0.3.7/colour.colorimetry.blackbody.html

