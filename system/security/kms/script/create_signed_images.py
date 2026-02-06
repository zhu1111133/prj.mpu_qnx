#!/usr/bin/env python3

import argparse
import subprocess
import os
import json
from pathlib import Path
import shutil
import sys

# Print debug header
print("\n" + "="*80)
print("[DEBUG:create_signed_images.py] Script starting")
print("="*80)

# Check if KMS signing is enabled via environment variable
# Note: This script should only be called when PART_BUILD_WITH_KMS_KEYS=y
KMS_ENABLED = os.getenv('PART_BUILD_WITH_KMS_KEYS', 'n') == 'y'

print(f"[DEBUG:create_signed_images.py] PART_BUILD_WITH_KMS_KEYS = {os.getenv('PART_BUILD_WITH_KMS_KEYS')}")
print(f"[DEBUG:create_signed_images.py] KMS_ENABLED = {KMS_ENABLED}")

if not KMS_ENABLED:
    print("[ERROR:create_signed_images.py] This script should only be called when PART_BUILD_WITH_KMS_KEYS=y")
    print("[ERROR:create_signed_images.py] For non-KMS builds, signing is disabled (same as develop branch)")
    sys.exit(1)

# Print environment variables for debugging
print(f"[DEBUG:create_signed_images.py] Environment Variables:")
print(f"[DEBUG:create_signed_images.py]   OEM = {os.getenv('OEM')}")
print(f"[DEBUG:create_signed_images.py]   RB_CUSTOMER_NAME = {os.getenv('RB_CUSTOMER_NAME')}")
print(f"[DEBUG:create_signed_images.py]   KMS_KEY_CFG_PATH = {os.getenv('KMS_KEY_CFG_PATH')}")
print(f"[DEBUG:create_signed_images.py]   HR_TARGET_MODE = {os.getenv('HR_TARGET_MODE')}")
print(f"[DEBUG:create_signed_images.py]   PYTHONPATH = {os.getenv('PYTHONPATH', 'Not set')}")
print(f"[DEBUG:create_signed_images.py]   PATH = {os.getenv('PATH', 'Not set')[:200]}...")  # First 200 chars
print(f"[DEBUG:create_signed_images.py] Python executable = {sys.executable}")
print(f"[DEBUG:create_signed_images.py] Python version = {sys.version}")
print(f"[DEBUG:create_signed_images.py] Current working directory = {os.getcwd()}")
print(f"[DEBUG:create_signed_images.py] Script directory = {Path(__file__).resolve().parent}")

# Import KMS exceptions
print(f"[DEBUG:create_signed_images.py] Attempting to import kms_lib...")
try:
    from kms_lib.kms.kms_exceptions import KmsError, KmsLoginError
    print(f"[DEBUG:create_signed_images.py] ✓ Successfully imported kms_lib.kms.kms_exceptions")
except ImportError as e:
    print(f"[DEBUG:create_signed_images.py] ✗ FAILED to import kms_lib: {e}")
    print("[WARNING] kms_lib not available - KMS signing will fail")
    print("")
    print("╔════════════════════════════════════════════════════════════════╗")
    print("║            kms_lib NOT FOUND - SIGNING WILL FAIL              ║")
    print("╚════════════════════════════════════════════════════════════════╝")
    print("")
    print("This Python environment does not have kms_lib installed.")
    print("")
    print("Solution:")
    print("  1. Run build inside Docker container where kms_lib is installed:")
    print("     ./build_docker.sh ./build.sh -P ppj_fvg4")
    print("")
    print("  OR")
    print("")
    print("  2. Install kms_lib in your current environment:")
    print("     pip3 install kms_lib kms-cli-tools kms-gui-tools")
    print("")
    print("Continuing anyway (will fail when signing is attempted)...")
    print("")
    KmsError = Exception
    KmsLoginError = Exception

current_script_dir = Path(__file__).resolve().parent
image_configs = os.path.join(current_script_dir, "kms_sign/configs/image_configs.json")

print(f"[DEBUG:create_signed_images.py] Image configs path = {image_configs}")
print("="*80 + "\n")


def print_info(message):
    print(f"[INFO] {message}")


def parse_args():
    parser = argparse.ArgumentParser(description="Generate Signed Bootloader Images with KMS Support")
    parser.add_argument("--deploy_path", required=True, help="Deploy Path (bootloader binaries)")
    parser.add_argument("--image_path", required=True, help="Product Image Path (final signed images)")
    parser.add_argument("--pincode", nargs="?", default=None, help="SmartCard Pincode (optional - will read from config if not provided)")
    parser.add_argument("--oem", required=True, help="OEM/Customer Name")
    parser.add_argument("--image_name", required=True, help="Image Name (bl31|optee|uboot|acfg|vbmeta)")
    return parser.parse_args()


