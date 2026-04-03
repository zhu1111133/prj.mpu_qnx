#!/bin/bash
OTAPKG_TYPE="full"
WAS_O_PROVIDED=false

show_help() {
    cat << EOF
Usage: bash ota_bosch_pack.sh [OPTIONS]

DESCRIPTION:
    OTA package build script for generating HR packages, Bosch plaintext OTA packages and Bosch secure OTA packages. 
    This script is designed to be executed in the img_packages/ota_tools/ota_bosch_pack_tool directory.

Environment: 
    LINUX is recommended

Prerequisites:
    1. Download the img_packages as input
    2. Create a temp work folder (example: test)
    3. Put the downloaded img_packages folder under this path: test/
    4. cd to the path: test/img_packages/ota_tools/ota_bosch_pack_tool
    5. Then start to execute the ota_bosch_pack.sh script with below options

OPTIONS:
    -O OTAPKG_TYPE    Specify the HR OTA Package types to be generated.
                      Optional value: full, full_signed, sys, sys_signed, asw, bsw, asw_bsw, dataset, mcu, mcu_signed
    -S SEC_TYPE       Specify the Bosch OTA Container Security types to be generated.
                      Optional value: true, false, dummy
    -K KEY_MODE       Specify the key mode for encryption and signing (only used when -S true).
                      Optional value: kms, local (default: kms)
    -A AES_KEY_FILE   Path to AES-256 key file (required when -K local)
                      Key format: 32 bytes raw binary or 64 hex characters
    -E ECDSA_KEY_FILE Path to ECDSA SECP256R1 private key file (required when -K local)
                      Key format: PEM or DER format
    -h, --help        Display this help message and exit

EXAMPLES:
    # Non-secure container (no encryption/signing)
    bash ota_bosch_pack.sh -O full -S false

    # Secure container with KMS (default, requires KMS setup)
    bash ota_bosch_pack.sh -O full_signed -S true
    bash ota_bosch_pack.sh -O full_signed -S true -K kms

    # Secure container with local keys (no KMS required)
    bash ota_bosch_pack.sh -O full_signed -S true -K local -A /path/to/aes256.key -E /path/to/ecdsa_p256.pem
    bash ota_bosch_pack.sh -O sys_signed -S true -K local -A ./keys/aes.key -E ./keys/ecdsa.pem

    # Dummy secure container (for testing, no real encryption)
    bash ota_bosch_pack.sh -O full_signed -S dummy

 Table of Parameter Combination:
    # +----------------+-----------------------------+------------------+
    # | -O param value | -S param value              | -K param value   |
    # +----------------+-----------------------------+------------------+
    # | full           | false                       | N/A              |
    # | full_signed    | true, dummy                 | kms, local       |
    # | sys            | false                       | N/A              |
    # | sys_signed     | true, dummy                 | kms, local       |
    # | asw            | true, false, dummy          | kms, local       |
    # | bsw            | true, false, dummy          | kms, local       |
    # | asw_bsw        | true, false, dummy          | kms, local       |
    # | dataset        | true, false, dummy          | kms, local       |
    # | mcu            | false                       | N/A              |
    # | mcu_signed     | true, dummy                 | kms, local       |
    # +----------------+-----------------------------+------------------+

Generate Local Keys (for testing):
    # Generate ECDSA P-256 private key
    openssl ecparam -name prime256v1 -genkey -noout -out ecdsa_p256.pem
    
    # Generate AES-256 key (32 bytes)
    openssl rand -out aes256.key 32

Trouble shooting:
    1. ImportError: No module named 'zstandard' -> Try to install the missing module by command like 'pip install zstandard'
    2. ImportError: No module named 'progressbar' -> Try to install the missing module by command like 'pip install progressbar'
    3. ImportError: No module named 'fastecdsa' -> Try to install the missing module by command like 'pip install fastecdsa'
    4. ImportError: No module named 'cryptography' -> Try to install the missing module by command like 'pip install cryptography'
    
EOF
    exit 1
}
show_usage_and_exit() {
    echo "==========================================================" >&2
    echo "Correct format: $0 -O OTAPKG_TYPE -S SEC_TYPE [-K KEY_MODE] [-A AES_KEY] [-E ECDSA_KEY]" >&2
    echo "" >&2
    echo "Options:" >&2
    echo "  -O OTAPKG_TYPE    Specify OTA package type (full, full_signed, sys, sys_signed, asw, bsw, asw_bsw, dataset, mcu, mcu_signed)" >&2
    echo "  -S SEC_TYPE       Specify Secure container type (true, false, dummy)" >&2
    echo "  -K KEY_MODE       Specify key mode: kms or local (default: kms, only for -S true)" >&2
    echo "  -A AES_KEY        Path to AES-256 key file (required for -K local)" >&2
    echo "  -E ECDSA_KEY      Path to ECDSA private key file (required for -K local)" >&2
    echo "" >&2
    echo "Examples:" >&2
    echo "  $0 -O full -S false                                          # Non-secure" >&2
    echo "  $0 -O full_signed -S true                                    # Secure with KMS" >&2
    echo "  $0 -O full_signed -S true -K local -A aes.key -E ecdsa.pem   # Secure with local keys" >&2
    echo "  $0 -O full_signed -S dummy                                   # Dummy secure" >&2
    echo "" >&2
    exit 0
}

