import os

IMAGE_SIZE = 33554432 #32MB
OUT = os.path.join(os.path.dirname(__file__), "build", "plant_mode_entry.img")

os.makedirs(os.path.dirname(OUT), exist_ok=True)

with open(OUT, "wb") as f:
    # Write header bytes: CD BC 09 57
    f.write(bytes([0xCD, 0xBC, 0x09, 0x57]))
    # Fill rest with zeros
    f.seek(IMAGE_SIZE - 1)
    f.write(b'\x00')
