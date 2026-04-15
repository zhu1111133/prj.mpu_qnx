#!/usr/bin/env python3
import os
import sys
import argparse
import hashlib
from datetime import datetime

from cryptography.hazmat.primitives.asymmetric import rsa, padding, ec
from cryptography.hazmat.primitives import serialization, hashes
from cryptography.exceptions import InvalidSignature


#Default global variables for KMS wrapper - will be updated during runtime init via -w/--wrapper-dir
WRAPPER_DIR = os.path.abspath(os.path.join(os.path.dirname(__file__), '../../../../system/security/kms/script'))
KMS_AVAILABLE = False
encrypt_update_zip = None
get_ota_signing = None
SigKey_use_case_id = None
#End of global variables

# Update WRAPPER_DIR value during runtime init via -w/--wrapper-dir
def init_kms_modules(wrapper_dir, project=None):
    global WRAPPER_DIR, KMS_AVAILABLE, encrypt_update_zip, get_ota_signing, SigKey_use_case_id

    WRAPPER_DIR = os.path.abspath(wrapper_dir)
    if WRAPPER_DIR not in sys.path:
        sys.path.insert(0, WRAPPER_DIR)

    # Set KMS_KEY_CFG_PATH based on project/OEM name so encryption and signing
    # use the correct customer key config before importing KMS modules.
    # Also set OEM and RB_CUSTOMER_NAME so that module-level auto-detection in
    # kms_sign_mcu.py (reads OEM) and kms_keyderive_mcu.py (reads RB_CUSTOMER_NAME)
    # do not overwrite KMS_KEY_CFG_PATH with the wrong (default) customer at import time.
    if project:
        os.environ["OEM"] = project
        os.environ["RB_CUSTOMER_NAME"] = project
        try:
            from env_bootstrap import set_kms_config_for_customer
            set_kms_config_for_customer(project)
            print(f"[INFO] KMS config set for project: {project}")
            print(f"[INFO] KMS_KEY_CFG_PATH = {os.environ.get('KMS_KEY_CFG_PATH')}")
        except Exception as e:
            print(f"[WARNING] Could not set KMS config for project '{project}': {e}")
            print("[INFO] Falling back to KMS_KEY_CFG_PATH environment variable")

    try:
        from wrapper.encrypt_update_zip import encrypt_update_zip
        from wrapper.kms_ota_wrapper import get_ota_signing
        from kms_sign_mcu import SigKey_use_case_id
        KMS_AVAILABLE = True
    except ImportError as e:
        print(f"[WARNING] KMS modules not available: {e}")
        print(f"[DEBUG] sys.path: {sys.path}")
        print(f"[DEBUG] WRAPPER_DIR: {WRAPPER_DIR}")
        print("[INFO] Falling back to local key signing")
        KMS_AVAILABLE = False
        encrypt_update_zip = None
        get_ota_signing = None


# update_enc_signed.zip structure:
# |--update.header (4096 bytes, with CRC32 of first 4092 bytes patched in last 4 bytes)
# |--update_encrypted.zip (AES-CTR encrypted update.zip, encrypted with KMS key, must be exactly the same as the file used for signature generation)


def print_active_kms_keys():
    """Print the signing and encryption key info from the active KMS key config file."""
    import configparser
    cfg_path = os.environ.get("KMS_KEY_CFG_PATH")
    if not cfg_path or not os.path.exists(cfg_path):
        print(f"[KEY INFO] KMS_KEY_CFG_PATH not set or not found: {cfg_path}")
        return
    config = configparser.ConfigParser()
    config.read(cfg_path)
    print(f"[KEY INFO] Active KMS key config : {cfg_path}")
    # Signing key
    if "ota_sign_keyinfo" in config:
        sign_key = config["ota_sign_keyinfo"].get("ota_container_sign", "<not found>")
        print(f"[KEY INFO] Signing  key ID        : ota_container_sign = {sign_key}  (from [ota_sign_keyinfo])")
    else:
        print("[KEY INFO] [ota_sign_keyinfo] section not found in config")
    # Encryption key
    if "ota_container_encrypt_keyinfo" in config:
        enc = config["ota_container_encrypt_keyinfo"]
        print(f"[KEY INFO] Encryption kms_service : {enc.get('kms_service', '<not found>')}")
        print(f"[KEY INFO] Encryption slot_name   : {enc.get('slot_name', '<not found>')}  (from [ota_container_encrypt_keyinfo])")
        print(f"[KEY INFO] Encryption context     : {enc.get('context', '<not found>')}")
    else:
        print("[KEY INFO] [ota_container_encrypt_keyinfo] section not found in config")