def run_script(script_args):
    """Execute a subprocess command and return status"""
    # Set timeout: 60 seconds for KMS smartcard signing
    # This prevents hanging indefinitely waiting for smartcard
    timeout_seconds = 60
    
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
        print(f"  - Smartcard is not inserted or not responding")
        print(f"  - Wrong PIN code in config file")
        print(f"  - KMS/HSM service is not available")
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
    """Sign bootloader images (BL31, OP-TEE, U-Boot, ACORE_CFG) using mk_hb_img_bosch_adapted.py"""
    
    sign_script = os.path.join(current_script_dir, "mk_hb_img_bosch_adapted.py")
    if not os.path.exists(sign_script):
        print(f"[ERROR] KMS signing script not found: {sign_script}")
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
    
    # KMS signing with smartcard
    # PIN is now read from KMS config file by kms_sign_mcu.py
    # No need to pass it via command line anymore
    sign_cmd = ["python3", sign_script] + sign_cmd + [key_id]
    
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
    
    print_info(f"Signing boot image footer...")
    if run_script(sign_cmd) == 0:
        print_info(f"Successfully signed boot image: {img_cfg[0]}")
    else:
        print(f"[ERROR] Failed to sign boot image: {img_cfg[0]}")
        return -1
    
    # Re-generate vbmeta blob with KMS signing
    regenerate_cmd = (
        ["python3", sign_script, "make_vbmeta_image"]
        + ["--output", vbmeta_img]
        + ["--key", pub_key]
        + ["--algorithm", img_cfg[3]]
        + ["--include_descriptors_from_image", input_img]
        + ["--pincode", args.pincode]
        + ["--key_id", key_id]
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
    
    print("\n" + "="*80)
    print_info(f"[create_signed_images.py] === Image Signing Tool ===")
    print("="*80)
    print_info(f"[create_signed_images.py] Arguments received:")
    print_info(f"[create_signed_images.py]   --oem           = {args.oem}")
    print_info(f"[create_signed_images.py]   --image_name    = {args.image_name}")
    print_info(f"[create_signed_images.py]   --deploy_path   = {args.deploy_path}")
    print_info(f"[create_signed_images.py]   --image_path    = {args.image_path}")
    print_info(f"[create_signed_images.py]   --pincode       = {'***SET***' if args.pincode else 'None (will read from config)'}")
    print_info(f"[create_signed_images.py] KMS Mode: ENABLED")
    
    # Show current environment after argument parsing
    print(f"[DEBUG:create_signed_images.py] Current KMS_KEY_CFG_PATH = {os.getenv('KMS_KEY_CFG_PATH')}")
    
    # Check paths exist
    print(f"[DEBUG:create_signed_images.py] Checking paths:")
    print(f"[DEBUG:create_signed_images.py]   Deploy path exists: {os.path.exists(args.deploy_path)}")
    if not os.path.exists(args.deploy_path):
        print(f"[ERROR:create_signed_images.py] Deploy path does not exist: {args.deploy_path}")
    print(f"[DEBUG:create_signed_images.py]   Image path directory: {os.path.dirname(args.image_path)}")
    print(f"[DEBUG:create_signed_images.py]   Image path dir exists: {os.path.exists(os.path.dirname(args.image_path))}")
    
    # Load configuration
    print(f"[DEBUG:create_signed_images.py] Loading configuration from: {image_configs}")
    if not os.path.exists(image_configs):
        print(f"[ERROR:create_signed_images.py] Configuration file not found: {image_configs}")
        sys.exit(1)
    
    with open(image_configs, "r") as config_file:
        configs = json.load(config_file)
    
    print(f"[DEBUG:create_signed_images.py] Available OEMs in config: {list(configs.keys())}")
    
    if args.oem not in configs:
        print(f"[ERROR:create_signed_images.py] OEM '{args.oem}' not found in configuration")
        print(f"[ERROR:create_signed_images.py] Available OEMs: {list(configs.keys())}")
        sys.exit(1)
    
    print(f"[DEBUG:create_signed_images.py] OEM '{args.oem}' found in configuration")
    print(f"[DEBUG:create_signed_images.py] Available images for {args.oem}: {[k for k in configs[args.oem].keys() if not k.startswith('_')]}")
    print("="*80 + "\n")
    
    # Route to appropriate signing function
    if args.image_name in ["vbmeta", "vbmeta_r"]:
        print_info(f"[create_signed_images.py] Routing to: sign_vbmeta_image()")
        status = sign_vbmeta_image(args, configs)
    else:
        print_info(f"[create_signed_images.py] Routing to: sign_bootloader_image()")
        status = sign_bootloader_image(args, configs)
    
    if status == 0:
        print("\n" + "="*80)
        print_info(f"[create_signed_images.py] === Image signing completed successfully ===")
        print("="*80 + "\n")
    else:
        print("\n" + "="*80)
        print(f"[ERROR:create_signed_images.py] Image signing failed with status code: {status}")
        print("="*80 + "\n")
        sys.exit(1)
