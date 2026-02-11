#!/usr/bin/env python3
import json
import os
import sys
import zipfile
import logging
import argparse
import shutil
import hashlib
import subprocess
from datetime import datetime

from cryptography.hazmat.primitives.asymmetric import rsa, padding
from cryptography.hazmat.primitives import serialization, hashes
from cryptography.exceptions import InvalidSignature


# update.zip structure:
# |--app_1
# 	|--manifest.json
# 	|--artefact_0
# 		|--all_in_one_full_signed.signature (only in signed)
# 		|--all_in_one_full_signed.zip OR all_in_one_full.zip
# 		|--j6b-gpt.json
# 		|--manifest.json
# |--vehiclepkg
# 	|--signedcontainer
# 		|--vehicle_package_manifest.json
# |--manifest.json

OTA_CONFIG = None

def load_ota_config():
    """Load OTA configuration from ota_config.json"""
    script_dir = os.path.dirname(os.path.abspath(__file__))
    config_path = os.path.join(script_dir, "mk_bosch_otapkg.json")
    if not os.path.exists(config_path):
        raise FileNotFoundError(f"OTA config file not found: {config_path}")
    with open(config_path, 'r') as f:
        return json.load(f)


def calculate_sha256(file_path):
    sha256_hash = hashlib.sha256()
    with open(file_path, "rb") as f:
        for byte_block in iter(lambda: f.read(4096), b""):
            sha256_hash.update(byte_block)
    return sha256_hash.digest()


def load_private_key(private_key_file):
    with open(private_key_file, 'rb') as f:
        pem_private_key = f.read()
    private_key = serialization.load_pem_private_key(
        pem_private_key,
        password=None,
    )
    return private_key


def load_public_key(public_key_file):
    with open(public_key_file, 'rb') as f:
        pem_public_key = f.read()
    public_key = serialization.load_pem_public_key(pem_public_key)
    return public_key


def sign_data(private_key, data):
    signature = private_key.sign(
        data,
        padding.PSS(
            mgf=padding.MGF1(hashes.SHA256()),
            salt_length=padding.PSS.MAX_LENGTH
        ),
        hashes.SHA256()
    )
    return signature


def save_signature_to_file(signature, signature_file):
    hex_signature = ', '.join(f'0x{byte:02x}' for byte in signature)
    with open(signature_file, 'w') as f:
        f.write(hex_signature)


def verify_signature(public_key, data, signature, output_dir):
    rsa_file = os.path.join(output_dir, "update.rsa")
    try:
        public_key.verify(
            signature,
            data,
            padding.PSS(
                mgf=padding.MGF1(hashes.SHA256()),
                salt_length=padding.PSS.MAX_LENGTH
            ),
            hashes.SHA256()
        )
        print("The signature is valid.")
        save_signature_to_file(signature, rsa_file)
        print(f"The signature written to {rsa_file}.")
    except InvalidSignature:
        print("The signature is invalid.")


