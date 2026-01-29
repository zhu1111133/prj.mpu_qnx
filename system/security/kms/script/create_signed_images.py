#!/usr/bin/env python3

import argparse
import subprocess
import os
import json
from pathlib import Path
import shutil
import sys

# Import KMS exceptions for proper error handling
from kms_lib.kms.kms_exceptions import KmsError, KmsLoginError

current_script_dir = Path(__file__).resolve().parent
image_configs = os.path.join(current_script_dir, "kms_sign/configs/image_configs.json")

# Check if KMS signing is enabled via environment variable
KMS_ENABLED = os.getenv('PART_BUILD_WITH_KMS_KEYS', 'n') == 'y'


def print_info(message):
    print(f"[INFO] {message}")


def parse_args():
    parser = argparse.ArgumentParser(description="Generate Signed Bootloader Images with KMS Support")
    parser.add_argument("--deploy_path", required=True, help="Deploy Path (bootloader binaries)")
    parser.add_argument("--image_path", required=True, help="Product Image Path (final signed images)")
    parser.add_argument("--pincode", nargs="?", default="000000", help="SmartCard Pincode for KMS")
    parser.add_argument("--oem", required=True, help="OEM/Customer Name")
    parser.add_argument("--image_name", required=True, help="Image Name (bl31|optee|uboot|acfg|vbmeta)")
    return parser.parse_args()


def run_script(script_args):
    """Execute a subprocess command and return status"""
    # Set timeout: 60 seconds for KMS mode, 30 seconds for local mode
    # This prevents hanging indefinitely waiting for smartcard
    timeout_seconds = 60 if KMS_ENABLED else 30
    
    try:
        result = subprocess.run(script_args, capture_output=True, text=True, timeout=timeout_seconds)
        if result.returncode == 0:
            print_info(f"Command succeeded")
            if result.stdout:
                print(result.stdout)
        else:
            print(f"[ERROR] Command failed:")
            if result.stderr:
                print(f"STDERR:\n{result.stderr}")
            if result.stdout:
                print(f"STDOUT:\n{result.stdout}")
        return result.returncode
    except subprocess.TimeoutExpired:
        print(f"[ERROR] Command timed out after {timeout_seconds} seconds")
        print(f"This usually means:")
        if KMS_ENABLED:
            print(f"  - Smartcard is not inserted or not responding")
            print(f"  - Wrong PIN code provided")
            print(f"  - KMS/HSM service is not available")
        else:
            print(f"  - Signing tool is hanging or not responding")
        return -1


def run_signing_with_kms_error_handling(sign_cmd):
    """Execute signing command with KMS exception handling"""
    print_info(f"Executing: {' '.join(sign_cmd)}")
    
    try:
        # Try to run the signing command
        result = subprocess.run(sign_cmd, capture_output=True, text=True, timeout=60)
        
        # Check output for KMS error patterns in stderr/stdout
        output_combined = (result.stderr or '') + (result.stdout or '')
        
        if result.returncode != 0:
            # Check for specific KMS error patterns
            if 'KmsLoginError' in output_combined or 'setTokenPasswd' in output_combined:
                print("\n" + "="*70)
                print("ERROR: KMS AUTHENTICATION FAILED")
                print("="*70)
                print("Reason: Smartcard PIN authentication failed")
                print("")
                print("Possible causes:")
                print("  1. ❌ Smartcard is NOT inserted")
                print("  2. ❌ Wrong PIN code (check SMARTCARD_PINCODE)")
                print("  3. ❌ Smartcard is locked or damaged")
                print("")
                print("Action required:")
                print("  - Insert smartcard and try again")
                print("  - Verify PIN code is correct")
                print("="*70 + "\n")
                return -1
                
            elif 'KmsError' in output_combined or 'escrypt_ecupki_client' in output_combined:
                print("\n" + "="*70)
                print("ERROR: KMS SERVICE ERROR")
                print("="*70)
                print("Reason: KMS library or service initialization failed")
                print("")
                print("Possible causes:")
                print("  1. ❌ KMS client library not properly installed")
                print("  2. ❌ Smartcard reader not detected")
                print("  3. ❌ Service/daemon not running")
                print("")
                print("Action required:")
                print("  - Check KMS library installation")
                print("  - Verify smartcard reader is connected")
                print("  - Check system logs for details")
                print("="*70 + "\n")
                return -1
            else:
                # Generic signing error
                print(f"\n[ERROR] Signing command failed with exit code {result.returncode}")
                if result.stderr:
                    print(f"STDERR:\n{result.stderr}")
                if result.stdout:
                    print(f"STDOUT:\n{result.stdout}")
                return result.returncode
        
        # Success
        if result.stdout:
            print(result.stdout)
        return 0
        
    except subprocess.TimeoutExpired:
        print("\n" + "="*70)
        print("ERROR: SIGNING TIMEOUT")
        print("="*70)
        print("Reason: Signing process did not respond within 60 seconds")
        print("")
        print("This typically indicates:")
        print("  1. ⏳ Waiting for smartcard that is not inserted")
        print("  2. ⏳ Waiting for user interaction (PIN entry)")
        print("  3. ⏳ KMS service is unresponsive")
        print("")
        print("Action required:")
        print("  - Insert smartcard if KMS mode is enabled")
        print("  - Check if KMS service is running")
        print("="*70 + "\n")
        return -1
    except Exception as e:
        print(f"\n[ERROR] Unexpected error during signing: {e}")
        return -1


