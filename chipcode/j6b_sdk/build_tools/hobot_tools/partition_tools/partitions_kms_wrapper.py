#!/usr/bin/env python3
"""
KMS-Aware partitions.py Wrapper

This script wraps the original partitions.py to automatically select the correct
partition configuration directory based on PART_BUILD_WITH_KMS_KEYS environment variable.

Usage:
    python3 partitions_kms_wrapper.py [original partitions.py arguments]

Environment Variables:
    PART_BUILD_WITH_KMS_KEYS - Set to 'y' for KMS mode, 'n' for local mode
    
KMS Mode (PART_BUILD_WITH_KMS_KEYS=y):
    - Uses partition_config_files/sub_config_kms/
    - Expects pre-signed images in ${PRODUCT_IMAGE_DIR}
    - No pre_cmd execution
    
Local Mode (PART_BUILD_WITH_KMS_KEYS=n or unset):
    - Uses partition_config_files/sub_config/
    - Executes pre_cmd for on-demand signing
    - Uses ${TARGET_DEPLOY_DIR}
"""

import os
import sys
import subprocess
import json


def validate_kms_signed_images():
    """
    Validate that all required KMS-signed images exist.

    sign_secure_boot_images() / create_signed_images.py writes signed images to
    ${PRODUCT_IMAGE_DIR}/img_packages/.  partitions.py then uses PRODUCT_IMAGE_DIR
    as its image_out_dir, so both locations must be checked.
    """
    product_dir = os.getenv('PRODUCT_IMAGE_DIR')
    if not product_dir:
        print("[ERROR] PRODUCT_IMAGE_DIR environment variable not set")
        return False

    # Primary location: img_packages/ sub-directory written by create_signed_images.py
    img_packages_dir = os.path.join(product_dir, 'img_packages')

    required_images = [
        'bl31.img',
        'optee.img',
        'uboot.img',
        'acore_cfg.img',
    ]

    missing_images = []
    for img in required_images:
        # Accept the image if it exists in either img_packages/ or PRODUCT_IMAGE_DIR
        found = (os.path.exists(os.path.join(img_packages_dir, img)) or
                 os.path.exists(os.path.join(product_dir, img)))
        if not found:
            missing_images.append(img)

    if missing_images:
        print(f"[ERROR] Missing KMS-signed images. Checked:")
        print(f"  - {img_packages_dir}")
        print(f"  - {product_dir}")
        for img in missing_images:
            print(f"  ✗ {img}")
        print("\nEnsure sign_secure_boot_images() completed successfully")
        print("before running partitions.py in KMS mode")
        return False

    print(f"[INFO] ✓ All KMS-signed images found (img_packages or PRODUCT_IMAGE_DIR)")
    return True


def setup_partition_config_dir():
    """
    Setup the correct partition config directory based on KMS mode
    
    Returns:
        str: Path to partition config directory
    """
    kms_mode = os.getenv('PART_BUILD_WITH_KMS_KEYS', 'n').lower()

    # Get base partition config directory
    partition_config_base = os.getenv('SRC_PARTITION_CONFIG_DIR')
    if not partition_config_base:
        # Fallback to finding it relative to script location
        script_dir = os.path.dirname(os.path.abspath(__file__))
        sdk_root = os.path.abspath(os.path.join(script_dir, '../../../..'))
        partition_config_base = os.path.join(
            sdk_root, 'j6b_sdk/device/horizon/j6/partition_config_files'
        )

    print(f"[DEBUG] partition_config_base: {partition_config_base}")

    if kms_mode == 'y':
        sub_config_dir = os.path.join(partition_config_base, 'sub_config_kms')
        print(f"[INFO] KMS Mode: Using {sub_config_dir}")

        # Validate KMS signed images exist
        if not validate_kms_signed_images():
            sys.exit(1)
    else:
        sub_config_dir = os.path.join(partition_config_base, 'sub_config')
        print(f"[INFO] Local Mode: Using {sub_config_dir}")

    print(f"[DEBUG] sub_config_dir: {sub_config_dir}")

    if not os.path.exists(sub_config_dir):
        print(f"[ERROR] Partition config directory not found: {sub_config_dir}")
        sys.exit(1)

    # Export the sub_config directory for use by gen_gpt.py
    os.environ['PARTITION_SUB_CONFIG_DIR'] = sub_config_dir

    return sub_config_dir