def create_app_1_package(output_dir, use_signed_zip):
    img_packages_dir = os.path.join(base_dir, "img_packages")
    ota_hr_packages_dir = os.path.join(base_dir, "ota_hr_packages")
    # ota pkg
    all_in_one_dir = os.path.join(ota_hr_packages_dir, "all_in_one.zip")
    all_in_one_full_dir = os.path.join(ota_hr_packages_dir, "all_in_one_full.zip")
    all_in_one_signed_dir = os.path.join(ota_hr_packages_dir, "all_in_one_signed.zip")
    all_in_one_full_signed_dir = os.path.join(ota_hr_packages_dir, "all_in_one_full_signed.zip")
    # inc ota pkg
    #all_in_one_inc_dir = os.path.join(ota_hr_packages_dir, "all_in_one_inc.zip")
    all_in_one_signed_inc_dir = os.path.join(ota_hr_packages_dir, "all_in_one_signed_inc.zip")
    #all_in_one_full_signed_inc_dir = os.path.join(ota_hr_packages_dir, "all_in_one_full_signed_inc.zip")

    os.makedirs(output_dir, exist_ok=True)

    # Copy j6b-gpt.json
    gpt_json_file = os.path.join(img_packages_dir, "j6b-gpt.json")
    if not os.path.exists(gpt_json_file):
        raise FileNotFoundError(f"can not find: {gpt_json_file}")
    shutil.copy(gpt_json_file, output_dir)

    # Determine filenames
    if use_signed_zip:
        if os.path.exists(all_in_one_signed_dir):
            zip_filename = "all_in_one_signed.zip"
            sig_filename = "all_in_one_signed.signature"
        elif os.path.exists(all_in_one_full_signed_dir):
            zip_filename = "all_in_one_full_signed.zip"
            sig_filename = "all_in_one_full_signed.signature"
        elif os.path.exists(all_in_one_signed_inc_dir):
            zip_filename = "all_in_one_signed_inc.zip"
            sig_filename = "all_in_one_signed_inc.signature"
        else:
            zip_filename = "all_in_one_full_signed_inc.zip"
            sig_filename = "all_in_one_full_signed_inc.signature"
    else:
        sig_filename = None
        if os.path.exists(all_in_one_dir):
            zip_filename = "all_in_one.zip"
        elif os.path.exists(all_in_one_full_dir):
            zip_filename = "all_in_one_full.zip"
        else:
            zip_filename = "all_in_one_inc.zip"

    # Copy files
    files_to_copy = [zip_filename]
    if sig_filename:
        files_to_copy.append(sig_filename)

    for filename in files_to_copy:
        src = os.path.join(ota_hr_packages_dir, filename)
        dst = os.path.join(output_dir, filename)
        if not os.path.exists(src):
            raise FileNotFoundError(f"can not find: {src}")
        shutil.copy(src, dst)

    # Generate inner manifest.json
    manifest_data = {"packages": []}
    if sig_filename:
        manifest_data["packages"].append({
            "filename": sig_filename,
            "type": "signature",
            "full": 1,
            "signed": 1
        })
    manifest_data["packages"].append({
        "filename": zip_filename,
        "type": "package",
        "full": 1,
        "signed": 1 if use_signed_zip else 0
    })
    manifest_data["packages"].append({
        "filename": "j6b-gpt.json",
        "type": "manifest",
        "full": 0,
        "signed": 0
    })

    manifest_path = os.path.join(output_dir, "manifest.json")
    with open(manifest_path, 'w') as f:
        json.dump(manifest_data, f, indent=4)

    # Create artefact_0 (temp in base_dir to avoid collision)
    artefact_0_zip = os.path.join(base_dir, "artefact_0_temp")
    files_to_include = [f for f in files_to_copy] + ["j6b-gpt.json", "manifest.json"]

    with zipfile.ZipFile(artefact_0_zip, 'w', zipfile.ZIP_DEFLATED) as zipf:
        for filename in files_to_include:
            file_path = os.path.join(output_dir, filename)
            arcname = os.path.join("artefact_0", filename)
            zipf.write(file_path, arcname)

    # Outer manifest for app_1
    artefact_size = os.path.getsize(artefact_0_zip)
    outer_manifest_data = {
        "update_manifest": {
            "action": "install",
            "artifact_number": 1,
            "artifacts": [
                {
                    "artifact_package_size": artefact_size,
                    "artifact_security": {},
                    "artifact_address": "artefact_0",
                    "artifact_type": "MasterSoc",
                    "enableclone": OTA_CONFIG["platform"]["enableclone"],
                    "enablerollback": OTA_CONFIG["platform"]["enablerollback"]
                }
            ],
            "totalsize": artefact_size,
            "enableclone": OTA_CONFIG["platform"]["enableclone"],
            "enablerollback": OTA_CONFIG["platform"]["enablerollback"]
        }
    }

    outer_manifest_path = os.path.join(base_dir, "app1_outer_manifest_temp.json")
    with open(outer_manifest_path, 'w') as f:
        json.dump(outer_manifest_data, f, indent=4)

    # Build app_1
    app1_zip = os.path.join(output_dir, "app_1")
    with zipfile.ZipFile(app1_zip, 'w', zipfile.ZIP_DEFLATED) as zipf:
        zipf.write(outer_manifest_path, "manifest.json")
        with zipfile.ZipFile(artefact_0_zip, 'r') as inner_zip:
            for name in inner_zip.namelist():
                zipf.writestr(name, inner_zip.read(name))

    # Clean temp files inside output_dir (keep only app_1)
    for item in os.listdir(output_dir):
        if item != "app_1":
            path = os.path.join(output_dir, item)
            if os.path.isfile(path):
                os.remove(path)
            elif os.path.isdir(path):
                shutil.rmtree(path)

    # Clean global temp files
    for temp_file in [artefact_0_zip, outer_manifest_path]:
        if os.path.exists(temp_file):
            os.remove(temp_file)

    print(f"{app1_zip} generated")


