import argparse
import os

IMAGE_SIZE = 33554432  # 32MB

parser = argparse.ArgumentParser()
parser.add_argument("--output", required=True, help="Output image path")
args = parser.parse_args()

out_path = os.path.abspath(args.output)

os.makedirs(os.path.dirname(out_path), exist_ok=True)

with open(out_path, "wb") as f:
    # Write header bytes: CD BC 09 57
    f.write(bytes([0xCD, 0xBC, 0x09, 0x57]))
    # Fill rest with zeros
    f.seek(IMAGE_SIZE - 1)
    f.write(b'\x00')

print(f"Image generated at {out_path}")