def sign_bootloader_image(args, configs):
    """Sign bootloader images (BL31, OP-TEE, U-Boot, ACORE_CFG) using mk_hb_img_bosch_adapted.py or SDK mk_hb_img.py"""
    
    if KMS_ENABLED:
        print_info(f"KMS Signing Mode: ENABLED")
        sign_script = os.path.join(current_script_dir, "mk_hb_img_bosch_adapted.py")
        if not os.path.exists(sign_script):
            print(f"[ERROR] KMS signing script not found: {sign_script}")
            return -1
    else:
        print_info(f"KMS Signing Mode: DISABLED (using local keys)")
        # Use SDK standard mk_hb_img.py with local keys
        sdk_secure_tools = os.path.join(current_script_dir, "../../../../chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools")
        sign_script = os.path.join(sdk_secure_tools, "mk_hb_img.py")
        if not os.path.exists(sign_script):
            print(f"[ERROR] Local signing script not found: {sign_script}")
            print(f"       Expected at: {os.path.abspath(sign_script)}")
            return -1
    
    key_id = configs[args.oem]["key_id"]
    img_cfg = configs[args.oem].get(args.image_name)
    
    if img_cfg is None:
        print(f"[ERROR] Image configuration not found for: {args.image_name}")
        return -1
    
    # Handle ACFG (has post-hash verification for BL31/OP-TEE/U-Boot)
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
    
    # Validate input image exists
    if not os.path.exists(input_img):
        print(f"[ERROR] Input image not found: {input_img}")
        return -1
    
    # Build signing command
    sign_cmd[0] = input_img
    sign_cmd[1] = tmp_img
    
    if KMS_ENABLED:
        # KMS signing with smartcard
        if args.pincode == "000000":
            print("[ERROR] KMS mode requires valid smartcard PIN (not default 000000)")
            return -1
        sign_cmd = ["python3", sign_script] + sign_cmd + [args.pincode, key_id]
    else:
        # Local signing with key file - use SDK mk_hb_img.py
        local_key_file = configs[args.oem].get("local_key_file")
        if not local_key_file:
            print(f"[ERROR] No local_key_file specified in config for OEM: {args.oem}")
            return -1
        
        # Resolve key file path relative to config directory
        config_dir = os.path.join(current_script_dir, "./kms_sign/configs")
        key_file_path = os.path.join(config_dir, local_key_file)
        key_file_path = os.path.abspath(key_file_path)
        
        if not os.path.exists(key_file_path):
            print(f"[ERROR] Local key file not found: {key_file_path}")
            return -1
        
        # SDK mk_hb_img.py command line: 
        # python3 mk_hb_img.py <in> <out> <key> <load_addr> <rb_ver> <pks> <sign_type> <spl_av> <hbimg_ver> <magic> [bl31] [optee] [uboot]
        # sign_cmd indices: [0]=in, [1]=out, [2]=load_addr, [3-6]=flags, [7]=type
        load_addr = sign_cmd[2]
        rollback_ver = sign_cmd[3]
        sign_type = sign_cmd[4]
        spl_av_ver = sign_cmd[5]
        hbimg_ver = sign_cmd[6]
        img_magic = sign_cmd[7]  # "BL31", "BL32", "BL33", "ACFG"
        
        # Determine HB Image version from image type
        if img_magic == "ACFG":
            hb_ver = "4"
        else:
            hb_ver = "3"
        
        # Build SDK mk_hb_img.py command
        sign_cmd = ["python3", sign_script, input_img, tmp_img, key_file_path, 
                    load_addr, rollback_ver, None, sign_type, spl_av_ver, hb_ver, img_magic]
        
        # Remove None for optional pks_filename
        sign_cmd = [str(x) if x is not None else "" for x in sign_cmd]
        # Filter out empty string for optional parameter
        sign_cmd = [x for x in sign_cmd if x != ""]
    
    # Add post-hash images for ACFG
    if img_cfg[7] == "ACFG":
        sign_cmd = sign_cmd + [bl31_img, optee_img, uboot_img]
    
    print_info(f"Signing {img_cfg[7]} image...")
    print(f"Command: {' '.join(sign_cmd)}")
    
    # Execute signing
    if run_script(sign_cmd) == 0:
        print_info(f"Successfully signed image: {img_cfg[7]}")
        # Copy signed image to final location
        os.makedirs(os.path.dirname(output_img), exist_ok=True)
        shutil.copy(tmp_img, output_img)
        print_info(f"Copied signed image to: {output_img}")
        return 0
    else:
        print(f"[ERROR] Failed to sign image: {img_cfg[7]}")
        return -1


