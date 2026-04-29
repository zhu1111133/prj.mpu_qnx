#!/usr/bin/env python3
import json
import os
import sys
import zipfile
import argparse
import shutil
from datetime import datetime

# update.zip structure:
# |--app_1
# 	|--manifest.json
# 	|--artefact_0
# 		|--clone.zip (for roll back or AB sync)
# 		|--all_in_one_full_signed.zip OR all_in_one_full.zip Or all_in_one_signed Or all_in_one.zip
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
    config_path = os.path.join(script_dir, "mk_bosch_plaintext_otapkg.json")
    if not os.path.exists(config_path):
        raise FileNotFoundError(f"OTA config file not found: {config_path}")
    with open(config_path, 'r') as f:
        return json.load(f)


def create_app_1_package(output_dir, use_unsigned_zip):
    img_packages_dir = os.path.join(base_dir, "img_packages")
    ota_hr_packages_dir = os.path.join(base_dir, "ota_hr_packages")
    # ota pkg
    all_in_one_dir = os.path.join(ota_hr_packages_dir, "all_in_one.zip")
    all_in_one_full_dir = os.path.join(ota_hr_packages_dir, "all_in_one_full.zip")
    all_in_one_signed_dir = os.path.join(ota_hr_packages_dir, "all_in_one_signed.zip")
    all_in_one_full_signed_dir = os.path.join(ota_hr_packages_dir, "all_in_one_full_signed.zip")
    # inc ota pkg
    all_in_one_inc_dir = os.path.join(ota_hr_packages_dir, "all_in_one_inc.zip")
    all_in_one_signed_inc_dir = os.path.join(ota_hr_packages_dir, "all_in_one_signed_inc.zip")
    all_in_one_full_signed_inc_dir = os.path.join(ota_hr_packages_dir, "all_in_one_full_signed_inc.zip")
    # clone pkg
    clone_dir = os.path.join(ota_hr_packages_dir, "clone.zip")

    os.makedirs(output_dir, exist_ok=True)

    # Copy j6b-gpt.json
    gpt_json_file = os.path.join(img_packages_dir, "j6b-gpt.json")
    if not os.path.exists(gpt_json_file):
        raise FileNotFoundError(f"can not find: {gpt_json_file}")
    shutil.copy(gpt_json_file, output_dir)

    # Determine filenames
    if use_unsigned_zip:
        if os.path.exists(all_in_one_dir):
            zip_filename = "all_in_one.zip"
        elif os.path.exists(all_in_one_full_dir):
            zip_filename = "all_in_one_full.zip"
        elif os.path.exists(all_in_one_inc_dir):
            zip_filename = "all_in_one_inc.zip"
        else:
            raise FileNotFoundError(f"can not find expected HR signed package!")   
    else:
        if os.path.exists(all_in_one_signed_dir):
            zip_filename = "all_in_one_signed.zip"
        elif os.path.exists(all_in_one_full_signed_dir):
            zip_filename = "all_in_one_full_signed.zip"
        elif os.path.exists(all_in_one_signed_inc_dir):
            zip_filename = "all_in_one_signed_inc.zip"
        elif os.path.exists(all_in_one_full_signed_inc_dir):
            zip_filename = "all_in_one_full_signed_inc.zip"  
        else:
            raise FileNotFoundError(f"can not find expected HR signed package!") 

    # Determine clone filenames
    if os.path.exists(clone_dir):
        clone_filename = "clone.zip"

    # Copy files
    files_to_copy = [zip_filename]
    files_to_copy.append(clone_filename)

    for filename in files_to_copy:
        src = os.path.join(ota_hr_packages_dir, filename)
        dst = os.path.join(output_dir, filename)
        if not os.path.exists(src):
            raise FileNotFoundError(f"can not find: {src}")
        shutil.copy(src, dst)

    # Generate inner manifest.json
    manifest_data = {"packages": []}

    manifest_data["packages"].append({
        "filename": clone_filename,
        "type": "package",
        "full": 1,
        "signed": 0 if use_unsigned_zip else 1
    })
    manifest_data["packages"].append({
        "filename": zip_filename,
        "type": "package",
        "full": 1,
        "signed": 0 if use_unsigned_zip else 1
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

    # Create artefact_0 (temp in bosch_plaintext_dir to avoid collision)
    artefact_0_zip = os.path.join(bosch_plaintext_dir, "artefact_0_temp")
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

    outer_manifest_path = os.path.join(bosch_plaintext_dir, "app1_outer_manifest_temp.json")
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

    temp_manifest = os.path.join(bosch_plaintext_dir, "vehicle_package_manifest_temp.json")
    with open(temp_manifest, 'w') as f:
        json.dump(vehicle_package_manifest_data, f, indent=4)

    signedcontainer = os.path.join(bosch_plaintext_dir, "signedcontainer_temp")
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


def create_bosch_ota_plaintext_package(out_dir, use_unsigned_zip):
    
    create_app_1_package(out_dir, use_unsigned_zip)
    create_vehiclepkg_for_dir(out_dir)
    create_manifest_for_dir(out_dir)
    create_update_zip_for_dir(out_dir)

    print(f"Bosch OTA plaintext package generated in {out_dir}")

# =================== MAIN ===================
if __name__ == "__main__":
    try:
        # Custom help formatter
        class CustomHelpFormatter(argparse.HelpFormatter):
            def format_help(self):
                return """
========================================================================
                Bosch OTA plaintext package Generation Tool - User Guide
========================================================================

Function Description:
    Generate Bosch OTA plaintext package, supporting both signed and unsigned versions.
    The script will automatically detect specific files in the designated directory 
    And generate corresponding Bosch OTA plaintext package.

Basic grammar:
    python mk_bosch_plaintext_otapkg.py -d <base directory path>
    Note: <base directory path> must include the img_packages folder and ota_hr_packages folder for package creation

Mandatory parameters:
    -d, --directory    Base directory path

=========================== Usage Example ================================
Usage Example:
    python mk_bosch_plaintext_otapkg.py -d /home/user/ota_pack_out
    python mk_bosch_plaintext_otapkg.py --directory ./ota_pack_out

    Get Help: python mk_bosch_plaintext_otapkg.py -h

==========================================================================
                           End of User Guide
==========================================================================
"""
        
        parser = argparse.ArgumentParser(
            description="Script for generate Bosch OTA plaintext package",
            formatter_class=CustomHelpFormatter,
            add_help=True
        )
        
        parser.add_argument('-d', '--directory', type=str, required=True,
                          help='Basic directory path for OTA package generation')
        
        args = parser.parse_args()
        
        base_dir = os.path.abspath(args.directory)

        # Validate base directory
        if not os.path.exists(base_dir):
            print(f"Error: Directory does not exist - {base_dir}")
            sys.exit(1)

        # Define paths
        hr_dir = os.path.join(base_dir, "ota_hr_packages")
        bosch_plaintext_dir = os.path.join(base_dir, "ota_bosch_plaintext_packages")

        output_dirs = {
            'bosch_unsigned': os.path.join(bosch_plaintext_dir, "unsigned"),
            'bosch_signed': os.path.join(bosch_plaintext_dir, "signed"),
            'bosch_unsigned_inc': os.path.join(bosch_plaintext_dir, "unsigned_inc"),
            'bosch_signed_inc': os.path.join(bosch_plaintext_dir, "signed_inc"),
        }

        # Check HR packages directory
        if not os.path.exists(hr_dir):
            print(f"Error: Directory ota_hr_packages does not exist - {hr_dir}")
            sys.exit(1)

        # Define required files
        required_files = {
            'unsigned': ['all_in_one.zip', 'all_in_one_full.zip'],
            'signed': ['all_in_one_signed.zip', 'all_in_one_full_signed.zip'],
            'unsigned_inc': ['all_in_one_inc.zip'],
            'signed_inc': ['all_in_one_signed_inc.zip', 'all_in_one_full_signed_inc.zip'],
            'clone': ['clone.zip'],
        }

        # Check file existence
        hr_files_exist = {}
        for key, filenames in required_files.items():
            hr_files_exist[key] = any(os.path.exists(os.path.join(hr_dir, f)) for f in filenames)

        # Validate required files
        if not hr_files_exist['clone']:
            print(f"Error: No clone.zip found in {hr_dir}")
            sys.exit(1)

        if not any(hr_files_exist[k] for k in ['unsigned', 'signed', 'unsigned_inc', 'signed_inc']):
            print(f"Error: No required zip files found in {hr_dir}")
            print("Required: all_in_one*.zip files")
            sys.exit(1)

        OTA_CONFIG = load_ota_config()

        # Define generation rules: (has_file, output_dir, message)
        generation_rules = [
            # Normal packages
            (hr_files_exist['unsigned'], output_dirs['bosch_unsigned'], "unsigned Bosch plaintext package"),
            (hr_files_exist['signed'], output_dirs['bosch_signed'], "signed Bosch plaintext package"),
            # Incremental packages
            (hr_files_exist['unsigned_inc'], output_dirs['bosch_unsigned_inc'], "unsigned Bosch incremental plaintext package"),
            (hr_files_exist['signed_inc'], output_dirs['bosch_signed_inc'], "signed Bosch incremental plaintext package"),
        ]

        generated = []
        for has_file, out_dir, msg in generation_rules:
            if has_file:
                print(f"\n{'=' * 10} Start generating {msg} {'=' * 10}")
                unsigned_zip_exist = 'unsigned' in msg
                create_bosch_ota_plaintext_package(out_dir, use_unsigned_zip=unsigned_zip_exist)
                print(f"Exit {msg} generation!")
                generated.append((out_dir, msg))

        # Print summary
        if generated:
            print(f"\n{'=' * 10} Generation Complete {'=' * 10}")
            print(f"Base directory: {base_dir}")
            for out_dir, msg in generated:
                print(f"{msg} directory: {out_dir}")
        else:
            print("No packages generated - no matching files found!")

    except SystemExit:
        raise
    except KeyboardInterrupt:
        print("\n\nOperation interrupted by user")
        sys.exit(1)
    except Exception as e:
        print(f"\nError: {e}", file=sys.stderr)
        print("\nPlease check:")
        print("1. Is the specified directory path correct")
        print("2. Does the directory contain the required files")
        print("3. Do you have sufficient permissions")
        print("\nGet help: python3 mk_bosch_plaintext_otapkg.py -h")
        sys.exit(1)