def create_vehiclepkg_for_dir(output_dir):
    app_1_file = os.path.join(output_dir, "app_1")
    if not os.path.exists(app_1_file):
        raise FileNotFoundError(f"can not find: {app_1_file}")
    app_1_size = os.path.getsize(app_1_file)

    vehicle_package_manifest_data = {
        "estimatedDurationOfCampaign": 13493.0,
        "minimumSupportedUcmMasterVersion": "4.0.0.1234565",
        "maximumSupportedUcmMasterVersion": "4.0.0_vendor specific;13",
        "ucm": ["HouseKeeping"],
        "driverNotification": [
            {"approvalRequired": False, "notificationState": "activate"},
            {"approvalRequired": False, "notificationState": "cancel"},
            {"approvalRequired": False, "notificationState": "finish"},
            {"approvalRequired": False, "notificationState": "process"},
            {"approvalRequired": False, "notificationState": "rollBack"},
            {"approvalRequired": False, "notificationState": "transfer"}
        ],
        "ucmMasterFallback": [
            "UCM_MASTER_FALLBACK_ID_1",
            "UCM_MASTER_FALLBACK_ID_2",
            "UCM_MASTER_FALLBACK_ID_3",
            "UCM_MASTER_FALLBACK_ID_4"
        ],
        "rolloutQualification": [{
            "safetyPolicy": ["none", "car_parked", "windows_up"],
            "ucmProcessing": [{
                "ucm": "UCM1",
                "softwarePackageStep": [{
                    "activationSwitch": True,
                    "process": "app_1",
                    "transfer": [{
                        "storing": "none",
                        "softwarePackage": [{"name": "app_1", "size": app_1_size}]
                    }]
                }]
            }]
        }]
    }

    temp_manifest = os.path.join(base_dir, "vehicle_package_manifest_temp.json")
    with open(temp_manifest, 'w') as f:
        json.dump(vehicle_package_manifest_data, f, indent=4)

    signedcontainer = os.path.join(base_dir, "signedcontainer_temp")
    with zipfile.ZipFile(signedcontainer + ".zip", 'w') as zf:
        zf.write(temp_manifest, "vehicle_package_manifest.json")
    os.rename(signedcontainer + ".zip", signedcontainer)

    vehiclepkg = os.path.join(output_dir, "vehiclepkg")
    with zipfile.ZipFile(vehiclepkg + ".zip", 'w') as zf:
        zf.write(signedcontainer, "signedcontainer")
    os.rename(vehiclepkg + ".zip", vehiclepkg)

    # Clean temp
    os.remove(temp_manifest)
    os.remove(signedcontainer)
    print(f"{vehiclepkg} generated")


