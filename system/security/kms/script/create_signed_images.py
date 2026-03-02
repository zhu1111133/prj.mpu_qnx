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

# --- KMS PINCODE LOGIC ---
import configparser
import importlib.util

def get_env_bootstrap():
    script_dir = Path(__file__).resolve().parent
    env_bootstrap_path = script_dir / "env_bootstrap.py"
    if not env_bootstrap_path.exists():
        # Search upwards for env_bootstrap.py
        for parent in script_dir.parents:
            candidate = parent / "env_bootstrap.py"
            if candidate.exists():
                env_bootstrap_path = candidate
                break
    spec = importlib.util.spec_from_file_location("env_bootstrap", str(env_bootstrap_path))
    env_bootstrap = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(env_bootstrap)
    return env_bootstrap

env_bootstrap = get_env_bootstrap()

def get_kms_key_cfg_path(oem_name):
    return env_bootstrap.set_kms_config_for_customer(oem_name)

def get_smartcard_pw(cfg_path):
    config = configparser.ConfigParser()
    config.read(cfg_path)
    if "smartcard_info" in config:
        return config["smartcard_info"].get("smartcard_pw")
    raise KeyError("smartcard_pw not found in kms_key.cfg")

def get_sec_boot_sign(cfg_path):
    config = configparser.ConfigParser()
    config.read(cfg_path)
    if "boot_sign_keyinfo" in config:
        return config["boot_sign_keyinfo"].get("sec_boot_sign")
    raise KeyError("sec_boot_sign not found in kms_key.cfg")