WAS_O_PROVIDED=false
WAS_S_PROVIDED=false
OTAPKG_TYPE=""
SEC_TYPE=""
KEY_MODE="kms"
AES_KEY_FILE=""
ECDSA_KEY_FILE=""

while getopts "O:S:K:A:E:h-:" opt; do
    case $opt in
        O)
            OTAPKG_TYPE="$OPTARG"
            WAS_O_PROVIDED=true
            ;;
        S)
            SEC_TYPE="$OPTARG"
            WAS_S_PROVIDED=true
            ;;
        K)
            KEY_MODE="$OPTARG"
            ;;
        A)
            AES_KEY_FILE="$OPTARG"
            ;;
        E)
            ECDSA_KEY_FILE="$OPTARG"
            ;;
        h)
            show_help
            ;;
        -)
            case "${OPTARG}" in
                help)
                    show_help
                    exit 0
                    ;;
                *)
                    echo "ERROR: Unknown option --${OPTARG}" >&2
                    show_usage_and_exit
                    ;;
            esac
            ;;
        \?)
            echo "ERROR: Unknown option -$OPTARG" >&2
            show_usage_and_exit
            ;;
        :)
            echo "ERROR: Option -$OPTARG requires an argument" >&2
            show_usage_and_exit
            ;;
    esac
done

shift $((OPTIND-1))
if [ $# -gt 0 ]; then
    echo "ERROR: Unexpected arguments: $@" >&2
    show_usage_and_exit
fi

if [ "$WAS_O_PROVIDED" = false ]; then
    echo "ERROR: -O option is required" >&2
    show_usage_and_exit
fi

if [ "$WAS_S_PROVIDED" = false ]; then
    echo "ERROR: -S option is required" >&2
    show_usage_and_exit
fi

validate_otapkg_type() {
    case "$OTAPKG_TYPE" in
        full|full_signed|sys|sys_signed|asw|bsw|asw_bsw|dataset|mcu|mcu_signed)
            echo "Building OTA package with option: $OTAPKG_TYPE"
            ;;
        *)
            echo "Error: Invalid OTAPKG TYPE value '$OTAPKG_TYPE'" >&2
            echo "Valid values are: full, full_signed, sys, sys_signed, asw, bsw, asw_bsw, dataset, mcu, mcu_signed" >&2
            exit 1
            ;;
    esac
}

