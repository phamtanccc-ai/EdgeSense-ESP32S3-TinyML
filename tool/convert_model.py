import os

input_file = "../models/edgesense_autoencoder.tflite"
output_file = "../firmware/src/model_data.h"

if not os.path.exists(input_file):
    print("Khong tim thay file:", input_file)
    exit(1)

with open(input_file, "rb") as f:
    data = f.read()

with open(output_file, "w") as f:
    f.write("#ifndef MODEL_DATA_H\n")
    f.write("#define MODEL_DATA_H\n\n")
    f.write("#include <cstdint>\n\n")
    f.write(f"const unsigned int g_model_len = {len(data)};\n")
    f.write("alignas(16) const unsigned char g_model[] = {\n")

    for i, byte in enumerate(data):
        if i % 12 == 0:
            f.write("  ")
        f.write(f"0x{byte:02x}")
        if i != len(data) - 1:
            f.write(", ")
        if i % 12 == 11:
            f.write("\n")

    f.write("\n};\n\n")
    f.write("#endif\n")

print("Da tao file:", output_file)
print("Model size:", len(data), "bytes")