# Fetch pincode for KMS ON
OEM_NAME = os.getenv('OEM') or 'ppj_fvg4'
KMS_KEY_CFG_PATH = get_kms_key_cfg_path(OEM_NAME)
SMARTCARD_PINCODE = get_smartcard_pw(KMS_KEY_CFG_PATH)
SEC_BOOT_SIGN_KEY_ID = get_sec_boot_sign(KMS_KEY_CFG_PATH)
os.environ['KMS_KEY_CFG_PATH'] = KMS_KEY_CFG_PATH
os.environ['SMARTCARD_PINCODE'] = SMARTCARD_PINCODE
os.environ['SEC_BOOT_SIGN_KEY_ID'] = SEC_BOOT_SIGN_KEY_ID
print(f"[DEBUG:create_signed_images.py] Auto-selected KMS_KEY_CFG_PATH: {KMS_KEY_CFG_PATH}")
print(f"[DEBUG:create_signed_images.py] Auto-read SMARTCARD_PINCODE: {SMARTCARD_PINCODE}")
print(f"[DEBUG:create_signed_images.py] Auto-read SEC_BOOT_SIGN_KEY_ID: {SEC_BOOT_SIGN_KEY_ID}")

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
    
    kms_key_cfg_path = os.environ.get("KMS_KEY_CFG_PATH")
    try:
        pin_code = get_smartcard_pw(kms_key_cfg_path)
        key_id = get_sec_boot_sign(kms_key_cfg_path)
    except Exception as e:
        print(f"[ERROR] Could not read smartcard_pw or sec_boot_sign from {kms_key_cfg_path}: {e}")
        return -1
    print(f"[DEBUG] Using PIN (smartcard_pw): {pin_code}")
    print(f"[DEBUG] Using KEY_ID (sec_boot_sign): {key_id}")
    img_cfg = configs[args.oem].get(args.image_name)
    
    if img_cfg is None:
        print(f"[INFO] Image configuration not found for: {args.image_name} - skipping (not required for this build)")
        return 0  # Gracefully skip: recovery images (_r) are not in image_configs.json when unused
    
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
    # Always place output in 'img_packages' subdirectory
    output_dir_base = os.path.join(args.image_path, 'img_packages')
    output_img = os.path.join(output_dir_base, img_cfg[-1])
    
    # Validate input image exists, print absolute path for debug
    abs_input_img = os.path.abspath(input_img)
    print(f"[DEBUG] Checking input image for {args.image_name}: {abs_input_img}")
    if not os.path.exists(input_img):
        print(f"[ERROR] Input image not found: {abs_input_img}")
        print(f"[DEBUG] Current working directory: {os.getcwd()}")
        print(f"[DEBUG] Listing directory: {os.path.dirname(abs_input_img)}")
        try:
            print(os.listdir(os.path.dirname(abs_input_img)))
        except Exception as e:
            print(f"[DEBUG] Could not list directory: {e}")
        return -1
    
    # Build signing command
    sign_cmd[0] = input_img
    sign_cmd[1] = tmp_img
    
    # KMS signing with smartcard
    # Pass KEY_ID (sec_boot_sign) and PIN (smartcard_pw) as last arguments
    sign_cmd = ["python3", sign_script] + sign_cmd + [key_id, pin_code]
    
    # Add post-hash images for ACFG
    if img_cfg[7] == "ACFG":
        sign_cmd = sign_cmd + [bl31_img, optee_img, uboot_img]
    
    print_info(f"Signing {img_cfg[7]} image...")
    print(f"Command: {' '.join(sign_cmd)}")
    
    # Execute signing
    if run_script(sign_cmd) == 0:
        print_info(f"Successfully signed image: {img_cfg[7]}")
        # Ensure output directory exists
        output_dir = os.path.dirname(output_img)
        print(f"[DEBUG] Ensuring output directory exists: {output_dir}")
        try:
            os.makedirs(output_dir, exist_ok=True)
        except Exception as e:
            print(f"[ERROR] Failed to create output directory: {output_dir}, error: {e}")
            return -1
        # Copy signed image to final location
        print(f"[DEBUG] Copying signed image from {os.path.abspath(tmp_img)} to {os.path.abspath(output_img)}")
        try:
            shutil.copy(tmp_img, output_img)
            print_info(f"Copied signed image to: {output_img}")
        except Exception as e:
            print(f"[ERROR] Failed to copy signed image: {e}")
            print(f"[DEBUG] tmp_img exists: {os.path.exists(tmp_img)}")
            print(f"[DEBUG] output_img dir exists: {os.path.exists(output_dir)}")
            return -1
        # Extra diagnostics: list output directory contents
        print(f"[DEBUG] Listing contents of output directory: {output_dir}")
        try:
            for f in os.listdir(output_dir):
                print(f"    - {f}")
        except Exception as e:
            print(f"[ERROR] Could not list output directory: {e}")
        # Check if output file exists after copy
        if not os.path.exists(output_img):
            print(f"[WARNING] Output file still missing after copy: {output_img}")
        else:
            print(f"[DEBUG] Output file confirmed present: {output_img}")
        return 0
    else:
        print(f"[ERROR] Failed to sign image: {img_cfg[7]}")
        return -1


