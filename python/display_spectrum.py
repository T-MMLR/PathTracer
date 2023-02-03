import matplotlib.pyplot as plt
import colormath
from colormath.color_conversions import convert_color
from colormath.color_objects import SpectralColor, XYZColor, sRGBColor

CPP_PRINTED_SPECTRUM = """Spectrum(Illuminant, 60 value(s), {0.00467765,0.00715056,0.0136731,0.0339286,0.0736542,0.168938,0.358388,0.516574,0.752499,0.820163,0.804955,0.660631,0.667105,0.514322,0.33709,0.189792,0.0816211,0.0366471,0.00897578,0.0197186,0.0684251,0.192817,0.364262,0.563608,0.783354,0.880275,1.24771,1.52179,1.79768,2.05828,2.25094,2.41783,2.49943,2.47322,2.05544,2.1359,1.82185,1.4696,1.14563,0.763899,0.639474,0.439692,0.288572,0.165449,0.126058,0.0786649,0.0470434,0.0289665,0.0163559,0.0120682,0.00743742,0.00456673,0.00250713,0.00178071,0.00106121,0.000645058,0.000397261,0.000220793,0.000161313,0.000136599,}"""

SPECTRA_PRINTED_PATHS = ["../out/build/x64-debug/spectra.txt", "../out/build/x64-debug/spectra_blackbody.txt"]
SPECTRA_PRINTED_NAMES = ["X", "Y", "Z", "R", "G", "B", "Reflectance red", "dd", "blue"]
SPECTRA_PRINTED_COLORS = ["red", "green", "blue", "red", "green", "blue", "black", "yellow", "blue"]
SPECTRA_PRINTED_LINESTYLE = ["solid", "solid", "solid", "dashed", "dashed", "dashed", "solid", "solid", "solid"]

if __name__ == "__main__":
    # values_start_index = CPP_PRINTED_SPECTRUM.index("{")
    # values_end_index = CPP_PRINTED_SPECTRUM.index("}")
    #
    # if values_start_index == -1 or values_end_index == -1:
    #     raise RuntimeError("Invalid C++ printed string representation of Spectrum")
    #
    # values_str = CPP_PRINTED_SPECTRUM[values_start_index + 1:values_end_index]
    i = 0

    x = None
    y = None
    z = None
    blue = None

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
                if i == 0:
                    x = values
                if i == 1:
                    y = values
                if i == 2:
                    z = values
                if i == 8:
                    blue = values
                plt.plot(list(range(len(values))), values, label=f"{SPECTRA_PRINTED_NAMES[i]} matching function (resampled)", c=SPECTRA_PRINTED_COLORS[i], linestyle=SPECTRA_PRINTED_LINESTYLE[i])
                i += 1
        plt.title(f"Power")
        plt.xlabel("Wavelength")
        plt.ylabel("Chromatic response")
        plt.legend()
        plt.show()

    x_all = sum([x_val * blue_val for x_val, blue_val in zip(x, blue)])
    y_all = sum([y_val * blue_val for y_val, blue_val in zip(y, blue)])
    z_all = sum([z_val * blue_val for z_val, blue_val in zip(z, blue)])
    print(x_all, y_all, z_all)
    col = SpectralColor(spec_340nm=0.0, spec_350nm=0.0, spec_360nm=0.0, spec_370nm=0.0, spec_380nm=0.0, spec_390nm=0.0, spec_400nm=0.0, spec_410nm=0.0, spec_420nm=0.0, spec_430nm=0.0, spec_440nm=1.0, spec_450nm=0.0, spec_460nm=0.0, spec_470nm=0.0, spec_480nm=0.0, spec_490nm=0.0, spec_500nm=0.0, spec_510nm=0.0, spec_520nm=0.0, spec_530nm=0.0, spec_540nm=0.0, spec_550nm=0.0, spec_560nm=0.0, spec_570nm=0.0, spec_580nm=0.0, spec_590nm=0.0, spec_600nm=0.0, spec_610nm=0.0, spec_620nm=0.0, spec_630nm=0.0, spec_640nm=0.0, spec_650nm=0.0, spec_660nm=0.0, spec_670nm=0.0, spec_680nm=0.0, spec_690nm=0.0, spec_700nm=0.0, spec_710nm=0.0, spec_720nm=0.0, spec_730nm=0.0, spec_740nm=0.0, spec_750nm=0.0, spec_760nm=0.0, spec_770nm=0.0, spec_780nm=0.0, spec_790nm=0.0, spec_800nm=0.0, spec_810nm=0.0, spec_820nm=0.0, spec_830nm=0.0, observer='2', illuminant='d65')
    xyz = XYZColor(x_all, y_all, z_all)
    col_rgb = convert_color(col, sRGBColor, target_illuminant="d65")
    col_rgb_1 = convert_color(XYZColor(0.0345, 0.00228, 0.17327), sRGBColor, target_illuminant="d65")
    col_xyz = convert_color(col, XYZColor, target_illuminant="d65")
    xyz_rgb = convert_color(xyz, sRGBColor, target_illuminant="d65")
    col_xyz2 = col.get_illuminant_xyz(observer="2", illuminant="d65")
    print(col_rgb.get_upscaled_value_tuple(), col_rgb)