def modify_gpt_config_for_kms(gpt_config_path, sub_config_dir):
    """
    Modify GPT config JSON to point to correct sub_config directory
    
    Args:
        gpt_config_path: Path to GPT configuration JSON
        sub_config_dir: Sub-config directory to use
    """
    try:
        with open(gpt_config_path, 'r') as f:
            gpt_config = json.load(f)
        
        # Update sub_config paths if present
        modified = False
        for part_name, part_info in gpt_config.items():
            if isinstance(part_info, dict) and 'sub_config' in part_info:
                old_path = part_info['sub_config']
                # Replace sub_config with sub_config_kms (or vice versa)
                new_path = old_path.replace('/sub_config/', f'/{os.path.basename(sub_config_dir)}/')
                if old_path != new_path:
                    part_info['sub_config'] = new_path
                    modified = True
        
        if modified:
            # Write back modified config
            with open(gpt_config_path, 'w') as f:
                json.dump(gpt_config, f, indent=2)
            print(f"[INFO] Updated GPT config to use {os.path.basename(sub_config_dir)}")
    
    except Exception as e:
        print(f"[WARNING] Could not modify GPT config: {e}")


def regenerate_gpt_config_for_kms(script_dir):
    """
    Regenerate the GPT config JSON (out_gpt_config) using PARTITION_SUB_CONFIG_DIR.

    build.sh calls build_gpt (GPTParse.py -p) BEFORE build_img, so j6b-gpt.json is
    already written from sub_config/ at that point.  When KMS mode is active we must
    regenerate it so that partitions.py reads make_by_other:true from sub_config_kms/.

    PARTITION_SUB_CONFIG_DIR must already be set in os.environ before calling this.
    """
    print("[INFO] KMS mode: regenerating GPT config with sub_config_kms/ overrides...")
    gpt_parse_script = os.path.join(script_dir, 'GPTParse.py')
    if not os.path.exists(gpt_parse_script):
        print(f"[WARNING] GPTParse.py not found at {gpt_parse_script}, "
              "skipping GPT config regeneration")
        return

    cmd = [sys.executable, gpt_parse_script, '-p']
    env = os.environ.copy()  # PARTITION_SUB_CONFIG_DIR is already in os.environ
    try:
        result = subprocess.run(cmd, env=env)
        if result.returncode != 0:
            print(f"[ERROR] GPTParse.py -p failed with code {result.returncode}")
            sys.exit(result.returncode)
        print("[INFO] GPT config regenerated with sub_config_kms/ overrides.")
    except Exception as e:
        print(f"[ERROR] Failed to run GPTParse.py -p: {e}")
        sys.exit(1)


def main():
    """Main wrapper function"""
    print("=" * 70)
    print("KMS-Aware Partitions Wrapper")
    print("=" * 70)
    
    # Setup partition config directory (sets PARTITION_SUB_CONFIG_DIR in os.environ)
    sub_config_dir = setup_partition_config_dir()

    # Get path to original partitions.py
    script_dir = os.path.dirname(os.path.abspath(__file__))

    # In KMS mode: regenerate j6b-gpt.json now that PARTITION_SUB_CONFIG_DIR is set.
    # build_gpt (GPTParse.py -p) ran earlier from sub_config/ — we must rerun it so
    # that partitions.py sees make_by_other:true from sub_config_kms/*.json.
    kms_mode = os.getenv('PART_BUILD_WITH_KMS_KEYS', 'n').lower()
    if kms_mode == 'y':
        regenerate_gpt_config_for_kms(script_dir)

    original_partitions = os.path.join(script_dir, 'partitions_original.py')
    
    if not os.path.exists(original_partitions):
        # If wrapper is used in-place, look for original in same directory
        original_partitions = os.path.join(script_dir, 'partitions.py')
        if os.path.basename(__file__) == 'partitions.py':
            print("[ERROR] Cannot find original partitions.py")
            print("Rename this wrapper to partitions_kms_wrapper.py and")
            print("rename original partitions.py to partitions_original.py")
            sys.exit(1)
    
    # Modify GPT config if needed
    gpt_config = os.getenv('GPT_CONFIG')
    if gpt_config and os.path.exists(gpt_config):
        modify_gpt_config_for_kms(gpt_config, sub_config_dir)
    
    # Execute original partitions.py with all original arguments
    cmd = [sys.executable, original_partitions] + sys.argv[1:]
    
    print(f"[INFO] Executing: {' '.join(cmd)}")
    print("=" * 70)
    
    try:
        result = subprocess.run(cmd)
        sys.exit(result.returncode)
    except KeyboardInterrupt:
        print("\n[INFO] Interrupted by user")
        sys.exit(130)
    except Exception as e:
        print(f"[ERROR] Failed to execute partitions.py: {e}")
        sys.exit(1)


if __name__ == '__main__':
    main()