def create_manifest_for_dir(output_dir):
    app_1_file = os.path.join(output_dir, "app_1")
    vpkg_file = os.path.join(output_dir, "vehiclepkg")
    if not os.path.exists(app_1_file):
        raise FileNotFoundError(f"can not find: {app_1_file}")
    if not os.path.exists(vpkg_file):
        raise FileNotFoundError(f"can not find: {vpkg_file}")

    app_1_size = os.path.getsize(app_1_file)
    avpkg_size = os.path.getsize(vpkg_file)
    current_time = datetime.now().strftime("%Y-%m-%d %H:%M:%S.%f")

    # Try to read sys_version from gpt.json
    script_dir = os.path.dirname(os.path.abspath(__file__))
    script_parent_dir = os.path.dirname(script_dir)  # go to parent dir
    gpt_json_path = os.path.join(script_parent_dir, "gpt.json")
    sys_version = None

    try:
        with open(gpt_json_path, 'r') as f:
            gpt_data = json.load(f)
        sys_version = gpt_data["global"]["sys_version"]
        print(f"sys_version from gpt.json: {sys_version}")
    except (FileNotFoundError, KeyError, json.JSONDecodeError, TypeError) as e:
        print(f"Failed to read sys_version from {gpt_json_path}: {e}. Falling back to ota_config.json.")
        # Fallback to default from OTA_CONFIG
        try:
            sys_version = OTA_CONFIG["platform"]["sys_version"]
            print(f"Using fallback sys_version from ota_config.json: {sys_version}")
        except KeyError:
            raise ValueError("Neither gpt.json nor ota_config.json provides a valid 'sys_version'.")

    manifest_data = {
        "totalsize": app_1_size + avpkg_size,
        "create_date": current_time,
        "manifest_version": "1.0.3",
        "variant": {"internal_build_id": sys_version},
        "upgrade_type": OTA_CONFIG["platform"]["upgrade_type"],
        "enableclone": OTA_CONFIG["platform"]["enableclone"],
        "enablerollback": OTA_CONFIG["platform"]["enablerollback"],
        "otaAutoReset": OTA_CONFIG["customer"]["otaAutoReset"]
    }

    manifest_path = os.path.join(output_dir, "manifest.json")
    with open(manifest_path, 'w') as f:
        json.dump(manifest_data, f, indent=4)
    print(f"{manifest_path} generated")



def create_update_zip_for_dir(output_dir):
    files = ["app_1", "vehiclepkg", "manifest.json"]
    for f in files:
        if not os.path.exists(os.path.join(output_dir, f)):
            raise FileNotFoundError(f"Missing {f} in {output_dir}")

    update_zip = os.path.join(output_dir, "update.zip")
    with zipfile.ZipFile(update_zip, 'w', zipfile.ZIP_DEFLATED) as zf:
        for f in files:
            zf.write(os.path.join(output_dir, f), f)

    # Clean inner files (keep only update.zip)
    for f in files:
        os.remove(os.path.join(output_dir, f))
    print(f"{update_zip} generated")


def create_signature_for_dir(output_dir):
    update_zip = os.path.join(output_dir, "update.zip")
    if not os.path.exists(update_zip):
        raise FileNotFoundError(f"update.zip not found in {output_dir}")

    script_dir = os.path.dirname(os.path.abspath(__file__))
    key_dir = os.path.join(script_dir, "keys")
    private_key_file = os.path.join(key_dir, "private_key.pem")
    public_key_file = os.path.join(key_dir, "public_key.pem")

    if not os.path.exists(private_key_file) or not os.path.exists(public_key_file):
        print(f"No RSA keys in {key_dir}, skip signing.")
        return

    private_key = load_private_key(private_key_file)
    public_key = load_public_key(public_key_file)
    hash_val = calculate_sha256(update_zip)
    signature = sign_data(private_key, hash_val)
    verify_signature(public_key, hash_val, signature, output_dir)

def create_bosch_ota_package(out_dir, use_signed_zip):
    
    create_app_1_package(out_dir, use_signed_zip)
    create_vehiclepkg_for_dir(out_dir)
    create_manifest_for_dir(out_dir)
    create_update_zip_for_dir(out_dir)
    create_signature_for_dir(out_dir)
    if use_signed_zip:
        print(f"Signed Bosch OTA packages generate in {out_dir}")
    else:
        print(f"Unsigned Bosch OTA packages generate in {out_dir}")


