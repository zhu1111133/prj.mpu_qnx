#!/bin/bash
OTAPKG_TYPE="full"
WAS_O_PROVIDED=false

show_help() {
    cat << EOF
Usage: bash ota_inc_bosch_pack.sh [OPTIONS]

DESCRIPTION:
    OTA inc package build script for generating HR and Bosch OTA inc packages

Prerequisites:
    1. Download the old and new img_packages as input
    2. Create a temp work folder (example: test)
    3. Put the downloaded old img_packages folder under this path: test/img_packages_old
    4. Put the downloaded new img_packages folder under this path: test/img_packages_new
    5. cd to the path: test/img_packages_new/ota_tools/ota_bosch_pack_tool
    6. Then start to execute the ota_inc_bosch_pack.sh script

OPTIONS:
    -O OTAPKG_TYPE    Specify the HR OTA inc Package types to be generated.
                      Optional value: full, sys, asw, bsw, asw_bsw
                      Default value: full (When the -O option is not specified)
    -h, --help        Display this help message and exit

EXAMPLES:
    bash ota_inc_bosch_pack.sh                # Generate HR inc OTA packages as (all_in_one_full_signed_inc.zip) and pack as Bosch OTA package (Update.zip)
    bash ota_inc_bosch_pack.sh -O full        # Generate HR inc OTA packages as (all_in_one_full_signed_inc.zip) and pack as Bosch OTA package (Update.zip)
    bash ota_inc_bosch_pack.sh -O sys         # Generate HR inc OTA packages as (all_in_one_signed_inc.zip) and pack as Bosch OTA package (Update.zip)
    bash ota_inc_bosch_pack.sh -O asw         # Generate HR inc OTA packages as (asw_inc.zip), then renamed with (all_in_one_inc.zip) and pack as Bosch OTA package (Update.zip)
    bash ota_inc_bosch_pack.sh -O bsw         # Generate HR inc OTA packages as (bsw_inc.zip), then renamed with (all_in_one_inc.zip) and pack as Bosch OTA package (Update.zip)
    bash ota_inc_bosch_pack.sh -O asw_bsw     # Generate HR inc OTA packages as (asw_bsw_inc.zip), then renamed with (all_in_one_inc.zip) and pack as Bosch OTA package (Update.zip)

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
        full|sys|asw|bsw|asw_bsw)
            echo "Start building OTA package with option: $OTAPKG_TYPE"
            ;;
        *)
            echo "Error: Invalid OTAPKG TYPE value '$OTAPKG_TYPE'" >&2
            echo "Valid values are: full, sys, asw, bsw, asw_bsw" >&2
            exit 1
            ;;
    esac
}

set_hr_pkg_name(){
    if [ "$OTAPKG_TYPE" = "full" ]; then
        HR_OTA_PKG_NAME="all_in_one_full_signed.zip"
        HR_INC_OTA_PKG_NAME="all_in_one_full_signed_inc.zip"
    elif [ "$OTAPKG_TYPE" = "sys" ]; then
        HR_OTA_PKG_NAME="all_in_one_signed.zip"
        HR_INC_OTA_PKG_NAME="all_in_one_signed_inc.zip"
    else
        HR_OTA_PKG_NAME="$OTAPKG_TYPE.zip"
        HR_INC_OTA_PKG_NAME="${OTAPKG_TYPE}_inc.zip"
    fi
}

validate_otapkg_type
set_hr_pkg_name

##Get the script directory and set the root directory
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../../.." && pwd)"
SRC_IMG_PACKAGES_OLD_DIR="$ROOT_DIR/img_packages_old/img_packages"
SRC_IMG_PACKAGES_NEW_DIR="$ROOT_DIR/img_packages_new/img_packages"
OTA_INC_PACK_OUT_DIR="$ROOT_DIR/ota_inc_pack_out"
WORK_OLD_DIR="$OTA_INC_PACK_OUT_DIR/work_old"
WORK_NEW_DIR="$OTA_INC_PACK_OUT_DIR/work_new"
WORK_INC_DIR="$OTA_INC_PACK_OUT_DIR/work_inc"
WORK_OTA_BOSCH_PACK_TOOL_DIR="$WORK_INC_DIR/ota_tools/ota_bosch_pack_tool"
export OTA_COMPRESS_TYPE=zip

echo "══════════════════════════════════════════════════════════════════"
echo "                        Setting Variables"
echo "══════════════════════════════════════════════════════════════════"
echo "OTA_COMPRESS_TYPE=zip"
echo "HR_OTA_PKG_NAME: $HR_OTA_PKG_NAME"
echo "HR_INC_OTA_PKG_NAME: $HR_INC_OTA_PKG_NAME"
echo "Set ROOT_DIR: $ROOT_DIR"
echo "SRC_IMG_PACKAGES_OLD_DIR: $SRC_IMG_PACKAGES_OLD_DIR"
echo "SRC_IMG_PACKAGES_NEW_DIR: $SRC_IMG_PACKAGES_NEW_DIR"
echo "OTA_INC_PACK_OUT_DIR: $OTA_INC_PACK_OUT_DIR"
echo "WORK_OLD_DIR: $WORK_OLD_DIR"
echo "WORK_NEW_DIR: $WORK_NEW_DIR"
echo "WORK_INC_DIR: $WORK_INC_DIR"
echo "WORK_OTA_BOSCH_PACK_TOOL_DIR: $WORK_OTA_BOSCH_PACK_TOOL_DIR"