def calculate_sha256(file_path):
    sha256_hash = hashlib.sha256()
    with open(file_path, "rb") as f:
        for byte_block in iter(lambda: f.read(4096), b""):
            sha256_hash.update(byte_block)
    return sha256_hash.hexdigest()

def create_encryption_for_dir(output_dir):
    """Encrypt update.zip in output_dir using AES-CTR and write update_encrypted.zip"""
    update_zip = os.path.join(output_dir, "update.zip")
    update_encrypted_zip = get_update_encrypted_zip_path(output_dir)
    if KMS_AVAILABLE and encrypt_update_zip is not None:
        try:
            # Run encryption ONCE and cache result.
            # AES-CTR uses a random IV each call, so re-calling would produce a different
            # ciphertext/file, causing a hash mismatch between signing and verification.
            encrypted_data, iv = encrypt_update_zip(update_zip, update_encrypted_zip)
            print(f"[INFO] Encrypted OTA zip written to: {update_encrypted_zip}")
            # Return cached lambda - same (encrypted_data, iv) every call, no re-encryption
            def cached_encrypt_func(_ed=encrypted_data, _iv=iv):
                return (_ed, _iv)
            return cached_encrypt_func
        except Exception as e:
            print(f"[ERROR] AES-CTR encryption failed: {e}")
            import traceback
            traceback.print_exc()
            # Fallback to dummy function
    # Fallback: return dummy function that raises clear error
    def dummy_encrypt_update_zip_func(*args, **kwargs):
        raise RuntimeError("KMS encryption is not available in this environment.")
    return dummy_encrypt_update_zip_func


def create_signature_for_dir(output_dir):
    #print_active_kms_keys() # For debug purpose only
    if not KMS_AVAILABLE or encrypt_update_zip is None or get_ota_signing is None:
        print("[ERROR] KMS modules are not available. Encryption and signing cannot proceed.")
        print("[INFO] Skipping OTA container signing and encryption. No update_encrypted.zip will be created.")
        return
    update_encrypted_zip = get_update_encrypted_zip_path(output_dir)
    # Calculate hash of update.zip (not update_encrypted.zip!)
    update_zip = os.path.join(output_dir, "update.zip")
    update_zip_hash_hex = calculate_sha256(update_zip)
    update_zip_hash = bytes.fromhex(update_zip_hash_hex)
    print(f"SHA256 hash of update.zip: {update_zip_hash_hex}")
    if len(update_zip_hash) != 32:
        raise ValueError("SHA256 hash of update.zip must be 32 bytes")
    # Prepare encryption callback for IV and encrypted data
    # Encrypt the update.zip
    encryption_status = False
    signing_status = False
    try:
        # Encryption runs exactly once inside create_encryption_for_dir.
        # The returned function is cached - calling it again returns the same
        # (encrypted_data, iv) without re-encrypting (no new random IV).
        encrypt_update_zip_func = create_encryption_for_dir(output_dir)
        encryption_status = True
        print(f"[INFO] Encryption succeeded for update.zip")
    except Exception as e:
        print(f"[ERROR] Encryption setup failed: {e}")
        encryption_status = False

    if not encryption_status:
        print("[INFO] Skipping signing due to encryption failure.")
        signing_status = False
        print(f"[STATUS] Encryption: {'Success' if encryption_status else 'Failed'}, Signing: {'Success' if signing_status else 'Skipped'}")
        return

    # Calculate the hash of encrypted update.zip
    update_encrypted_zip = get_update_encrypted_zip_path(output_dir)
    encrypt_update_zip_hash_hex = calculate_sha256(update_encrypted_zip)
    encrypt_update_zip_hash = bytes.fromhex(encrypt_update_zip_hash_hex)
    print(f"SHA256 hash of update_encrypted.zip: {encrypt_update_zip_hash_hex}")
    output_header_path = os.path.join(output_dir, "update.header")
    # Sign the hash of encrypted update.zip
    # Use string fallback if enum is missing or KMS is not available
    OTA_SIGN_KEY_STR = "ota_container_sign"
    if not KMS_AVAILABLE:
        key_use_case_id = OTA_SIGN_KEY_STR
    else:
        # Always pass Enum to KMS logic
        try:
            key_use_case_id = SigKey_use_case_id.PATITION_OTA_SIGN_KEY
        except AttributeError:
            key_use_case_id = SigKey_use_case_id(OTA_SIGN_KEY_STR)

    try:
        get_ota_signing(
            data=encrypt_update_zip_hash,
            key_use_case_id=key_use_case_id,
            mechanism="ECDSA",
            output_path=output_header_path,
            update_zip_hash=update_zip_hash,
            encrypt_update_zip_func=encrypt_update_zip_func
        )
        signing_status = True
        print(f"[INFO] update.header generated at {output_header_path}")
    except Exception as e:
        print(f"[ERROR] Signing failed: {e}")
        signing_status = False

    print(f"[STATUS] Encryption: {'Success' if encryption_status else 'Failed'}, Signing: {'Success' if signing_status else 'Failed'}")