def sign_vbmeta_image(args, configs):
    """Sign vbmeta images using avbtool.py"""
    
    sign_script = os.path.join(current_script_dir, "avbtool.py")
    if not os.path.exists(sign_script):
        print(f"[ERROR] AVB signing script not found: {sign_script}")
        return -1
    
    key_id = configs[args.oem]["key_id"]
    img_cfg = configs[args.oem].get(args.image_name)
    
    if img_cfg is None:
        print(f"[ERROR] Image configuration not found for: {args.image_name}")
        return -1
    
    # vbmeta configuration
    input_img = os.path.join(args.image_path, img_cfg[1])
    vbmeta_img = os.path.join(args.image_path, img_cfg[4])
    pub_key = os.path.join(current_script_dir, img_cfg[5])
    
    # Validate inputs
    if not os.path.exists(input_img):
        print(f"[ERROR] Boot image not found: {input_img}")
        return -1
    
    if KMS_ENABLED:
        print_info(f"KMS Signing Mode: ENABLED for vbmeta")
        if args.pincode == "000000":
            print("[ERROR] KMS mode requires valid smartcard PIN")
            return -1
        
        # Sign with KMS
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
    else:
        print_info(f"KMS Signing Mode: DISABLED for vbmeta (using local key)")
        if not os.path.exists(pub_key):
            print(f"[ERROR] Public key file not found: {pub_key}")
            return -1
        
        # Sign with local key
        sign_cmd = (
            ["python3", sign_script, "add_hash_footer"]
            + ["--partition_name", img_cfg[0]]
            + ["--partition_size", img_cfg[2]]
            + ["--image", input_img]
            + ["--key", pub_key]
            + ["--algorithm", img_cfg[3]]
            + ["--kernel_cmdline", "bootverify"]
        )
    
    print_info(f"Signing boot image footer...")
    if run_script(sign_cmd) == 0:
        print_info(f"Successfully signed boot image: {img_cfg[0]}")
    else:
        print(f"[ERROR] Failed to sign boot image: {img_cfg[0]}")
        return -1
    
    # Re-generate vbmeta blob
    if KMS_ENABLED:
        regenerate_cmd = (
            ["python3", sign_script, "make_vbmeta_image"]
            + ["--output", vbmeta_img]
            + ["--key", pub_key]
            + ["--algorithm", img_cfg[3]]
            + ["--include_descriptors_from_image", input_img]
            + ["--pincode", args.pincode]
            + ["--key_id", key_id]
        )
    else:
        regenerate_cmd = (
            ["python3", sign_script, "make_vbmeta_image"]
            + ["--output", vbmeta_img]
            + ["--key", pub_key]
            + ["--algorithm", img_cfg[3]]
            + ["--include_descriptors_from_image", input_img]
        )
    
    print_info(f"Generating vbmeta image...")
    if run_signing_with_kms_error_handling(regenerate_cmd) == 0:
        print_info(f"Successfully generated vbmeta image: {img_cfg[4]}")
        return 0
    else:
        print(f"[ERROR] Failed to generate vbmeta image: {img_cfg[4]}")
        return -1


if __name__ == "__main__":
    args = parse_args()
    
    print_info(f"=== Image Signing Tool ===")
    print_info(f"OEM: {args.oem}")
    print_info(f"Image: {args.image_name}")
    print_info(f"KMS Mode: {'ENABLED' if KMS_ENABLED else 'DISABLED'}")
    
    # Load configuration
    if not os.path.exists(image_configs):
        print(f"[ERROR] Configuration file not found: {image_configs}")
        sys.exit(1)
    
    with open(image_configs, "r") as config_file:
        configs = json.load(config_file)
    
    if args.oem not in configs:
        print(f"[ERROR] OEM '{args.oem}' not found in configuration")
        print(f"Available OEMs: {list(configs.keys())}")
        sys.exit(1)
    
    # Route to appropriate signing function
    if args.image_name in ["vbmeta", "vbmeta_r"]:
        status = sign_vbmeta_image(args, configs)
    else:
        status = sign_bootloader_image(args, configs)
    
    if status == 0:
        print_info(f"=== Image signing completed successfully ===")
    else:
        print(f"[ERROR] Image signing failed")
        sys.exit(1)