# =================== MAIN ===================
if __name__ == "__main__":
    try:
        # Create a custom help formatter to completely rewrite help output```
        class CustomHelpFormatter(argparse.HelpFormatter):
            def format_help(self):
                help_text = """
========================================================================
                Bosch OTA Package Generation Tool - User Guide
========================================================================

Function Description:
    Generate Bosch OTA packages, supporting both signed and unsigned versions.
    The script will automatically detect specific files in the designated directory 
    And generate corresponding OTA packages.

Basic grammar:
    python mk_bosch_otapkg.py -d <base directory path>
    Note: <base directory path> must include the img_packages folder and ota_hr_packages folder for package creation

Mandatory parameters:
    -d, --directory  
    
=========================== Usage Example ================================
Usage Example:
    1. Use absolute or relative paths:
       python mk_bosch_otapkg.py -d /home/user/ota_pack_out
       python mk_bosch_otapkg.py --directory ./ota_pack_out

    2. Get Help:
       python mk_bosch_otapkg.py -h
       python mk_bosch_otapkg.py --help

================== Bosch OTA package generation logic ====================
:
    - When the following input files are detected, will generate unsigned Bosch OTA package:
        ota_hr_packages/all_in_one.zip
        ota_hr_packages/all_in_one_full.zip

    - When the following input files are detected, will generate signed Bosch OTA package:
        ota_hr_packages/all_in_one_signed.zip
        ota_hr_packages/all_in_one_signed.signature
        ota_hr_packages/all_in_one_full_signed.zip
        ota_hr_packages/all_in_one_full_signed.signature

======================= Generated directory structure ====================

    <Base directory>/
    ├── img_packages/               # Original image package (pre existing required)
    ├── ota_bosch_package/          # Generated unsigned Bosch OTA package
    ├── ota_bosch_package_signed/   # Generated signed Bosch OTA package
    └── ota_hr_packages/            # Horizon OTA package source files (pre existing required)

================================= Notes ==================================

1. Ensure that there are img_packages and ota_hr_packages folders in the base directory
2. Ensure that the ota_hr_packages folder contains the required standard named zip and signature files
3. The script will automatically create the output directory, no need to pre-create

=============================== Exit code ================================
Exit code:
0- Successful execution
1- Error occurred during execution

==========================================================================
                           End of User Guide
==========================================================================
"""
                return help_text
        
        # Using a custom help formatting tool
        parser = argparse.ArgumentParser(
            description="Script for generate Bosch OTA package",
            formatter_class=CustomHelpFormatter,
            add_help=True  # Use the default -h parameter for processing
        )
        
        parser.add_argument(
            '-d', '--directory',
            type=str,
            required=True,
            help='Basic directory path for OTA package generation (required)'
        )
        
        args = parser.parse_args()
        
        base_dir = os.path.abspath(args.directory)

        # Check if the base_dir exists
        if not os.path.exists(base_dir):
            print(f"Error: Directory does not exist - {base_dir}")
            print("Please check if the specified directory path is correct")
            sys.exit(1)

        OTA_CONFIG = load_ota_config()
        ota_bosch_package_unsigned_dir = os.path.join(base_dir, "ota_bosch_package")
        ota_bosch_package_signed_dir = os.path.join(base_dir, "ota_bosch_package_signed")
        ota_inc_bosch_package_dir = os.path.join(base_dir, "ota_inc_bosch_package")
        ota_inc_bosch_package_signed_dir = os.path.join(base_dir, "ota_inc_bosch_package_signed")

        ota_hr_packages_dir = os.path.join(base_dir, "ota_hr_packages")
        
        # Check if the ota_hr_packages_dir exists
        if not os.path.exists(ota_hr_packages_dir):
            print(f"Error: Directory ota_hr_packages does not exist - {ota_hr_packages_dir}")
            print("Please create the ota_hr_packages folder and make sure it contains standard zip & signature file name")
            print("standard name: all_in_one, all_in_one_full, all_in_one_signed, all_in_one_full_signed")
            sys.exit(1)
        
        all_in_one_dir = os.path.join(ota_hr_packages_dir, "all_in_one.zip")
        all_in_one_full_dir = os.path.join(ota_hr_packages_dir, "all_in_one_full.zip")
        all_in_one_signed_dir = os.path.join(ota_hr_packages_dir, "all_in_one_signed.zip")
        all_in_one_full_signed_dir = os.path.join(ota_hr_packages_dir, "all_in_one_full_signed.zip")
        all_in_one_inc_dir = os.path.join(ota_hr_packages_dir, "all_in_one_inc.zip")
        all_in_one_signed_inc_dir = os.path.join(ota_hr_packages_dir, "all_in_one_signed_inc.zip")
        all_in_one_full_signed_inc_dir = os.path.join(ota_hr_packages_dir, "all_in_one_full_signed_inc.zip")

        # Check if at least one required file exists
        has_unsigned = os.path.exists(all_in_one_dir) or os.path.exists(all_in_one_full_dir)
        has_signed = os.path.exists(all_in_one_signed_dir) or os.path.exists(all_in_one_full_signed_dir)
        has_inc = os.path.exists(all_in_one_inc_dir)
        has_signed_inc = os.path.exists(all_in_one_signed_inc_dir) or os.path.exists(all_in_one_full_signed_inc_dir)
        
        if not has_unsigned and not has_signed and not has_inc and not has_signed_inc:
            print(f"Error: No required zip files were found in {ota_hr_packages_dir}")
            print("Required file name:")
            print("  - all_in_one.zip (Used to generate unsigned bosch OTA package)")
            print("  - all_in_one_full.zip (Used to generate unsigned bosch OTA package)")
            print("  - all_in_one_signed.zip and all_in_one_signed.signature (Used to generate signed bosch OTA package)")
            print("  - all_in_one_full_signed.zip and all_in_one_full_signed.signature (Used to generate signed bosch OTA package)")
            print("  - all_in_one_inc.zip (Used to generate unsigned bosch inc OTA package)")
            print("  - all_in_one_signed_inc.zip and all_in_one_signed_inc.signature (Used to generate signed bosch inc OTA package)")
            print("  - all_in_one_full_signed_inc.zip and all_in_one_full_signed_inc.signature (Used to generate signed bosch inc OTA package)")
            sys.exit(0)

        if has_unsigned:
            print("==============  Start generating unsigned Bosch OTA package ==============")
            create_bosch_ota_package(ota_bosch_package_unsigned_dir, use_signed_zip=False)
            print("Done unsigned Bosch OTA package generation!")
        
        if has_signed:
            print("==============  Start generating signed Bosch OTA package  ==============")
            create_bosch_ota_package(ota_bosch_package_signed_dir, use_signed_zip=True)
            print("Done signed Bosch OTA package generation!")

        if has_inc:
            print("==============  Start generating Bosch OTA inc package  ==============")
            create_bosch_ota_package(ota_inc_bosch_package_dir, use_signed_zip=False)
            print("Done signed Bosch inc OTA package generation!")

        if has_signed_inc:
            print("==============  Start generating signed Bosch OTA inc package  ==============")
            create_bosch_ota_package(ota_inc_bosch_package_signed_dir, use_signed_zip=True)
            print("Done signed Bosch inc OTA package generation!")

        if has_unsigned or has_signed:
            print("\n=============== Bosch OTA package generation done! ===============")
            print(f"base directlory: {base_dir}")
            if has_unsigned:
                print(f"unsigned Bosch OTA package directory: {ota_bosch_package_unsigned_dir}")
            if has_signed:
                print(f"signed Bosch OTA package directory: {ota_bosch_package_signed_dir}")
        elif has_inc or has_signed_inc:
            print("\n=============== Bosch OTA inc package generation done! ===============")
            print(f"base directlory: {base_dir}")
            if has_inc:
                print(f"unsigned Bosch inc OTA package directory: {ota_inc_bosch_package_dir}")
            if has_signed_inc:
                print(f"signed Bosch inc OTA package directory: {ota_inc_bosch_package_signed_dir}")
        else:
            print("No available Horizon package files found, no any Bosch OTA package generated")

    except SystemExit:
        #Argparse calls SystemExit when displaying help or parsing errors
        #We just need to let it exit normally 
        raise
    except KeyboardInterrupt:
        print("\n\nOperation interrupted by user")
        sys.exit(1)
    except Exception as e:
        print(f"\nError: {e}", file=sys.stderr)
        print("\nPlease check:")
        print("1. Is the specified directory path correct")
        print("2. Does the directory contain the required files")
        print("3. Does the sufficient permissions available to access the directory")
        print("\nGet more help information using python3 mk_bosch_otapkg.py -h")
        exit(1)