def get_update_encrypted_zip_path(output_dir):
    return os.path.join(output_dir, "update_encrypted.zip")


    # # Check if KMS signing is enabled via environment variable
    # use_kms = os.getenv("PART_BUILD_WITH_KMS_KEYS", "n").lower() in ["y", "yes", "1", "true"]
    
    # # KMS signing is mandatory when PART_BUILD_WITH_KMS_KEYS is enabled
    # if use_kms:
    #     if not KMS_AVAILABLE:
    #         raise RuntimeError(
    #             "[ERROR] KMS signing is enabled (PART_BUILD_WITH_KMS_KEYS=y) but KMS modules are not available.\n"
    #             "Please ensure KMS dependencies are installed and accessible."
    #         )
        
    #     print("[INFO] Using KMS for OTA container signing")
    #     try:
    #         # Calculate SHA256 hash of update_encrypted.zip
    #         hash_val = calculate_sha256(update_encrypted_zip)
            
    #         # Use KMS OTA signing - directly write to output directory
    #         output_signature_path = os.path.join(output_dir, "update.ecdsa")
    #         get_ota_signing(
    #             data=hash_val,
    #             key_use_case_id=SigKey_use_case_id.OTA_SIGN_KEY,
    #             mechanism="ECDSA",
    #             output_path=output_signature_path
    #         )
    #         print(f"[INFO] KMS signature generated at {output_signature_path}")
    #     except Exception as e:
    #         print(f"[ERROR] KMS signing failed: {e}")
    #         raise
    # else:
    #     # When KMS is disabled, signing is not allowed
    #     raise RuntimeError(
    #         "[ERROR] OTA container signing requires KMS (PART_BUILD_WITH_KMS_KEYS=y).\n"
    #         "Please enable KMS by setting PART_BUILD_WITH_KMS_KEYS=y environment variable."
    #     )

