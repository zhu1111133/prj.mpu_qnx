#!/usr/bin/env python3
import os
import sys
import argparse
import shutil
from datetime import datetime


# update_enc_signed.zip structure:
# |--update.header (4096 bytes, with CRC32 of first 4092 bytes patched in last 4 bytes)
# |--update.zip (plaintext zip)

def create_dummy_header(base_dummy_header_dir, output_dir):

    if not os.path.exists(base_dummy_header_dir):
        raise FileNotFoundError(f"dummy_update.header not found in {base_dummy_header_dir}")
    
    dummy_header_file = os.path.join(base_dummy_header_dir, "dummy_update.header")
    
    if not os.path.isfile(dummy_header_file):
        print(f"Error: File not found '{dummy_header_file}'")
        return False

    os.makedirs(output_dir, exist_ok=True)
    
    destination_file = os.path.join(output_dir, "update.header")
    
    try:
        shutil.copy2(dummy_header_file, destination_file)
        print(f"Done copy dummy header file from'{dummy_header_file}' to '{destination_file}'")

        with open(destination_file, "rb+") as f:
            header = f.read(4092)
            if len(header) != 4092:
                raise ValueError(
                    f"Invalid destination file size for CRC: expected at least 4092 bytes, got {len(header)}"
                )

            import zlib
            crc = zlib.crc32(header) & 0xFFFFFFFF
            crc_bytes = crc.to_bytes(4, byteorder="big")

            f.seek(-4, os.SEEK_END)
            f.write(crc_bytes)

        print(f"Done patch CRC32(0~4091) to last 4 bytes of '{destination_file}'")
        return True
    except Exception as e:
        print(f"Error during copy: {e}")
        return False
    
def create_dummy_secure_container(header_file, zip_file):
    """
    Create a container file based on the input header file and zip file
    The size of the header file must be strictly equal to 4096 bytes
    The output file is saved by default in the directory where header file is located
    """
    container_dir = os.path.dirname(os.path.abspath(header_file))
    output_file = os.path.join(container_dir, "update_enc_signed.zip")
    
    try:
        if not os.path.isfile(header_file):
            print(f"Error: header file not exist - {header_file}")
            return False
        
        if not os.path.isfile(zip_file):
            print(f"Error: zip file not exist - {zip_file}")
            return False
        
        with open(header_file, 'rb') as f:
            header_content = f.read()
        
        if len(header_content) != 4096:
            print(f"Error: header file size({len(header_content)}byte) must equal to 4096 bytes")
            return False
        
        with open(zip_file, 'rb') as f:
            zip_content = f.read()
        
        # Create container file
        with open(output_file, 'wb') as f:
            f.write(header_content)  # Directly write the original header content (4096 bytes)
            f.write(zip_content)    # Write into zip file

        os.remove(header_file)
        os.remove(zip_file)
        
        print(f"Successfully created the dummy security container file: {output_file}")
        
        return True
        
    except Exception as e:
        print(f"Error when creating dummy security container file: {e}")
        return False
    
def copy_input_zip_to_output(input_dir, output_dir):

    plaintext_file = os.path.join(input_dir, "update.zip")
    
    if not os.path.isfile(plaintext_file):
        print(f"Error: File not found '{plaintext_file}'")
        return False

    os.makedirs(output_dir, exist_ok=True)
    
    destination_file = os.path.join(output_dir, "update.zip")
    
    try:
        shutil.copy2(plaintext_file, destination_file)
        print(f"Done copy plaintext OTA package file from '{plaintext_file}' to '{destination_file}'")

    except Exception as e:
        print(f"Error during copy: {e}")
        return False

def create_bosch_dummy_sec_ota_container(input_dir, base_dummy_header_dir, output_dir):
    
    result = None

    copy_input_zip_to_output(input_dir, output_dir)

    create_dummy_header(base_dummy_header_dir, output_dir)
    
    ota_bosch_dummy_header = os.path.join(output_dir, "update.header")
    ota_bosch_plaintext_zip = os.path.join(output_dir, "update.zip")
    result = create_dummy_secure_container(ota_bosch_dummy_header, ota_bosch_plaintext_zip)

    if result is not True:
        print(f"Dummy-secured Bosch OTA container generation failed")
        return False
    else:
        print(f"Dummy-secured Bosch OTA container generated in {output_dir}")
        return True

# =================== MAIN ===================
if __name__ == "__main__":
    try:
        # Custom help formatter
        class CustomHelpFormatter(argparse.HelpFormatter):
            def format_help(self):
                return """
========================================================================
                Bosch OTA dummy security container Generation Tool - User Guide
========================================================================

Function Description:
    Generate Bosch OTA dummy security container, supporting both signed and unsigned versions.
    The script will automatically detect specific files in the designated directory 
    And generate corresponding OTA container.

Basic grammar:
    python mk_bosch_dummy_ota_container.py -i <plaintext ota package directory path> -dh <dummy header file path> -o <output directory path>
    Note 1: <plaintext ota package directory path> must include the plaintext ota package file(update.zip)
    Note 2: <dummy header file path> must include the dummy_update.header file and size must be 4096 bytes

Mandatory parameters:
    -i, --input    plaintext ota package directory path
    -dh, --dummy-header   dummy header file path (file must be named as dummy_update.header and size must be 4096 bytes)
    -o, --output   output directory path for generated Bosch dummy OTA container

=========================== Usage Example ================================
Usage Example:
    python mk_bosch_dummy_ota_container.py -i /home/user/ota_pack_out/ota_bosch_plaintext_packages/signed -dh /home/user/ota_pack_out/dummy_update.header -o /home/user/ota_pack_out/ota_bosch_containers/dummy_sec
    Get Help: python mk_bosch_dummy_ota_container.py -h

==========================================================================
                           End of User Guide
==========================================================================
"""
        
        parser = argparse.ArgumentParser(
            description="Script for generate Bosch OTA dummy container",
            formatter_class=CustomHelpFormatter,
            add_help=True
        )
        
        parser.add_argument('-i', '--input', type=str, required=True,
                          help='Plaintext OTA package directory path')
        
        parser.add_argument('-o', '--output', type=str, required=True,
                          help='Output directory path for generated Bosch dummy OTA container')
        
        parser.add_argument('-dh', '--dummy_header', type=str, required=True,
                          help='Dummy header file path (must be named as dummy_update.header and size must be 4096 bytes)')

        
        args = parser.parse_args()
        
        input_dir = os.path.abspath(args.input)
        output_dir = os.path.abspath(args.output)
        # base_dummy_header_dir = os.path.abspath(args.dummy_header)
        base_dummy_header_dir = None
        if hasattr(args, "dummy_header") and args.dummy_header:
            print("[INFO] Ignoring dummy header, will generate own header")

        # Validate input directory
        if not os.path.exists(input_dir):
            print(f"Error: Directory does not exist - {input_dir}")
            sys.exit(1)

        # Validate dummy header file
        if not os.path.exists(base_dummy_header_dir):
            print(f"Error: Dummy header file does not exist - {base_dummy_header_dir}")
            sys.exit(1)

        create_bosch_dummy_sec_ota_container(input_dir, base_dummy_header_dir, output_dir)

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
        print("\nGet help: python3 mk_bosch_dummy_ota_container.py -h")
        sys.exit(1)
