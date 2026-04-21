#!/usr/bin/env python3
import os
import sys
import json


def patch_one_variable(hsm, cfg_path, members):
    """
    hsm: bytearray
    cfg_path: out/XXX.bin
    members: json list for this variable
    """
    with open(cfg_path, "rb") as f:
        cfg = f.read()

    struct_size = sum(m["size"] for m in members)
    # If the size of the cfg.bin file
    # exceeds the data size specified in the HSM symbol table,
    # an error will occur and the program will exit.
    if len(cfg) > struct_size:
        raise RuntimeError(
            f"[FATAL] {os.path.basename(cfg_path)} size={len(cfg)} "
            f"> struct_size={struct_size}"
        )

    cfg_off = 0

    for m in members:
        name = m["name"]
        addr = m["addr"]
        size = m["size"]
        is_ptr = m.get("is_pointer", False)

        # When the data size in the HSM symbol table
        # exceeds the size of cfg.bin,
        # only the size of cfg.bin will be written.
        if len(cfg) < (cfg_off + size):
            print(
                f"[WARN] {os.path.basename(cfg_path)}"
                f"size={len(cfg)} < struct_size={struct_size},"
                f"{os.path.basename(cfg_path)} has been written"
            )
            break

        if is_ptr:
            print(f"    [SKIP] {name} (pointer)")
            cfg_off += size  # Pointer members are skipped during patch
            continue

        data = cfg[cfg_off: cfg_off + size]
        if len(data) != size:
            raise RuntimeError(
                f"{cfg_path}: insufficient data for {name}"
            )

        if addr + size > len(hsm):
            raise RuntimeError(
                f"HSM overflow at {name} "
                f"(0x{addr:x} + {size})"
            )

        print(
            f"    [PATCH] {name:40s} "
            f"hsm[0x{addr:08x}:0x{addr+size:08x}]"
        )

        hsm[addr: addr + size] = data
        cfg_off += size


def main():
    if len(sys.argv) != 5:
        print(
            "Usage:\n"
            "  python hsm_patcher.py "
            "hsm.bin hsm_variables.json out/ hsm_patched.bin"
        )
        sys.exit(1)

    hsm_bin = sys.argv[1]
    json_path = sys.argv[2]
    out_dir = sys.argv[3]
    out_bin = sys.argv[4]

    with open(hsm_bin, "rb") as f:
        hsm = bytearray(f.read())

    with open(json_path, "r") as f:
        mapping = json.load(f)

    print("[*] Start patching from out/ directory")

    for fname in sorted(os.listdir(out_dir)):
        if not fname.endswith(".bin"):
            continue

        var_name = os.path.splitext(fname)[0]
        cfg_path = os.path.join(out_dir, fname)

        if var_name not in mapping:
            print(f"[!] {var_name} not in JSON, skipped")
            continue

        print(f"[+] Patching variable: {var_name}")
        patch_one_variable(hsm, cfg_path, mapping[var_name])

    with open(out_bin, "wb") as f:
        f.write(hsm)

    print(f"[+] Patched HSM written to {out_bin}")


if __name__ == "__main__":
    main()
