#!/bin/bash
OTAPKG_TYPE="full"
WAS_O_PROVIDED=false

show_help() {
    cat << EOF
Usage: bash ota_bosch_pack.sh [OPTIONS]

DESCRIPTION:
    OTA package build script for generating HR and Bosch OTA packages

Environment: 
    LINUX is recommended

Prerequisites:
    1. Download the img_packages as input
    2. Create a temp work folder (example: test)
    3. Put the downloaded img_packages folder under this path: test/
    4. cd to the path: test/img_packages/ota_tools/ota_bosch_pack_tool
    5. Then start to execute the ota_inc_bosch_pack.sh script

OPTIONS:
    -O OTAPKG_TYPE    Specify the HR OTA Package types to be generated.
                      Optional value: full, sys, asw, bsw, asw_bsw, mcu, mcu_signed
                      Default value: full (When the -O option is not specified)
    -h, --help        Display this help message and exit

EXAMPLES:
    bash ota_bosch_pack.sh                # Generate HR OTA packages as (all_in_one_full.zip, all_in_one_full_signed.zip) and pack as Bosch OTA package (Update.zip)
    bash ota_bosch_pack.sh -O full        # Generate HR OTA packages as (all_in_one_full.zip, all_in_one_full_signed.zip) and pack as Bosch OTA package (Update.zip)
    bash ota_bosch_pack.sh -O sys         # Generate HR OTA packages as (all_in_one.zip, all_in_one_signed.zip) and pack as Bosch OTA package (Update.zip)
    bash ota_bosch_pack.sh -O asw         # Generate HR OTA packages as (asw.zip), then renamed with (all_in_one.zip) and pack as Bosch OTA package (Update.zip)
    bash ota_bosch_pack.sh -O bsw         # Generate HR OTA packages as (bsw.zip), then renamed with (all_in_one.zip) and pack as Bosch OTA package (Update.zip)
    bash ota_bosch_pack.sh -O asw_bsw     # Generate HR OTA packages as (asw_bsw.zip), then renamed with (all_in_one.zip) and pack as Bosch OTA package (Update.zip)
    bash ota_bosch_pack.sh -O asw         # Generate HR OTA packages as (asw.zip), then renamed with (all_in_one.zip) and pack as Bosch OTA package (Update.zip)
    bash ota_bosch_pack.sh -O mcu         # Generate HR OTA packages as (mcu.zip), then renamed with (all_in_one.zip) and pack as Bosch OTA package (Update.zip)
    bash ota_bosch_pack.sh -O mcu_signed  # Generate HR OTA packages as (mcu_signed.zip), then renamed with (all_in_one_signed.zip) and pack as Bosch OTA package (Update.zip)

Trouble shooting:
    1. ImportError: No module named 'zstandard' -> Try to install the missing module by command like 'pip install zstandard'
    2. ImportError: No module named 'progressbar' -> Try to install the missing module by command like 'pip install progressbar'
    3. ImportError: No module named 'fastecdsa' -> Try to install the missing module by command like 'pip install fastecdsa'
    
EOF
    exit 1
}

show_usage_and_exit() {
    echo "==========================================================" >&2
    echo "Correct format: $0 -O OTAPKG_TYPE" >&2
    echo "" >&2
    echo "Examples:" >&2
    echo "  $0 -O full" >&2
    echo "  $0 -O sys" >&2
    echo "  $0 -O asw" >&2
    echo "  $0 -O bsw" >&2
    echo "  $0 -O asw_bsw" >&2
    echo "  $0 -O mcu" >&2
    echo "  $0 -O mcu_signed" >&2
    echo "" >&2
    exit 0
}

while getopts "O:h-:" opt; do
    case $opt in
        O)
            OTAPKG_TYPE="$OPTARG"
            WAS_O_PROVIDED=true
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
    echo "NOTICE: -O option was not given, using default type: $OTAPKG_TYPE"
fi

validate_otapkg_type() {
    case "$OTAPKG_TYPE" in
        full|sys|asw|bsw|asw_bsw|mcu|mcu_signed)
            echo "Start building OTA package with option: $OTAPKG_TYPE"
            ;;
        *)
            echo "Error: Invalid OTAPKG TYPE value '$OTAPKG_TYPE'" >&2
            echo "Valid values are: full, sys, asw, bsw, asw_bsw, mcu, mcu_signed" >&2
            exit 1
            ;;
    esac
}

validate_otapkg_type

##Get the script directory and set the root directory
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)"
SRC_IMG_PACKAGES_DIR="$ROOT_DIR/img_packages"
OTA_PACK_OUT_DIR="$ROOT_DIR/ota_pack_out"
WORK_IMG_PACKAGES_DIR="$OTA_PACK_OUT_DIR/img_packages"
WORK_OTA_PACK_TOOL_DIR="$OTA_PACK_OUT_DIR/ota_tools/ota_pack_tool.sh"
WORK_OTA_BOSCH_PACK_TOOL_DIR="$OTA_PACK_OUT_DIR/ota_tools/ota_bosch_pack_tool"