validate_sec_type() {
    case "$SEC_TYPE" in
        true|false|dummy)
            echo "Security Container type: $SEC_TYPE"
            ;;
        *)
            echo "Error: Invalid -S value '$SEC_TYPE'" >&2
            echo "Valid values are: true, false, dummy" >&2
            exit 1
            ;;
    esac
}

validate_key_mode() {
    case "$KEY_MODE" in
        kms|local)
            echo "Key mode: $KEY_MODE"
            ;;
        *)
            echo "Error: Invalid -K value '$KEY_MODE'" >&2
            echo "Valid values are: kms, local" >&2
            exit 1
            ;;
    esac
    
    # If local key mode is selected, validate key files
    if [[ "$KEY_MODE" == "local" ]] && [[ "$SEC_TYPE" == "true" ]]; then
        if [[ -z "$AES_KEY_FILE" ]]; then
            echo "Error: -A (AES key file) is required when using local key mode (-K local)" >&2
            exit 1
        fi
        if [[ -z "$ECDSA_KEY_FILE" ]]; then
            echo "Error: -E (ECDSA key file) is required when using local key mode (-K local)" >&2
            exit 1
        fi
        if [[ ! -f "$AES_KEY_FILE" ]]; then
            echo "Error: AES key file not found: $AES_KEY_FILE" >&2
            exit 1
        fi
        if [[ ! -f "$ECDSA_KEY_FILE" ]]; then
            echo "Error: ECDSA key file not found: $ECDSA_KEY_FILE" >&2
            exit 1
        fi
        # Convert to absolute path
        AES_KEY_FILE=$(realpath "$AES_KEY_FILE")
        ECDSA_KEY_FILE=$(realpath "$ECDSA_KEY_FILE")
        echo "AES key file: $AES_KEY_FILE"
        echo "ECDSA key file: $ECDSA_KEY_FILE"
    fi
}

validate_option_combination() {
     case "$OTAPKG_TYPE" in
        full_signed|sys_signed|mcu_signed)
            if [[ "$SEC_TYPE" == "false" ]]; then
                echo "Error: Invalid combination: OTAPKG_TYPE '$OTAPKG_TYPE' cannot be combined with SEC_TYPE 'false'" >&2
                echo "OTAPKG_TYPE with _signed can only be combined with SEC_TYPE 'true' or 'dummy'" >&2
                exit 1
            fi
        ;;
    esac
    case "$OTAPKG_TYPE" in
        full|sys|mcu)
            if [[ "$SEC_TYPE" != "false" ]]; then
                echo "Error: Invalid combination: OTAPKG_TYPE '$OTAPKG_TYPE' cannot be combined with SEC_TYPE 'true' or 'dummy'" >&2
                echo "OTAPKG_TYPE without _signed can only be combined with SEC_TYPE 'false'" >&2
                exit 1
            fi
        ;;
    esac
}

validate_otapkg_type
validate_sec_type
validate_key_mode
validate_option_combination

##Get the script directory and set the root directory
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)"
SRC_IMG_PACKAGES_DIR="$ROOT_DIR/img_packages"
OTA_PACK_OUT_DIR="$ROOT_DIR/ota_pack_out"
WORK_IMG_PACKAGES_DIR="$OTA_PACK_OUT_DIR/img_packages"
WORK_OTA_PACK_TOOL_DIR="$OTA_PACK_OUT_DIR/ota_tools/ota_pack_tool.sh"
WORK_OTA_BOSCH_PACK_TOOL_DIR="$OTA_PACK_OUT_DIR/ota_tools/ota_bosch_pack_tool"
WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR="$OTA_PACK_OUT_DIR/ota_bosch_plaintext_packages"
WORK_OTA_BOSCH_CONTAINER_DIR="$OTA_PACK_OUT_DIR/ota_bosch_containers"
export OTA_COMPRESS_TYPE=zip