def create_signed_container(out_dir):
    """
    Create a update_enc_signed.zip file based on the input update.header file and update_encrypted.zip file
    The size of the header file must be strictly equal to 4096 bytes
    The output update_enc_signed.zip file is saved by default in the out_dir directory
    """
    update_header_file = os.path.join(out_dir, "update.header")
    update_encrypted_zip_file = os.path.join(out_dir, "update_encrypted.zip")
    update_enc_signed_file = os.path.join(out_dir, "update_enc_signed.zip")
   
    try:
        if not os.path.isfile(update_header_file):
            print(f"Error: header file not exist - {update_header_file}")
            return False
       
        if not os.path.isfile(update_encrypted_zip_file):
            print(f"Error: zip file not exist - {update_encrypted_zip_file}")
            return False
       
        with open(update_header_file, 'rb') as f:
            header_content = f.read()
       
        if len(header_content) != 4096:
            print(f"Error: header file size({len(header_content)}byte) must equal to 4096 bytes")
            return False
       
        with open(update_encrypted_zip_file, 'rb') as f:
            zip_content = f.read()
       
        # Create container file
        with open(update_enc_signed_file, 'wb') as f:
            f.write(header_content)  # Directly write the original header content (4096 bytes)
            f.write(zip_content)    # Write into zip file
 
        os.remove(update_header_file)
        os.remove(update_encrypted_zip_file)
       
        print(f"Successfully created the container file: {update_enc_signed_file}")
       
        return True
       
    except Exception as e:
        print(f"Error when creating container file: {e}")
        return False
 
def create_bosch_signed_ota_container(out_dir):
    
    create_signature_for_dir(out_dir)
    create_signed_container(out_dir)


# =================== MAIN ===================
if __name__ == "__main__":
    try:
        class CustomHelpFormatter(argparse.HelpFormatter):
            def format_help(self):
                help_text = """
========================================================================
                Bosch Secure OTA container Generation Tool - User Guide
========================================================================

Function Description:
    Generate Bosch OTA secure containers, using KMS to generate signatures and encrypt the plaintext container based on the input file,
    and generate corresponding OTA secure containers.

Basic grammar:
    python mk_bosch_secure_ota_container.py -d <base directory path> -w <kms wrapper absolute path> -p <project/OEM>
    Note: <base directory path> must include the plaintext OTA package name with update.zip file, for example: /home/user/ota_pack_out/signed

Mandatory parameters:
    -d, --directory
    -w, --wrapper_dir
    -p, --project

=========================== Usage Example ================================
Usage Example:
    1. Use absolute or relative paths:
    python mk_bosch_secure_ota_container.py -d /home/user/ota_pack_out/signed -w /home/user/ws/system/security/kms/script -p ppj_fvg4
    python mk_bosch_secure_ota_container.py --directory ./ota_pack_out/signed --wrapper_dir /home/user/ws/system/security/kms/script --project cpj_byd

    2. Get Help:
       python mk_bosch_secure_ota_container.py -h
       python mk_bosch_secure_ota_container.py --help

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
            description="Script for generate Bosch OTA secure container",
            formatter_class=CustomHelpFormatter,
            add_help=True  # Use the default -h parameter for processing
        )
        
        parser.add_argument(
            '-d', '--directory',
            type=str,
            required=True,
            help='Basic directory path for OTA secure container generation (required)'
        )

        parser.add_argument(
            '-w', '--wrapper_dir',
            type=str,
            required=True,
            help='KMS wrapper directory path, e.g. /home/user/ws/system/security/kms/script (required)'
        )

        parser.add_argument(
            '-p', '--project',
            type=str,
            required=True,
            help='project/ OEM name used to select the KMS key config, e.g. ppj_fvg4 or cpj_byd (required)'
        )

        args = parser.parse_args()

        init_kms_modules(args.wrapper_dir, args.project)
        
        ota_bosch_plaintext_package = os.path.abspath(args.directory)

        # Check if the ota_bosch_plaintext_package exists
        if not os.path.exists(ota_bosch_plaintext_package):
            print(f"Error: Directory does not exist - {ota_bosch_plaintext_package}")
            print("Please check if the specified directory path is correct")
            sys.exit(1)

        
        print("==============  Start generating Bosch OTA Secured Container ==============")
        create_bosch_signed_ota_container(ota_bosch_plaintext_package)
        print("Done Bosch OTA secure container generation!")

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
        print("\nGet more help information using python3 mk_bosch_secure_ota_container -h")
        sys.exit(1)