import os
import sys


def convert_file_to_cpp_array(input_filename, output_filename, array_name):
    try:
        with open(input_filename, 'rb') as f_in:
            content = f_in.read()

        with open(output_filename, 'w') as f_out:
            f_out.write(f"// Generated from {os.path.basename(input_filename)}\n")
            f_out.write(f"unsigned char {array_name}[] = {{\n  ")

            for i, byte in enumerate(content):
                f_out.write(f"0x{byte:02x}, ")
                if (i + 1) % 12 == 0 and (i + 1) != len(content):
                    f_out.write("\n  ")

            f_out.write("\n};\n")
            f_out.write(f"unsigned int {array_name}_len = sizeof({array_name});\n")

        print(f"Successfully converted {input_filename} to {output_filename}")

    except Exception as e:
        print(f"Error: {e}")


if __name__ == "__main__":
    if len(sys.argv) != 4:
        print("Usage: python font_to_cpp_array.py <input_font.ttf> <output_header.hpp> <array_name>")
        print("Example: python font_to_cpp_array.py Tagesschrift.ttf src/Tagesschrift_font.hpp Tagesschrift_ttf")
        sys.exit(1)

    input_file = sys.argv[1]
    output_file = sys.argv[2]
    arr_name = sys.argv[3]

    convert_file_to_cpp_array(input_file, output_file, arr_name)