echo "══════════════════════════════════════════════════════════════════"
echo "                        Setting Variables"
echo "══════════════════════════════════════════════════════════════════"
echo "Set ROOT_DIR: $ROOT_DIR"
echo "Set SRC_IMG_PACKAGES_DIR: $SRC_IMG_PACKAGES_DIR"
echo "Set OTA_PACK_OUT_DIR: $OTA_PACK_OUT_DIR"
echo "Set WORK_IMG_PACKAGES_DIR: $WORK_IMG_PACKAGES_DIR"
echo "Set WORK_OTA_PACK_TOOL_DIR: $WORK_OTA_PACK_TOOL_DIR"
echo "Set WORK_OTA_BOSCH_PACK_TOOL_DIR: $WORK_OTA_BOSCH_PACK_TOOL_DIR"
echo "Set WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR: $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR"
echo "Set WORK_OTA_BOSCH_CONTAINER_DIR: $WORK_OTA_BOSCH_CONTAINER_DIR"
echo "Set OTA_COMPRESS_TYPE: $OTA_COMPRESS_TYPE"


echo "══════════════════════════════════════════════════════════════════"
echo "                        Pre-processing"
echo "══════════════════════════════════════════════════════════════════"

echo "Step 1: Check if $OTA_PACK_OUT_DIR folder exist"
if [ -d "$OTA_PACK_OUT_DIR" ]; then
    echo "ota_pack_out folder exist, cleaning..."
    rm -rf "$OTA_PACK_OUT_DIR"/*
else 
    echo "ota_pack_out folder not exist, creating..."
    mkdir $OTA_PACK_OUT_DIR
fi


echo "Step 2: Copy img_packages from source to ota_pack_out directory..."
cp -r "$SRC_IMG_PACKAGES_DIR" "$OTA_PACK_OUT_DIR"


echo "Step 3: Copy ota_tools from source to ota_pack_out directory"
cp -r "$SRC_IMG_PACKAGES_DIR/ota_tools" "$OTA_PACK_OUT_DIR"

echo "Step 4: Grant access to ota_tools folder"
chmod -R 777 $OTA_PACK_OUT_DIR/ota_tools


echo "Step 5: Check if ab_sync flag needs change to true"
if [[ "$OTAPKG_TYPE" == "dataset" ]]; then
    # replace the ab_sync value with sed
    cp $OTA_PACK_OUT_DIR/ota_tools/ota_info.json $OTA_PACK_OUT_DIR/ota_tools/ota_info.json.bak
    sed -i 's/"ab_sync"[[:space:]]*:[[:space:]]*false/"ab_sync": true/g' $OTA_PACK_OUT_DIR/ota_tools/ota_info.json
    
    # Check if the modification was successful
    if [ $? -eq 0 ]; then
        echo "OTAPKG_TYPE is dataset, set the value of global.ab_sync in ota_info.json from false to true, to avoid ab sync"
        echo "The original ota_info.json file has been backed up as ota_info.json.bak"
    else
        echo "Error: Failed to modify the json file"
        # Restore original files
        mv $OTA_PACK_OUT_DIR/ota_tools/ota_info.json.bak $OTA_PACK_OUT_DIR/ota_tools/ota_info.json
        exit 1
    fi
else
    echo "OTAPKG_TYPE is not dataset, keep the value of global.ab_sync in ota_info.json as false"
fi

echo "══════════════════════════════════════════════════════════════════"
echo "                 Generating Horizon OTA Package"
echo "══════════════════════════════════════════════════════════════════"

echo "Step 6: Run ota_pack_tool.sh from ota_tools"
if [ ! -f "$OTA_PACK_OUT_DIR/ota_tools/ota_pack_tool.sh" ]; then
    echo "Error: ota_pack_tool.sh not found!"
    exit 1
fi
echo "Execute ota_pack_tool.sh with type: $OTAPKG_TYPE based on work img_packages directory"
echo "Command: bash [$WORK_OTA_PACK_TOOL_DIR] -c [$OTAPKG_TYPE] -d [$WORK_IMG_PACKAGES_DIR]"
bash "$WORK_OTA_PACK_TOOL_DIR" -c $OTAPKG_TYPE -d "${WORK_IMG_PACKAGES_DIR}"

echo "Execute ota_pack_tool.sh with type: clone based on work img_packages directory"
echo "Command: bash [$WORK_OTA_PACK_TOOL_DIR] -c [clone] -d [$WORK_IMG_PACKAGES_DIR]"
bash "$WORK_OTA_PACK_TOOL_DIR" -c clone -d "${WORK_IMG_PACKAGES_DIR}"
    
echo "Step 7: Copy zip files from ota_packages to ota_pack_out folder"
if [ -d "$OTA_PACK_OUT_DIR/ota_tools/out/ota_packages" ]; then
    mkdir -p "$OTA_PACK_OUT_DIR/ota_packages"
    cp "$OTA_PACK_OUT_DIR/ota_tools/out/ota_packages"/*.zip "$OTA_PACK_OUT_DIR/ota_packages/" 2>/dev/null || echo "No zip files found"
    echo "Zip files copied successfully"
else
    echo "Warning: Source directory not exists, skipping copy"
fi

echo "══════════════════════════════════════════════════════════════════"
echo "                 Renaming Horizon OTA Package"
echo "══════════════════════════════════════════════════════════════════"
echo "Step 8: Rename folder: ota_packages -> ota_hr_packages..."
if [ -d "$OTA_PACK_OUT_DIR/ota_packages" ]; then
    if mv "$OTA_PACK_OUT_DIR/ota_packages" "$OTA_PACK_OUT_DIR/ota_hr_packages"; then
        echo "Rename success"
    else
        echo "Rename failed" >&2
        exit 1
    fi
else
    echo "Warning: $OTA_PACK_OUT_DIR/ota_packages does not exist!"
    exit 1
fi

echo "Step 9: Rename zip file name if it's not a standard name"
ota_hr_packages_folder="$OTA_PACK_OUT_DIR/ota_hr_packages"
for zip in "$ota_hr_packages_folder"/*.zip; do
    [ ! -f "$zip" ] && continue
    name=$(basename "$zip" .zip)
    
    case "$name" in
        all_in_one|all_in_one_full|all_in_one_signed|all_in_one_full_signed|clone)
            echo "Skip rename of $name.zip (It is already a standard file name)"
            continue
            ;;
        mcu_all_in_one)
            echo "Rename: $name.zip -> all_in_one.zip"
            [ ! -f "$ota_hr_packages_folder/all_in_one.zip" ] && mv "$zip" "$ota_hr_packages_folder/all_in_one.zip"
            continue
            ;;
        mcu_all_in_one_signed)
            echo "Rename: $name.zip -> all_in_one_signed.zip"
            [ ! -f "$ota_hr_packages_folder/all_in_one_signed.zip" ] && mv "$zip" "$ota_hr_packages_folder/all_in_one_signed.zip"
            continue
            ;;
    esac

    if [[ "$name" == *_signed* ]]; then
        echo "Rename: $name.zip -> all_in_one_signed.zip"
        [ ! -f "$ota_hr_packages_folder/all_in_one_signed.zip" ] && mv "$zip" "$ota_hr_packages_folder/all_in_one_signed.zip"
    else
        echo "Rename: $name.zip -> all_in_one.zip"
        [ ! -f "$ota_hr_packages_folder/all_in_one.zip" ] && mv "$zip" "$ota_hr_packages_folder/all_in_one.zip"
    fi
done

echo "══════════════════════════════════════════════════════════════════"
echo "                 Generating Bosch Plaintext OTA Package"
echo "══════════════════════════════════════════════════════════════════"

echo "Step 10: Run command: python3 mk_bosch_plaintext_otapkg.py -d [$OTA_PACK_OUT_DIR]"
if [ ! -f "$WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_plaintext_otapkg.py" ]; then
    echo "Error: mk_bosch_plaintext_otapkg.py not found!"
    exit 1
fi
python3 $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_plaintext_otapkg.py -d $OTA_PACK_OUT_DIR
if [ $? -ne 0 ]; then
    echo "Error: mk_bosch_plaintext_otapkg.py run failed!"
    exit 1
fi

if [[ "$SEC_TYPE" == "false" ]]; then

    echo "══════════════════════════════════════════════════════════════════"
    echo "                 Generating Bosch Non-Secure OTA Container"
    echo "══════════════════════════════════════════════════════════════════"
    echo "Step 11: Copy zip files from ota_packages to ota_pack_out folder"
    if [ -d "$WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/unsigned" ]; then
        mkdir -p "$WORK_OTA_BOSCH_CONTAINER_DIR/non_sec"
        cp "$WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/unsigned"/*.zip "$WORK_OTA_BOSCH_CONTAINER_DIR/non_sec/" 2>/dev/null || echo "No zip files found"
        echo "Zip files copied successfully"
    else
        echo "Warning: unsigned plaintext package not exists, skipping copy for non-secure container"
    fi
fi

if [[ "$SEC_TYPE" == "dummy" ]]; then

    echo "══════════════════════════════════════════════════════════════════"
    echo "                 Generating Bosch Dummy Secure OTA Container"
    echo "══════════════════════════════════════════════════════════════════"
    
    if [[ "$OTAPKG_TYPE" == "full_signed" ]] || [[ "$OTAPKG_TYPE" == "sys_signed" ]] || [[ "$OTAPKG_TYPE" == "mcu_signed" ]]; then
        echo "create Bosch Dummy Secure OTA Container based on signed plaintext package, since the OTAPKG_TYPE is $OTAPKG_TYPE"
        echo "Step 11: Run command: python3 mk_bosch_dummy_ota_container.py -i [$WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed] -dh [$WORK_OTA_BOSCH_PACK_TOOL_DIR] -o [$WORK_OTA_BOSCH_CONTAINER_DIR/dummy_sec]"
        if [ ! -f "$WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_dummy_ota_container.py" ]; then
            echo "Error: mk_bosch_dummy_ota_container.py not found!"
            exit 1
        fi
        python3 $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_dummy_ota_container.py -i $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed -dh $WORK_OTA_BOSCH_PACK_TOOL_DIR -o $WORK_OTA_BOSCH_CONTAINER_DIR/dummy_sec
        if [ $? -ne 0 ]; then
            echo "Error: mk_bosch_dummy_ota_container.py run failed!"
            exit 1
        fi
    else
        echo "create Bosch Dummy Secure OTA Container based on unsigned plaintext package, since the OTAPKG_TYPE is $OTAPKG_TYPE"
        echo "Step 11: Run command: python3 mk_bosch_dummy_ota_container.py -i [$WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/unsigned] -dh [$WORK_OTA_BOSCH_PACK_TOOL_DIR] -o [$WORK_OTA_BOSCH_CONTAINER_DIR/dummy_sec]"
        if [ ! -f "$WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_dummy_ota_container.py" ]; then
            echo "Error: mk_bosch_dummy_ota_container.py not found!"
            exit 1
        fi
        python3 $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_dummy_ota_container.py -i $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/unsigned -dh $WORK_OTA_BOSCH_PACK_TOOL_DIR -o $WORK_OTA_BOSCH_CONTAINER_DIR/dummy_sec
        if [ $? -ne 0 ]; then
            echo "Error: mk_bosch_dummy_ota_container.py run failed!"
            exit 1
        fi
    fi
fi

if [[ "$SEC_TYPE" == "true" ]]; then

    echo "══════════════════════════════════════════════════════════════════"
    echo "                 Generating Bosch Secure OTA Container"
    echo "══════════════════════════════════════════════════════════════════"
    
    if [ ! -f "$WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_secure_ota_container.py" ]; then
        echo "Error: mk_bosch_secure_ota_container.py not found!"
        exit 1
    fi

    if [[ "$KEY_MODE" == "local" ]]; then
        # Local key mode - use local ECDSA and AES keys
        echo "Using LOCAL KEY mode for encryption and signing"
        echo "AES key: $AES_KEY_FILE"
        echo "ECDSA key: $ECDSA_KEY_FILE"
        
        if [ -d "$WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed" ]; then
            mkdir -p "$WORK_OTA_BOSCH_CONTAINER_DIR/sec"
            echo "Step 11: Run command: python3 mk_bosch_secure_ota_container.py -d [$WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed] -l --aes-key [$AES_KEY_FILE] --ecdsa-key [$ECDSA_KEY_FILE]"
            python3 $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_secure_ota_container.py \
                -d $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed \
                -l \
                --aes-key "$AES_KEY_FILE" \
                --ecdsa-key "$ECDSA_KEY_FILE"
            if [ $? -ne 0 ]; then
                echo "Error: mk_bosch_secure_ota_container.py run failed!"
                exit 1
            fi
            
            mv $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed/update_enc_signed.zip $WORK_OTA_BOSCH_CONTAINER_DIR/sec/update_enc_signed.zip
            echo "Secure container file copied from $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed to $WORK_OTA_BOSCH_CONTAINER_DIR/sec"
        else
            echo "Warning: signed plaintext package not exists, skipping creating secure container"
        fi
    else
        # KMS mode - search for KMS wrapper directory
        echo "Using KMS mode for encryption and signing"
        echo "══════════════════════════════════════════════════════════════════"
        echo "                 Searching KMS script (WRAPPER) absolute path "
        echo "══════════════════════════════════════════════════════════════════"
        # Set the starting directory (the directory where the current script is located)
        SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE}")" && pwd)"
        SEARCH_ROOT="$SCRIPT_DIR"
        
        # Search upward for a specified number of levels (e.g., 4 or 6 levels)
        LAYERS=4 
        
        # Recursively move up
        for ((i=0; i<LAYERS; i++)); do
            SEARCH_ROOT="$(dirname "$SEARCH_ROOT")"
        done
        
        # Search for the target path
        FOUND_PATH=$(find "$SEARCH_ROOT" -type d -path "*/system/security/kms/script" 2>/dev/null | head -n 1)
        
        if [[ -z "$FOUND_PATH" ]]; then
            echo "[ERROR] system/security/kms/script directory not found under $SEARCH_ROOT!"
            echo "[TIP] You can use local key mode instead: -K local -A <aes_key_file> -E <ecdsa_key_file>"
            exit 1
        fi
        
        WRAPPER_DIR_ABSOLUTE_PATH=$(realpath "$FOUND_PATH")
        echo "[SUCCESS] Found KMS script (WRAPPER) directory: $WRAPPER_DIR_ABSOLUTE_PATH"
        
        if [ -d "$WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed" ]; then
            mkdir -p "$WORK_OTA_BOSCH_CONTAINER_DIR/sec"
            echo "Step 11: Run command: python3 mk_bosch_secure_ota_container.py -d [$WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed] -w [$WRAPPER_DIR_ABSOLUTE_PATH]"
            python3 $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_secure_ota_container.py -d $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed -w $WRAPPER_DIR_ABSOLUTE_PATH
            if [ $? -ne 0 ]; then
                echo "Error: mk_bosch_secure_ota_container.py run failed!"
                exit 1
            fi
            
            mv $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed/update_enc_signed.zip $WORK_OTA_BOSCH_CONTAINER_DIR/sec/update_enc_signed.zip
            echo "Secure container file copied from $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed to $WORK_OTA_BOSCH_CONTAINER_DIR/sec"
        else
            echo "Warning: signed plaintext package not exists, skipping creating secure container"
        fi
    fi
    
fi

echo "══════════════════════════════════════════════════════════════════"
echo "                    All steps completed"
echo "══════════════════════════════════════════════════════════════════"