echo "══════════════════════════════════════════════════════════════════"
echo "                        Pre-processing"
echo "══════════════════════════════════════════════════════════════════"

echo "Step 1: Check if $OTA_INC_PACK_OUT_DIR folder exist"
if [ -d "$OTA_INC_PACK_OUT_DIR" ]; then
    echo "ota_inc_pack_out folder exist, cleaning..."
    rm -rf "$OTA_INC_PACK_OUT_DIR"/*
else 
    echo "ota_inc_pack_out folder not exist, creating..."
    mkdir $OTA_INC_PACK_OUT_DIR
fi


echo "Step 2: Copy old img_packages and ota_tools from img_packages_old to ota_inc_pack_out/work_old directory..."
mkdir -p $WORK_OLD_DIR
cp -r "$SRC_IMG_PACKAGES_OLD_DIR" "$WORK_OLD_DIR"
cp -r "$SRC_IMG_PACKAGES_OLD_DIR/ota_tools" "$WORK_OLD_DIR"
chmod -R 777 $WORK_OLD_DIR/ota_tools

echo "Step 3: Copy new img_packages and ota_tools from img_packages_new to ota_inc_pack_out/work_new directory..."
mkdir -p $WORK_NEW_DIR
cp -r "$SRC_IMG_PACKAGES_NEW_DIR" "$WORK_NEW_DIR"
cp -r "$SRC_IMG_PACKAGES_NEW_DIR/ota_tools" "$WORK_NEW_DIR"
chmod -R 777 $WORK_NEW_DIR/ota_tools

echo "══════════════════════════════════════════════════════════════════"
echo "                 Generating Old Horizon OTA Package"
echo "══════════════════════════════════════════════════════════════════"

echo "Step 4: Run ota_pack_tool.sh from work_old/ota_tools"
if [ ! -f "$WORK_OLD_DIR/ota_tools/ota_pack_tool.sh" ]; then
    echo "Error: ota_pack_tool.sh not found in $WORK_OLD_DIR/ota_tools folder!"
    exit 1
fi
echo "Execute ota_pack_tool.sh with type: $OTAPKG_TYPE based on work_old/img_packages directory"
echo "Command: bash [work_old/ota_tools/ota_pack_tool.sh] -c [$OTAPKG_TYPE] -d [work_old/img_packages]"
    bash "$WORK_OLD_DIR/ota_tools/ota_pack_tool.sh" -c $OTAPKG_TYPE -d "$WORK_OLD_DIR/img_packages"

echo "Step 5: Copy ota_packages from work_old/tools/out to work_old folder"
if [ -d "$WORK_OLD_DIR/ota_tools/out/ota_packages" ]; then
    cp -r "$WORK_OLD_DIR/ota_tools/out/ota_packages" "$WORK_OLD_DIR"
else
    echo "Warning: $WORK_OLD_DIR/ota_tools/out/ota_packages does not exist!"
fi

echo "══════════════════════════════════════════════════════════════════"
echo "                 Generating New Horizon OTA Package"
echo "══════════════════════════════════════════════════════════════════"

echo "Step 6: Run ota_pack_tool.sh from work_new/ota_tools"
if [ ! -f "$WORK_NEW_DIR/ota_tools/ota_pack_tool.sh" ]; then
    echo "Error: ota_pack_tool.sh not found in $WORK_NEW_DIR/ota_tools folder!"
    exit 1
fi
echo "Execute ota_pack_tool.sh with type: $OTAPKG_TYPE based on work_new/img_packages directory"
echo "Command: bash [work_new/ota_tools/ota_pack_tool.sh] -c [$OTAPKG_TYPE] -d [work_new/img_packages]"
    bash "$WORK_NEW_DIR/ota_tools/ota_pack_tool.sh" -c $OTAPKG_TYPE -d "$WORK_NEW_DIR/img_packages"

echo "Step 7: Copy ota_packages from work_new/tools/out to work_new folder"
if [ -d "$WORK_NEW_DIR/ota_tools/out/ota_packages" ]; then
    cp -r "$WORK_NEW_DIR/ota_tools/out/ota_packages" "$WORK_NEW_DIR"
else
    echo "Warning: $WORK_NEW_DIR/ota_tools/out/ota_packages does not exist!"
fi

echo "══════════════════════════════════════════════════════════════════"
echo "      Renaming Horizon OTA Package in work_old and work_new"
echo "══════════════════════════════════════════════════════════════════"
echo "Step 8: Rename folder in work_old..."
if [ -d "$WORK_OLD_DIR/ota_packages" ]; then
    if mv "$WORK_OLD_DIR/ota_packages" "$WORK_OLD_DIR/ota_hr_packages"; then
        echo "Rename ota_packages -> ota_hr_packages"
    else
        echo "Rename failed" >&2
        exit 1
    fi
else
    echo "Warning: $WORK_OLD_DIR/ota_packages does not exist!"
    exit 1
fi

echo "Step 9: Rename folder in work_new..."
if [ -d "$WORK_NEW_DIR/ota_packages" ]; then
    if mv "$WORK_NEW_DIR/ota_packages" "$WORK_NEW_DIR/ota_hr_packages"; then
        echo "Rename ota_packages -> ota_hr_packages"
    else
        echo "Rename failed" >&2
        exit 1
    fi
else
    echo "Warning: $WORK_NEW_DIR/ota_packages does not exist!"
    exit 1
fi


echo "══════════════════════════════════════════════════════════════════"
echo "                 Generating Horizon OTA inc Package"
echo "══════════════════════════════════════════════════════════════════"

echo "Step 10: Copy img_packages and ota_tools from img_packages_new to ota_inc_pack_out/work_inc directory..."
mkdir -p $WORK_INC_DIR
cp -r "$SRC_IMG_PACKAGES_NEW_DIR" "$WORK_INC_DIR"
cp -r "$SRC_IMG_PACKAGES_NEW_DIR/ota_tools" "$WORK_INC_DIR"
chmod -R 777 $WORK_INC_DIR/ota_tools

echo "Step 11: Run ota_pack_tool.sh from work_inc/ota_tools"
if [ ! -f "$WORK_INC_DIR/ota_tools/ota_pack_tool.sh" ]; then
    echo "Error: ota_pack_tool.sh not found in $WORK_INC_DIR/ota_tools folder!"
    exit 1
fi

if [ -f "$WORK_OLD_DIR/ota_hr_packages/$HR_OTA_PKG_NAME" ] && [ -f "$WORK_NEW_DIR/ota_hr_packages/$HR_OTA_PKG_NAME" ]; then
echo "Execute command: bash [work_inc/ota_tools/ota_pack_tool.sh] -i [$OTAPKG_TYPE] -old [work_old/ota_hr_packages/$HR_OTA_PKG_NAME] -new [work_new/ota_hr_packages/$HR_OTA_PKG_NAME]"
    bash "$WORK_INC_DIR/ota_tools/ota_pack_tool.sh" -i $OTAPKG_TYPE -old $WORK_OLD_DIR/ota_hr_packages/$HR_OTA_PKG_NAME -new $WORK_NEW_DIR/ota_hr_packages/$HR_OTA_PKG_NAME
fi

echo "══════════════════════════════════════════════════════════════════"
echo "          Renaming Horizon OTA inc Package in work_inc"
echo "══════════════════════════════════════════════════════════════════"
echo "Step 12: Copy ota_packages from work_inc/tools/out to work_inc folder"
if [ -d "$WORK_INC_DIR/ota_tools/out/ota_packages" ]; then
    cp -r "$WORK_INC_DIR/ota_tools/out/ota_packages" "$WORK_INC_DIR"
else
    echo "Warning: $WORK_INC_DIR/ota_tools/out/ota_packages does not exist!"
fi

echo "Step 13: Rename folder in work_inc..."
if [ -d "$WORK_INC_DIR/ota_packages" ]; then
    if mv "$WORK_INC_DIR/ota_packages" "$WORK_INC_DIR/ota_hr_packages"; then
        echo "Rename ota_packages -> ota_hr_packages"
    else
        echo "Rename failed" >&2
        exit 1
    fi
else
    echo "Warning: $WORK_INC_DIR/ota_packages does not exist!"
    exit 1
fi

echo "Step 14: Rename zip file in work_inc/ota_hr_packages, if it's not a standard name"
inc_ota_hr_packages_folder="$WORK_INC_DIR/ota_hr_packages"
for zip in "$inc_ota_hr_packages_folder"/*.zip; do
    [ ! -f "$zip" ] && continue
    name=$(basename "$zip" .zip)
    
    case "$name" in
        all_in_one_signed_inc|all_in_one_full_signed_inc)
            echo "Skip rename of $name.zip (It is already a standard file name)"
            continue
            ;;
        asw_inc|bsw_inc|asw_bsw_inc)
            echo "Rename: $name.zip -> all_in_one_inc.zip"
            [ ! -f "$inc_ota_hr_packages_folder/all_in_one_inc.zip" ] && mv "$zip" "$inc_ota_hr_packages_folder/all_in_one_inc.zip"
            continue
            ;;
    esac
done


echo "══════════════════════════════════════════════════════════════════"
echo "                 Generating Bosch OTA Package"
echo "══════════════════════════════════════════════════════════════════"

echo "Step 15: Run command: python3 mk_bosch_otapkg.py -d [WORK_INC_DIR]"
if [ ! -f "$WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_otapkg.py" ]; then
    echo "Error: $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_otapkg.py not found!"
    exit 1
fi
python3 $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_otapkg.py -d $WORK_INC_DIR
if [ $? -ne 0 ]; then
    echo "Error: $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_otapkg.py run failed!"
    exit 1
fi

echo "══════════════════════════════════════════════════════════════════"
echo "                    All steps completed"
echo "══════════════════════════════════════════════════════════════════"