echo "══════════════════════════════════════════════════════════════════"
echo "                        Setting Variables"
echo "══════════════════════════════════════════════════════════════════"
echo "Set ROOT_DIR: $ROOT_DIR"
echo "Set SRC_IMG_PACKAGES_DIR: $SRC_IMG_PACKAGES_DIR"
echo "Set OTA_PACK_OUT_DIR: $OTA_PACK_OUT_DIR"
echo "Set WORK_IMG_PACKAGES_DIR: $WORK_IMG_PACKAGES_DIR"
echo "Set WORK_OTA_PACK_TOOL_DIR: $WORK_OTA_PACK_TOOL_DIR"
echo "Set WORK_OTA_BOSCH_PACK_TOOL_DIR: $WORK_OTA_BOSCH_PACK_TOOL_DIR"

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


echo "Step 3: Copy ota_tools from source to ota_pack_out directory, and grant access..."
cp -r "$SRC_IMG_PACKAGES_DIR/ota_tools" "$OTA_PACK_OUT_DIR"
chmod -R 777 $OTA_PACK_OUT_DIR/ota_tools

echo "Step 4: Set OTA_COMPRESS_TYPE as zip"
export OTA_COMPRESS_TYPE=zip

echo "══════════════════════════════════════════════════════════════════"
echo "                 Generating Horizon OTA Package"
echo "══════════════════════════════════════════════════════════════════"

echo "Step 5: Run ota_pack_tool.sh from ota_tools"
if [ ! -f "$OTA_PACK_OUT_DIR/ota_tools/ota_pack_tool.sh" ]; then
    echo "Error: ota_pack_tool.sh not found!"
    exit 1
fi
echo "Execute ota_pack_tool.sh with type: $OTAPKG_TYPE and work img_packages directory"
echo "Command: bash [WORK_OTA_PACK_TOOL_DIR] -c [OTAPKG_TYPE] -d [WORK_IMG_PACKAGES_DIR]"
    bash "$WORK_OTA_PACK_TOOL_DIR" -c $OTAPKG_TYPE -d "${WORK_IMG_PACKAGES_DIR}"

echo "Step 6: Copy ota_packages to ota_pack_out folder"
if [ -d "$OTA_PACK_OUT_DIR/ota_tools/out/ota_packages" ]; then
    cp -r "$OTA_PACK_OUT_DIR/ota_tools/out/ota_packages" "$OTA_PACK_OUT_DIR"
else
    echo "Warning: $OTA_PACK_OUT_DIR/ota_tools/out/ota_packages does not exist!"
fi

echo "══════════════════════════════════════════════════════════════════"
echo "                 Renaming Horizon OTA Package"
echo "══════════════════════════════════════════════════════════════════"
echo "Step 7: Rename folder: ota_packages -> ota_hr_packages..."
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

echo "Step 8: Rename zip and signature file name if it's not a standard name"
ota_hr_packages_folder="$OTA_PACK_OUT_DIR/ota_hr_packages"
for zip in "$ota_hr_packages_folder"/*.zip; do
    [ ! -f "$zip" ] && continue
    name=$(basename "$zip" .zip)
    
    case "$name" in
        all_in_one|all_in_one_full|all_in_one_signed|all_in_one_full_signed)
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

for signature in "$ota_hr_packages_folder"/*.signature; do
    [ ! -f "$signature" ] && continue
    name=$(basename "$signature" .signature)
    
    case "$name" in
        all_in_one_signed|all_in_one_full_signed)
            echo "Skip rename of $name.signature (It is already a standard file name)"
            continue
            ;;
    esac

    if [[ "$name" == *_signed* ]]; then
        echo "Rename: $name.signature -> all_in_one_signed.signature"
        [ ! -f "$ota_hr_packages_folder/all_in_one_signed.signature" ] && mv "$signature" "$ota_hr_packages_folder/all_in_one_signed.signature"
    fi
done

echo "══════════════════════════════════════════════════════════════════"
echo "                 Generating Bosch OTA Package"
echo "══════════════════════════════════════════════════════════════════"

echo "Step 9: Run command: python3 mk_bosch_otapkg.py -d [OTA_PACK_OUT_DIR]"
if [ ! -f "$WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_otapkg.py" ]; then
    echo "Error: mk_bosch_otapkg.py not found!"
    exit 1
fi
python3 $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_otapkg.py -d $OTA_PACK_OUT_DIR
if [ $? -ne 0 ]; then
    echo "Error: mk_bosch_otapkg.py run failed!"
    exit 1
fi

echo "══════════════════════════════════════════════════════════════════"
echo "                    All steps completed"
echo "══════════════════════════════════════════════════════════════════"