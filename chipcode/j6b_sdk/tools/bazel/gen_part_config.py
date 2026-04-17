#!/usr/bin/env python3
"""Generate per-variant partition config JSONs for Bazel image packaging.

This replaces the runtime generation normally done by the legacy partition
tooling (GPTParse.py / partitions.py) with a standalone script that can run
as a Bazel genrule.

Usage:
    gen_part_config.py <partition_type> <variant_suffix> <bin_size> <output_json>

    partition_type : "static_config" or "MCU"
    variant_suffix : e.g. "J6B_MPC4_2BB_B2_V1.0"
    bin_size       : raw binary size string, e.g. "32k" or "5632k"
    output_json    : path to write the generated JSON config
"""

import json
import os
import re
import sys


def _parse_size(size_str):
    """Convert a human-readable size string (e.g. '32k', '5632k') to bytes."""
    m = re.match(r"^(\d+)\s*([kKmMgG]?)$", size_str)
    if not m:
        raise ValueError(f"Cannot parse size: {size_str}")
    value = int(m.group(1))
    unit = m.group(2).lower()
    multipliers = {"": 1, "k": 1024, "m": 1024 * 1024, "g": 1024 * 1024 * 1024}
    return value * multipliers[unit]


# Partition-type specific defaults.
_PARTITION_DEFAULTS = {
    "static_config": {
        "medium": "nor",
        "size_str": "32k",
        "base_name": "static_config",
        "keys": ["fips", "ohp"],
        "load_addr": None,
        "entry_addr": None,
        "magic": None,
        "part_type": "PERMANENT",
        "nose_support": True,
        "multi_img": True,
        "ota_is_update": None,
        "secure": True,
    },
    "MCU": {
        "medium": "nor",
        "size_str": "5632k",
        "base_name": "MCU",
        "keys": ["fips", "ohp"],
        "load_addr": "0x40000000",
        "entry_addr": "0x40000000",
        "magic": "MSOS",
        "part_type": "AB",
        "nose_support": True,
        "multi_img": True,
        "ota_is_update": True,
        "secure": True,
    },
}


def generate_config(partition_type, variant_suffix, bin_size_str, output_path):
    if partition_type not in _PARTITION_DEFAULTS:
        print(
            f"ERROR: Unknown partition type '{partition_type}'. "
            f"Supported: {list(_PARTITION_DEFAULTS.keys())}",
            file=sys.stderr,
        )
        sys.exit(1)

    defaults = _PARTITION_DEFAULTS[partition_type]
    size_bytes = _parse_size(defaults["size_str"])

    # Build the config dict matching what partitions.py::dump_config_file()
    # would produce (used by pack_flash_img.py).
    config = {
        "depends": [],
        "components": [],
        "components_nose": [],
        "raw_img_list": [],
        "make_by_other": None,
        "keys": defaults["keys"],
        "base_name": defaults["base_name"],
        "part_num": 1,
        "start": 0,
        "end": size_bytes - 1,
        "size": size_bytes,
        "medium": defaults["medium"],
        "fs_type": None,
        "nose_support": defaults["nose_support"],
        "part_type": defaults["part_type"],
        "is_rootfs": False,
        "is_hashtree_verity": False,
        "hashtree_data_size": None,
        "part_type_guid": None,
        "pre_cmd": None,
        "post_cmd": ["pack_flash_img.sh add_header_sign {part_conf} {out_img} ota_signed_img"],
        "ota_update_mode": "image",
        "ota_is_update": defaults["ota_is_update"],
        "magic": defaults["magic"],
        "have_anti_ver": None,
        "load_addr": defaults["load_addr"],
        "entry_addr": defaults["entry_addr"],
        "life_img": False,
        "multi_img": defaults["multi_img"],
        "multi_key": False,
        "no_img": False,
        "bak_diff": False,
        "secure": defaults["secure"],
    }

    os.makedirs(os.path.dirname(output_path) or ".", exist_ok=True)
    with open(output_path, "w") as f:
        json.dump(config, f, indent=4)


if __name__ == "__main__":
    if len(sys.argv) != 5:
        print(__doc__, file=sys.stderr)
        sys.exit(1)
    generate_config(sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4])
