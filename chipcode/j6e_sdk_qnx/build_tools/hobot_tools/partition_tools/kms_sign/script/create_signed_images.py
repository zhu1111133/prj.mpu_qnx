#!/usr/bin/env python3

import argparse
import subprocess
import os
import json
from pathlib import Path
import shutil
import sys
import re

current_script_dir = Path(__file__).resolve().parent
image_configs = os.path.join(current_script_dir, "../configs/image_configs.json")
env_pattern = re.compile(r'\$\{(\w+)\}')

## SBL_SIGN_LIST
## RAW_IMG DEPLOY_SIGNED_IMG LOAD_ADDRESS
## ROLLBACK_VERSION SIGN_TYPE SPL_AV_VER HBIMG_VER IMG_MAGIC IMG_PACKAGES_SIGNED_IMG

## UBOOT_SIGN_LIST
# ## PARTITION_NAME IMAGE_NAME IMAGE_SIZE ALGORITHM VBMETA_IMAGE

def resolve_env_vars(obj):
    if isinstance(obj, dict):
        return {k: resolve_env_vars(v) for k, v in obj.items()}
    elif isinstance(obj, list):
        return [resolve_env_vars(item) for item in obj]
    elif isinstance(obj, str):
        return env_pattern.sub(lambda m: os.getenv(m.group(1), m.group(0)), obj)
    else:
        return obj

def parse_args():
    parser = argparse.ArgumentParser(description="Generate Acore KMS Signed Images")
    parser.add_argument("--deploy_path", required=True, help="Deploy Path")
    parser.add_argument("--image_path", required=True, help="Product Image Path")
    parser.add_argument(
        "--pincode", nargs="?", default="xxxxxx", help="SmartCard Pincode"
    )
    parser.add_argument(
        "--oem", nargs="?", default="jetour", required=True, help="OEM Name"
    )
    parser.add_argument(
        "--kms_sign", nargs="?", default="n", required=True, help="Kms Sign"
    )
    parser.add_argument("--image_name", required=True, help="Image Name")
    return parser.parse_args()


def run_script(script_args):
    result = subprocess.run(script_args, capture_output=True, text=True)
    if result.returncode == 0:
        # print("Output:\n", result.stdout)
        pass
    else:
        print("Error:\n", result.stderr)
    return result.returncode


def sign_spl_sub_images(args, configs):
    sign_script = os.path.join(current_script_dir, "mk_hb_img_bosch_adapted.py")
    key_id = configs[args.oem]["key_id"]
    img_cfg = configs[args.oem][args.image_name]
    if img_cfg is not None:
        if img_cfg[7] == "ACFG":
            sign_cmd = img_cfg[:-4]
            bl31_img = os.path.join(args.image_path, img_cfg[-4])
            optee_img = os.path.join(args.image_path, img_cfg[-3])
            uboot_img = os.path.join(args.image_path, img_cfg[-2])
        else:
            sign_cmd = img_cfg[:-1]
        input_img = os.path.join(args.deploy_path, img_cfg[0])
        tmp_img = os.path.join(args.deploy_path, img_cfg[1])
        output_img = os.path.join(args.image_path, img_cfg[-1])
        sign_cmd[0] = input_img
        sign_cmd[1] = tmp_img
        sign_cmd = ["python3", sign_script] + sign_cmd + [args.pincode] + [key_id]
        if img_cfg[7] == "ACFG":
            sign_cmd = sign_cmd + [bl31_img] + [optee_img] + [uboot_img]

        print(sign_cmd)
        # sign image:
        if run_script(sign_cmd) == 0:
            print("Successfully sign image:", img_cfg[7])
        else:
            print("Failed to sign image:", img_cfg[7])
            return -1
        # copy images back:
        shutil.copy(tmp_img, output_img)
        return 0
    else:
        print("image:", args.image_name, "not in config file!")
        return -1


def sign_uboot_sub_images(args, configs):
    sign_script = os.path.join(current_script_dir, "avbtool.py")
    key_id = configs[args.oem]["key_id"]
    img_cfg = configs[args.oem][args.image_name]
    if img_cfg is not None:
        # Re-generate vbmeta blob of boot image
        # sign image:
        input_img = os.path.join(args.image_path, img_cfg[1])
        vbmeta_img = os.path.join(args.image_path, img_cfg[4])
        pub_key = os.path.join(current_script_dir, img_cfg[5])
        sign_cmd = (
            ["python3", sign_script, "add_hash_footer"]
            + ["--partition_name", img_cfg[0]]
            + ["--partition_size", img_cfg[2]]
            + ["--image", input_img]
            + ["--key", pub_key]
            + ["--algorithm", img_cfg[3]]
            + ["--kernel_cmdline", "bootverify"]
            + ["--pincode", args.pincode]
            + ["--key_id", key_id]
        )
        if run_script(sign_cmd) == 0:
            print("Successfully sign image:", img_cfg[0])
        else:
            print("Failed to sign image:", img_cfg[0])
            return -1

        # Re-generate vbmeta blob of boot image
        regenerate_cmd = (
            ["python3", sign_script, "make_vbmeta_image"]
            + ["--output", vbmeta_img]
            + ["--key", pub_key]
            + ["--algorithm", img_cfg[3]]
            + ["--include_descriptors_from_image", input_img]
            + ["--pincode", args.pincode]
            + ["--key_id", key_id]
        )
        if run_script(regenerate_cmd) == 0:
            print("Successfully re-generate image:", img_cfg[4])
        else:
            print("Failed to re-generate image:", img_cfg[4])
            return -1
        return 0
    else:
        print("image:", args.image_name, "not in config file!")
        return -1


if __name__ == "__main__":
    args = parse_args()

    # print("All arguments:", vars(args))
    if args.kms_sign == "n" or args.pincode == "xxxxxx":
        print("KMS_SIGN is Disable, Do Nothing")
        sys.exit(0)

    with open(image_configs, "r") as config_file:
        raw_configs = json.load(config_file)

    configs = resolve_env_vars(raw_configs)

    if args.oem not in configs:
        print("OEM ID are not supported for KMS!")
        sys.exit(0)

    sign_status = False
    if args.image_name == "vbmeta" or args.image_name == "vbmeta_r":
        for retry in range(1, 4):
            if sign_uboot_sub_images(args, configs) == 0:
                sign_status = True
                break
    else:
        for retry in range(1, 4):
            if sign_spl_sub_images(args, configs) == 0:
                sign_status = True
                break

    if sign_status:
        print("KMS sign succeeded")
    else:
        print("KMS sign failed!")
        sys.exit(-1)
