import matplotlib.pyplot as plt

CPP_PRINTED_SPECTRUM = """Spectrum(Illuminant, 60 value(s), {0.00467765,0.00715056,0.0136731,0.0339286,0.0736542,0.168938,0.358388,0.516574,0.752499,0.820163,0.804955,0.660631,0.667105,0.514322,0.33709,0.189792,0.0816211,0.0366471,0.00897578,0.0197186,0.0684251,0.192817,0.364262,0.563608,0.783354,0.880275,1.24771,1.52179,1.79768,2.05828,2.25094,2.41783,2.49943,2.47322,2.05544,2.1359,1.82185,1.4696,1.14563,0.763899,0.639474,0.439692,0.288572,0.165449,0.126058,0.0786649,0.0470434,0.0289665,0.0163559,0.0120682,0.00743742,0.00456673,0.00250713,0.00178071,0.00106121,0.000645058,0.000397261,0.000220793,0.000161313,0.000136599,}"""

SPECTRA_PRINTED_PATH = "../out/build/x64-debug/spectra.txt"
SPECTRA_PRINTED_NAMES = ["X", "Y", "Z"]
SPECTRA_PRINTED_COLORS = ["red", "green", "blue"]

if __name__ == "__main__":
    # values_start_index = CPP_PRINTED_SPECTRUM.index("{")
    # values_end_index = CPP_PRINTED_SPECTRUM.index("}")
    #
    # if values_start_index == -1 or values_end_index == -1:
    #     raise RuntimeError("Invalid C++ printed string representation of Spectrum")
    #
    # values_str = CPP_PRINTED_SPECTRUM[values_start_index + 1:values_end_index]
    with open(SPECTRA_PRINTED_PATH, "rt") as file:
        lines = file.readlines()
        for i, line in enumerate(lines):
            values_list = line.split(",")

            values = []
            for value_str in values_list:
                if not value_str:
                    continue
                values.append(float(value_str))
            plt.plot(list(range(len(values))), values, label=f"{SPECTRA_PRINTED_NAMES[i]} matching function", c=SPECTRA_PRINTED_COLORS[i])
    plt.title(f"Power")
    plt.xlabel("Wavelength")
    plt.ylabel("Chromatic response")
    plt.legend()
    plt.show()