def sign_vbmeta_image(args, configs):
    """Sign vbmeta images using avbtool.py"""
    
    sign_script = os.path.join(current_script_dir, "avbtool.py")
    print(f"[DEBUG:vbmeta] Using avbtool script: {sign_script}")
    if not os.path.exists(sign_script):
        print(f"[ERROR:vbmeta] AVB signing script not found: {sign_script}")
        return -1

    # Fetch PIN and key_id from kms_key.cfg
    kms_key_cfg_path = os.environ.get("KMS_KEY_CFG_PATH")
    try:
        pin_code = get_smartcard_pw(kms_key_cfg_path)
        key_id = get_sec_boot_sign(kms_key_cfg_path)
    except Exception as e:
        print(f"[ERROR:vbmeta] Could not read smartcard_pw or sec_boot_sign from {kms_key_cfg_path}: {e}")
        return -1
    img_cfg = configs[args.oem].get(args.image_name)
    if img_cfg is None:
        print(f"[INFO:vbmeta] Image configuration not found for: {args.image_name} - skipping (not required for this build)")
        return 0  # Gracefully skip: recovery images (_r) are not in image_configs.json when unused

    # vbmeta configuration
    boot_img_candidates = [
        os.path.join(args.image_path, img_cfg[1]),
        os.path.join(args.image_path, 'img_packages', img_cfg[1]),
        os.path.join(args.deploy_path, img_cfg[1]),
        os.path.join(args.deploy_path, 'boot', img_cfg[1]),
        os.path.join(args.deploy_path, 'boot', 'boot.img'),
        os.path.join(args.image_path, 'boot.img'),
        os.path.join(args.image_path, 'boot', 'boot.img'),
    ]
    found_boot_img = None
    for candidate in boot_img_candidates:
        if os.path.exists(candidate):
            found_boot_img = candidate
            break

    vbmeta_img = os.path.join(args.image_path, 'img_packages', img_cfg[4])
    pub_key = os.path.join(current_script_dir, img_cfg[5])

    print(f"[DEBUG:vbmeta] image_name: {args.image_name}")
    print(f"[DEBUG:vbmeta] boot_img_candidates: {boot_img_candidates}")
    print(f"[DEBUG:vbmeta] vbmeta_img: {vbmeta_img}")
    print(f"[DEBUG:vbmeta] pub_key: {pub_key}")
    print(f"[DEBUG:vbmeta] key_id: {key_id}")
    print(f"[DEBUG:vbmeta] algorithm: {img_cfg[3]}")
    print(f"[DEBUG:vbmeta] pincode: {pin_code}")

    if not found_boot_img:
        print(f"[WARNING:vbmeta] Input file for {args.image_name} (boot.img) not found in any known location.")
        for candidate in boot_img_candidates:
            print(f"[DEBUG:vbmeta] Checked: {candidate}")
        print(f"[INFO:vbmeta] Skipping signing for {args.image_name} (optional, file missing)")
        return 0
    else:
        print(f"[DEBUG:vbmeta] Found boot.img for {args.image_name} at: {found_boot_img}")

    # Sign with KMS using the found boot.img path
    sign_cmd = (
        ["python3", sign_script, "add_hash_footer"]
        + ["--partition_name", img_cfg[0]]
        + ["--partition_size", img_cfg[2]]
        + ["--image", found_boot_img]
        + ["--key", pub_key]
        + ["--algorithm", img_cfg[3]]
        + ["--kernel_cmdline", "bootverify"]
        + ["--pincode", pin_code]
        + ["--key_id", key_id]
    )

    print_info(f"[vbmeta] Signing boot image footer...")
    print(f"[DEBUG:vbmeta] sign_cmd: {' '.join(str(x) for x in sign_cmd)}")
    sign_result = run_script(sign_cmd)
    print(f"[DEBUG:vbmeta] sign_cmd result: {sign_result}")
    if sign_result == 0:
        print_info(f"[vbmeta] Successfully signed boot image: {img_cfg[0]}")
    else:
        print(f"[ERROR:vbmeta] Failed to sign boot image: {img_cfg[0]}")
        return -1

    # Re-generate vbmeta blob with KMS signing, using the found boot.img path
    regenerate_cmd = (
        ["python3", sign_script, "make_vbmeta_image"]
        + ["--output", vbmeta_img]
        + ["--key", pub_key]
        + ["--algorithm", img_cfg[3]]
        + ["--include_descriptors_from_image", found_boot_img]
        + ["--pincode", pin_code]
        + ["--key_id", key_id]
    )

    print_info(f"[vbmeta] Generating vbmeta image...")
    print(f"[DEBUG:vbmeta] regenerate_cmd: {' '.join(str(x) for x in regenerate_cmd)}")
    regen_result = run_signing_with_kms_error_handling(regenerate_cmd)
    print(f"[DEBUG:vbmeta] regenerate_cmd result: {regen_result}")
    if os.path.exists(vbmeta_img):
        print(f"[DEBUG:vbmeta] Output vbmeta image exists: {vbmeta_img}")
    else:
        print(f"[ERROR:vbmeta] Output vbmeta image missing after signing: {vbmeta_img}")

    if regen_result == 0:
        print_info(f"[vbmeta] Successfully generated vbmeta image: {img_cfg[4]}")
        return 0
    else:
        print(f"[ERROR:vbmeta] Failed to generate vbmeta image: {img_cfg[4]}")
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

    # --- PATCH: Ensure KMS_KEY_CFG_PATH is set using env_bootstrap.py if needed ---
    if KMS_ENABLED:
        kms_key_cfg_path = os.environ.get("KMS_KEY_CFG_PATH")
        oem = args.oem or os.environ.get("OEM") or os.environ.get("RB_CUSTOMER_NAME")
        if not kms_key_cfg_path:
            print("[DEBUG:create_signed_images.py] KMS_KEY_CFG_PATH is not set, attempting to auto-detect via env_bootstrap.py", file=sys.stderr)
            if oem:
                try:
                    result = subprocess.run([
                        sys.executable,
                        os.path.join(os.path.dirname(__file__), "env_bootstrap.py"),
                        "--auto-select", oem
                    ], capture_output=True, text=True, check=True)
                    lines = [l.strip() for l in result.stdout.splitlines() if l.strip().endswith('.cfg')]
                    if lines:
                        kms_key_cfg_path = lines[-1]
                        os.environ["KMS_KEY_CFG_PATH"] = kms_key_cfg_path
                        print(f"[DEBUG:create_signed_images.py] Auto-set KMS_KEY_CFG_PATH = {kms_key_cfg_path}", file=sys.stderr)
                    else:
                        print(f"[ERROR:create_signed_images.py] env_bootstrap.py did not return a .cfg path. Output: {result.stdout}", file=sys.stderr)
                except Exception as e:
                    print(f"[ERROR:create_signed_images.py] Failed to auto-detect KMS_KEY_CFG_PATH: {e}", file=sys.stderr)
            else:
                print("[ERROR:create_signed_images.py] OEM not set, cannot auto-detect KMS_KEY_CFG_PATH", file=sys.stderr)
        else:
            print(f"[DEBUG:create_signed_images.py] KMS_KEY_CFG_PATH already set: {kms_key_cfg_path}", file=sys.stderr)
    # --- END PATCH ---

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
    
    # Pre-check: Ensure all input files exist before signing loop (for debug)
    if args.image_name == "bl31":
        print("[DEBUG] Pre-checking all input files for this OEM...")
        for k, v in configs[args.oem].items():
            if isinstance(v, list) and len(v) > 0:
                input_path = os.path.join(args.deploy_path, v[0])
                if not os.path.exists(input_path):
                    print(f"[ERROR] Pre-check: Input file missing for {k}: {input_path}")
                else:
                    print(f"[DEBUG] Pre-check: Found input file for {k}: {input_path}")

    # Loop over all images, continue on error, collect/report failures at end (like KMS OFF)
    image_list = [
#        "bl31", "bl31_r", "optee", "optee_r", "uboot", "uboot_r", "acfg", "acfg_r", "vbmeta", "vbmeta_r"
        "bl31", "optee", "uboot", "acfg", "vbmeta"
    ]
    failed_images = []
    for img in image_list:
        print(f"\n[INFO] === Signing image: {img} ===")
        args.image_name = img
        # if img in ["vbmeta", "vbmeta_r"]:
        if img in ["vbmeta"]:
            print_info(f"[create_signed_images.py] Routing to: sign_vbmeta_image()")
            status = sign_vbmeta_image(args, configs)
        else:
            print_info(f"[create_signed_images.py] Routing to: sign_bootloader_image()")
            status = sign_bootloader_image(args, configs)
        if status != 0:
            failed_images.append(img)
    if failed_images:
        print("\n[SUMMARY] The following images failed to sign or copy:")
        for img in failed_images:
            print(f"  ✗ {img}")
        print("="*80 + "\n")
        sys.exit(1)
    else:
        print("\n[SUMMARY] All images signed and copied successfully.")
        print("="*80 + "\n")
