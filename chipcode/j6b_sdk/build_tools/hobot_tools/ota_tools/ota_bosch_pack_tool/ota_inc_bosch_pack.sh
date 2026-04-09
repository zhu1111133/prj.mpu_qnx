#!/bin/bash
OTAPKG_TYPE="full_signed"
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
                      Optional value: full_signed, sys_signed, asw, bsw, asw_bsw, dataset
    -S SEC_TYPE       Specify the Bosch OTA Inc Container Security types to be generated.
                      Optional value: true, dummy
    -h, --help        Display this help message and exit

EXAMPLES:
    bash ota_inc_bosch_pack.sh -O full_signed -S true   # Generate HR inc OTA packages(all_in_one_full_signed_inc.zip) and pack as Bosch Secure OTA Inc Container (update_enc_sign.zip)
    bash ota_inc_bosch_pack.sh -O full_signed -S dummy  # Generate HR inc OTA packages(all_in_one_full_signed_inc.zip) and pack as Bosch Dummy-secure OTA Inc Container (update_enc_sign.zip)
    bash ota_inc_bosch_pack.sh -O sys_signed -S true    # Generate HR inc OTA packages(all_in_one_signed_inc.zip) and pack as Bosch Secure OTA Inc Container (update_enc_sign.zip)
    bash ota_inc_bosch_pack.sh -O sys_signed -S dummy   # Generate HR inc OTA packages(all_in_one_signed_inc.zip) and pack as Bosch Dummy-secure OTA Inc Container (update_enc_sign.zip)
    bash ota_inc_bosch_pack.sh -O bsw -S true           # Generate HR inc OTA package(bsw_inc.zip), then renamed with (all_in_one_inc.zip) and pack as Bosch Secure OTA Inc Container (update_enc_signed.zip)
    bash ota_inc_bosch_pack.sh -O bsw -S dummy          # Generate HR inc OTA package(bsw_inc.zip), then renamed with (all_in_one_inc.zip) and pack as Bosch Dummy-secure OTA Inc Container (update_enc_sign.zip)
    bash ota_inc_bosch_pack.sh -O dataset -S true       # Generate HR inc OTA package(dataset_inc.zip), then renamed with (all_in_one_inc.zip) and pack as Bosch Secure OTA Inc Container (update_enc_signed.zip)
    bash ota_inc_bosch_pack.sh -O dataset -S dummy      # Generate HR inc OTA package(dataset_inc.zip), then renamed with (all_in_one_inc.zip) and pack as Bosch Dummy-secure OTA Inc Container (update_enc_sign.zip)
    ...

 Table of Parameter Combination:
    # +----------------+-----------------------+
    # | -O param value | -S param value        |
    # +----------------+-----------------------+
    # | full_signed    | true, dummy           |
    # | sys_signed     | true, dummy           |
    # | asw            | true, dummy           |
    # | bsw            | true, dummy           |
    # | asw_bsw        | true, dummy           |
    # | dataset        | true, dummy           |
    # +----------------+-----------------------+

Trouble shooting:
    1. ImportError: No module named 'zstandard' -> Try to install the missing module by command like 'pip install zstandard'
    2. ImportError: No module named 'progressbar' -> Try to install the missing module by command like 'pip install progressbar'
    3. ImportError: No module named 'fastecdsa' -> Try to install the missing module by command like 'pip install fastecdsa'

EOF
    exit 1
}

show_usage_and_exit() {
    echo "==========================================================" >&2
    echo "Correct format: $0 -O OTAPKG_TYPE -S SEC_TYPE" >&2
    echo "" >&2
    echo "Options:" >&2
    echo "  -O OTAPKG_TYPE    Specify OTA Inc Container type (full_signed, sys_signed, asw, bsw, asw_bsw, dataset)" >&2
    echo "  -S SEC_TYPE       Specify Secure container type (true, dummy)" >&2
    echo "" >&2
    echo "Examples:" >&2
    echo "  $0 -O full_signed -S true" >&2
    echo "  $0 -O full_signed -S dummy" >&2
    echo "  $0 -O sys_signed -S true" >&2
    echo "  $0 -O sys_signed -S dummy" >&2
    echo "  $0 -O bsw -S true" >&2
    echo "  $0 -O bsw -S dummy" >&2
    echo "  $0 -O dataset -S true" >&2
    echo "  $0 -O dataset -S dummy" >&2
    echo "  ..." >&2
    echo "For more detailed information, please use command: $0 -h" >&2
    echo "" >&2
    exit 0
}

WAS_O_PROVIDED=false
WAS_S_PROVIDED=false
OTAPKG_TYPE=""
SEC_TYPE=""

while getopts "O:S:h-:" opt; do
    case $opt in
        O)
            OTAPKG_TYPE="$OPTARG"
            WAS_O_PROVIDED=true
            ;;
        S)
            SEC_TYPE="$OPTARG"
            WAS_S_PROVIDED=true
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
        full_signed|sys_signed|asw|bsw|asw_bsw|dataset)
            if [[ "$OTAPKG_TYPE" == *_signed ]]; then
                INC_OPTION_TYPE="${OTAPKG_TYPE%_signed}" # -i option only allow 'full, sys', need to trim the _signed suffix
            else
                INC_OPTION_TYPE="$OTAPKG_TYPE"
            fi
            echo "Building OTA Inc Container with option: $OTAPKG_TYPE"
            ;;
        *)
            echo "Error: Invalid OTAPKG TYPE value '$OTAPKG_TYPE'" >&2
            echo "Valid values are: full_signed, sys_signed, asw, bsw, asw_bsw, dataset" >&2
            exit 1
            ;;
    esac
}

validate_sec_type() {
    case "$SEC_TYPE" in
        true|dummy)
            echo "Security Container type: $SEC_TYPE"
            ;;
        *)
            echo "Error: Invalid -S value '$SEC_TYPE'" >&2
            echo "Valid values are: true, dummy" >&2
            exit 1
            ;;
    esac
}

set_hr_pkg_name(){
    if [ "$OTAPKG_TYPE" = "full_signed" ]; then
        HR_OTA_PKG_NAME="all_in_one_full_signed.zip"
        HR_INC_OTA_PKG_NAME="all_in_one_full_signed_inc.zip"
    elif [ "$OTAPKG_TYPE" = "sys_signed" ]; then
        HR_OTA_PKG_NAME="all_in_one_signed.zip"
        HR_INC_OTA_PKG_NAME="all_in_one_signed_inc.zip"
    else
        HR_OTA_PKG_NAME="$OTAPKG_TYPE.zip"
        HR_INC_OTA_PKG_NAME="${OTAPKG_TYPE}_inc.zip"
    fi
}

validate_otapkg_type
validate_sec_type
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
WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR="$WORK_INC_DIR/ota_bosch_plaintext_packages"
WORK_OTA_BOSCH_CONTAINER_DIR="$WORK_INC_DIR/ota_bosch_containers"
export OTA_COMPRESS_TYPE=zip

echo "══════════════════════════════════════════════════════════════════"
echo "                        Setting Variables"
echo "══════════════════════════════════════════════════════════════════"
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
echo "WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR: $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR"
echo "WORK_OTA_BOSCH_CONTAINER_DIR: $WORK_OTA_BOSCH_CONTAINER_DIR"
echo "OTA_COMPRESS_TYPE: $OTA_COMPRESS_TYPE"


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

if [[ "$OTAPKG_TYPE" == "dataset" ]]; then
    # replace the ab_sync value with sed
    cp $WORK_OLD_DIR/ota_tools/ota_info.json $WORK_OLD_DIR/ota_tools/ota_info.json.bak
    sed -i 's/"ab_sync"[[:space:]]*:[[:space:]]*false/"ab_sync": true/g' $WORK_OLD_DIR/ota_tools/ota_info.json
    
    # Check if the modification was successful
    if [ $? -eq 0 ]; then
        echo "OTAPKG_TYPE is dataset, set the value of global.ab_sync in $WORK_OLD_DIR/ota_tools/ota_info.json from false to true, to avoid ab sync"
        echo "The original $WORK_OLD_DIR/ota_tools/ota_info.json file has been backed up as $WORK_OLD_DIR/ota_tools/ota_info.json.bak"
    else
        echo "Error: Failed to modify the $WORK_OLD_DIR/ota_tools/ota_info.json file"
        # Restore original files
        mv $WORK_OLD_DIR/ota_tools/ota_info.json.bak $WORK_OLD_DIR/ota_tools/ota_info.json
        exit 1
    fi
fi

echo "Step 3: Copy new img_packages and ota_tools from img_packages_new to ota_inc_pack_out/work_new directory..."
mkdir -p $WORK_NEW_DIR
cp -r "$SRC_IMG_PACKAGES_NEW_DIR" "$WORK_NEW_DIR"
cp -r "$SRC_IMG_PACKAGES_NEW_DIR/ota_tools" "$WORK_NEW_DIR"
chmod -R 777 $WORK_NEW_DIR/ota_tools

if [[ "$OTAPKG_TYPE" == "dataset" ]]; then
    # replace the ab_sync value with sed
    cp $WORK_NEW_DIR/ota_tools/ota_info.json $WORK_NEW_DIR/ota_tools/ota_info.json.bak
    sed -i 's/"ab_sync"[[:space:]]*:[[:space:]]*false/"ab_sync": true/g' $WORK_NEW_DIR/ota_tools/ota_info.json
    
    # Check if the modification was successful
    if [ $? -eq 0 ]; then
        echo "OTAPKG_TYPE is dataset, set the value of global.ab_sync in $WORK_NEW_DIR/ota_tools/ota_info.json from false to true, to avoid ab sync"
        echo "The original $WORK_NEW_DIR/ota_tools/ota_info.json file has been backed up as $WORK_NEW_DIR/ota_tools/ota_info.json.bak"
    else
        echo "Error: Failed to modify the $WORK_NEW_DIR/ota_tools/ota_info.json file"
        # Restore original files
        mv $WORK_NEW_DIR/ota_tools/ota_info.json.bak $WORK_NEW_DIR/ota_tools/ota_info.json
        exit 1
    fi
fi

echo "Step 4: Copy img_packages and ota_tools from img_packages_new to ota_inc_pack_out/work_inc directory..."
mkdir -p $WORK_INC_DIR
cp -r "$SRC_IMG_PACKAGES_NEW_DIR" "$WORK_INC_DIR"
cp -r "$SRC_IMG_PACKAGES_NEW_DIR/ota_tools" "$WORK_INC_DIR"
chmod -R 777 $WORK_INC_DIR/ota_tools

if [[ "$OTAPKG_TYPE" == "dataset" ]]; then
    # replace the ab_sync value with sed
    cp $WORK_INC_DIR/ota_tools/ota_info.json $WORK_INC_DIR/ota_tools/ota_info.json.bak
    sed -i 's/"ab_sync"[[:space:]]*:[[:space:]]*false/"ab_sync": true/g' $WORK_INC_DIR/ota_tools/ota_info.json
    
    # Check if the modification was successful
    if [ $? -eq 0 ]; then
        echo "OTAPKG_TYPE is dataset, set the value of global.ab_sync in $WORK_INC_DIR/ota_tools/ota_info.json from false to true, to avoid ab sync"
        echo "The original $WORK_INC_DIR/ota_tools/ota_info.json file has been backed up as $WORK_INC_DIR/ota_tools/ota_info.json.bak"
    else
        echo "Error: Failed to modify the $WORK_INC_DIR/ota_tools/ota_info.json file"
        # Restore original files
        mv $WORK_INC_DIR/ota_tools/ota_info.json.bak $WORK_INC_DIR/ota_tools/ota_info.json
        exit 1
    fi
fi

echo "══════════════════════════════════════════════════════════════════"
echo "                 Generating Old Horizon OTA Package"
echo "══════════════════════════════════════════════════════════════════"

echo "Step 5: Run ota_pack_tool.sh from work_old/ota_tools"
if [ ! -f "$WORK_OLD_DIR/ota_tools/ota_pack_tool.sh" ]; then
    echo "Error: ota_pack_tool.sh not found in $WORK_OLD_DIR/ota_tools folder!"
    exit 1
fi
echo "Execute ota_pack_tool.sh with type: $OTAPKG_TYPE based on work_old/img_packages directory"
echo "Command: bash [$WORK_OLD_DIR/ota_tools/ota_pack_tool.sh] -c [$OTAPKG_TYPE] -d [$WORK_OLD_DIR/img_packages]"
bash "$WORK_OLD_DIR/ota_tools/ota_pack_tool.sh" -c $OTAPKG_TYPE -d "$WORK_OLD_DIR/img_packages"

echo "Step 6: Copy zip files from work_old/tools/out/ota_packages to work_old folder"
if [ -d "$WORK_OLD_DIR/ota_tools/out/ota_packages" ]; then
    mkdir -p "$WORK_OLD_DIR/ota_packages"
    cp "$WORK_OLD_DIR/ota_tools/out/ota_packages"/*.zip "$WORK_OLD_DIR/ota_packages/" 2>/dev/null || echo "No zip files found"
    echo "Zip files copied successfully"
else
    echo "Warning: $WORK_OLD_DIR/ota_tools/out/ota_packages does not exist, skipping copy"
fi

echo "══════════════════════════════════════════════════════════════════"
echo "                 Generating New Horizon OTA Package"
echo "══════════════════════════════════════════════════════════════════"

echo "Step 7: Run ota_pack_tool.sh from work_new/ota_tools"
if [ ! -f "$WORK_NEW_DIR/ota_tools/ota_pack_tool.sh" ]; then
    echo "Error: ota_pack_tool.sh not found in $WORK_NEW_DIR/ota_tools folder!"
    exit 1
fi
echo "Execute ota_pack_tool.sh with type: $OTAPKG_TYPE based on work_new/img_packages directory"
echo "Command: bash [$WORK_NEW_DIR/ota_tools/ota_pack_tool.sh] -c [$OTAPKG_TYPE] -d [$WORK_NEW_DIR/img_packages]"
bash "$WORK_NEW_DIR/ota_tools/ota_pack_tool.sh" -c $OTAPKG_TYPE -d "$WORK_NEW_DIR/img_packages"

echo "Step 8: Copy zip files from work_new/tools/out/ota_packages to work_new folder"
if [ -d "$WORK_NEW_DIR/ota_tools/out/ota_packages" ]; then
    mkdir -p "$WORK_NEW_DIR/ota_packages"
    cp "$WORK_NEW_DIR/ota_tools/out/ota_packages"/*.zip "$WORK_NEW_DIR/ota_packages/" 2>/dev/null || echo "No zip files found"
    echo "Zip files copied successfully"
else
    echo "Warning: $WORK_NEW_DIR/ota_tools/out/ota_packages does not exist, skipping copy"
fi

echo "══════════════════════════════════════════════════════════════════"
echo "      Renaming Horizon OTA Inc Container in work_old and work_new"
echo "══════════════════════════════════════════════════════════════════"
echo "Step 9: Rename folder in work_old..."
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

echo "Step 10: Rename folder in work_new..."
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

echo "Step 11: Run ota_pack_tool.sh from work_inc/ota_tools"
if [ ! -f "$WORK_INC_DIR/ota_tools/ota_pack_tool.sh" ]; then
    echo "Error: ota_pack_tool.sh not found in $WORK_INC_DIR/ota_tools folder!"
    exit 1
fi

if [ -f "$WORK_OLD_DIR/ota_hr_packages/$HR_OTA_PKG_NAME" ] && [ -f "$WORK_NEW_DIR/ota_hr_packages/$HR_OTA_PKG_NAME" ]; then
echo "Execute command: bash [work_inc/ota_tools/ota_pack_tool.sh] -i [$INC_OPTION_TYPE] -old [work_old/ota_hr_packages/$HR_OTA_PKG_NAME] -new [work_new/ota_hr_packages/$HR_OTA_PKG_NAME]"
bash "$WORK_INC_DIR/ota_tools/ota_pack_tool.sh" -i $INC_OPTION_TYPE -old $WORK_OLD_DIR/ota_hr_packages/$HR_OTA_PKG_NAME -new $WORK_NEW_DIR/ota_hr_packages/$HR_OTA_PKG_NAME

echo "Execute command: bash [work_inc/ota_tools/ota_pack_tool.sh] -c clone -d [$WORK_INC_DIR/img_packages]"
bash "$WORK_INC_DIR/ota_tools/ota_pack_tool.sh" -c clone -d $WORK_INC_DIR/img_packages
fi

echo "══════════════════════════════════════════════════════════════════"
echo "          Renaming Horizon OTA inc Package in work_inc"
echo "══════════════════════════════════════════════════════════════════"
echo "Step 12: Copy zip files from work_inc/tools/out/ota_packages to work_inc folder"
if [ -d "$WORK_INC_DIR/ota_tools/out/ota_packages" ]; then
    mkdir -p "$WORK_INC_DIR/ota_packages"
    cp "$WORK_INC_DIR/ota_tools/out/ota_packages"/*.zip "$WORK_INC_DIR/ota_packages/" 2>/dev/null || echo "No zip files found"
    echo "Zip files copied successfully"
else
    echo "Warning: $WORK_INC_DIR/ota_tools/out/ota_packages does not exist, skipping copy"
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
        all_in_one_signed_inc|all_in_one_full_signed_inc|clone)
            echo "Skip rename of $name.zip (It is already a standard file name)"
            continue
            ;;
        asw_inc|bsw_inc|asw_bsw_inc|dataset_inc)
            echo "Rename: $name.zip -> all_in_one_inc.zip"
            [ ! -f "$inc_ota_hr_packages_folder/all_in_one_inc.zip" ] && mv "$zip" "$inc_ota_hr_packages_folder/all_in_one_inc.zip"
            continue
            ;;
    esac
done

echo "══════════════════════════════════════════════════════════════════"
echo "                 Generating Bosch Plaintext OTA Inc Package"
echo "══════════════════════════════════════════════════════════════════"

echo "Step 15: Run command: python3 mk_bosch_plaintext_otapkg.py -d [$WORK_INC_DIR]"
if [ ! -f "$WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_plaintext_otapkg.py" ]; then
    echo "Error: mk_bosch_plaintext_otapkg.py not found!"
    exit 1
fi
python3 $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_plaintext_otapkg.py -d $WORK_INC_DIR
if [ $? -ne 0 ]; then
    echo "Error: mk_bosch_plaintext_otapkg.py run failed!"
    exit 1
fi

if [[ "$SEC_TYPE" == "dummy" ]]; then

    echo "══════════════════════════════════════════════════════════════════"
    echo "                 Generating Bosch Dummy Secure OTA Inc Container"
    echo "══════════════════════════════════════════════════════════════════"
    
    if [[ "$OTAPKG_TYPE" == "full_signed" ]] || [[ "$OTAPKG_TYPE" == "sys_signed" ]]; then
        echo "create Bosch Dummy Secure OTA Inc Container based on signed plaintext package, since the OTAPKG_TYPE is $OTAPKG_TYPE"
        echo "Step 16: Run command: python3 mk_bosch_dummy_ota_container.py -i [$WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed_inc] -dh [$WORK_OTA_BOSCH_PACK_TOOL_DIR] -o [$WORK_OTA_BOSCH_CONTAINER_DIR/dummy_sec]"
        if [ ! -f "$WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_dummy_ota_container.py" ]; then
            echo "Error: mk_bosch_dummy_ota_container.py not found!"
            exit 1
        fi
        python3 $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_dummy_ota_container.py -i $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed_inc -dh $WORK_OTA_BOSCH_PACK_TOOL_DIR -o $WORK_OTA_BOSCH_CONTAINER_DIR/dummy_sec
        if [ $? -ne 0 ]; then
            echo "Error: mk_bosch_dummy_ota_container.py run failed!"
            exit 1
        fi
    else
        echo "create Bosch Dummy Secure OTA Inc Container based on unsigned plaintext package, since the OTAPKG_TYPE is $OTAPKG_TYPE"
        echo "Step 16: Run command: python3 mk_bosch_dummy_ota_container.py -i [$WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/unsigned_inc] -dh [$WORK_OTA_BOSCH_PACK_TOOL_DIR] -o [$WORK_OTA_BOSCH_CONTAINER_DIR/dummy_sec]"
        if [ ! -f "$WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_dummy_ota_container.py" ]; then
            echo "Error: mk_bosch_dummy_ota_container.py not found!"
            exit 1
        fi
        python3 $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_dummy_ota_container.py -i $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/unsigned_inc -dh $WORK_OTA_BOSCH_PACK_TOOL_DIR -o $WORK_OTA_BOSCH_CONTAINER_DIR/dummy_sec
        if [ $? -ne 0 ]; then
            echo "Error: mk_bosch_dummy_ota_container.py run failed!"
            exit 1
        fi
    fi
fi

if [[ "$SEC_TYPE" == "true" ]]; then

    echo "══════════════════════════════════════════════════════════════════"
    echo "                Searching KMS script (WRAPPER) absolute path "
    echo "══════════════════════════════════════════════════════════════════"
    # Set the starting directory (the directory where the current script is located)
    SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE}")" && pwd)"
    SEARCH_ROOT="$SCRIPT_DIR"
    
    # Search upward for a specified number of levels (e.g., 4 or 6 levels)
    LAYERS=6 
    
    # Recursively move up
    for ((i=0; i<LAYERS; i++)); do
        SEARCH_ROOT="$(dirname "$SEARCH_ROOT")"
    done
    
    # Search for the target path
    FOUND_PATH=$(find "$SEARCH_ROOT" -type d -path "*/system/security/kms/script" 2>/dev/null | head -n 1)
    
    if [[ -z "$FOUND_PATH" ]]; then
        echo "[ERROR] system/security/kms/script directory not found under $SEARCH_ROOT!"
        exit 1
    fi
    
    WRAPPER_DIR_ABSOLUTE_PATH=$(realpath "$FOUND_PATH")
    echo "[SUCCESS] Found KMS script (WRAPPER) directory: $WRAPPER_DIR_ABSOLUTE_PATH"

    echo "══════════════════════════════════════════════════════════════════"
    echo "                 Generating Bosch Secure OTA Inc Container"
    echo "══════════════════════════════════════════════════════════════════"

    mkdir -p "$WORK_OTA_BOSCH_CONTAINER_DIR/sec"
    
    if [[ "$OTAPKG_TYPE" == "full_signed" ]] || [[ "$OTAPKG_TYPE" == "sys_signed" ]]; then
        echo "create Bosch Secure OTA Inc Container based on signed plaintext package, since the OTAPKG_TYPE is $OTAPKG_TYPE"
        echo "Step 16: Run command: python3 mk_bosch_secure_ota_container.py -d [$WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed_inc] -w [$WRAPPER_DIR_ABSOLUTE_PATH]"
        if [ ! -f "$WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_secure_ota_container.py" ]; then
            echo "Error: mk_bosch_secure_ota_container.py not found!"
            exit 1
        fi
        python3 $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_secure_ota_container.py -d $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed_inc -w $WRAPPER_DIR_ABSOLUTE_PATH
        if [ $? -ne 0 ]; then
            echo "Error: mk_bosch_secure_ota_container.py run failed!"
            exit 1
        fi
        mv $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed_inc/update_enc_signed.zip $WORK_OTA_BOSCH_CONTAINER_DIR/sec/update_enc_signed.zip
        exit 1
        echo "Secure container file copied from $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/signed_inc to $WORK_OTA_BOSCH_CONTAINER_DIR/sec"
    else
        echo "create Bosch Secure OTA Inc Container based on unsigned plaintext package, since the OTAPKG_TYPE is $OTAPKG_TYPE"
        echo "Step 16: Run command: python3 mk_bosch_secure_ota_container.py -d [$WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/unsigned_inc] -w [$WRAPPER_DIR_ABSOLUTE_PATH]"
        if [ ! -f "$WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_secure_ota_container.py" ]; then
            echo "Error: mk_bosch_secure_ota_container.py not found!"
            exit 1
        fi
        python3 $WORK_OTA_BOSCH_PACK_TOOL_DIR/mk_bosch_secure_ota_container.py -d $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/unsigned_inc -w $WRAPPER_DIR_ABSOLUTE_PATH
        if [ $? -ne 0 ]; then
            echo "Error: mk_bosch_secure_ota_container.py run failed!"
            exit 1
        fi
        mv $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/unsigned_inc/update_enc_signed.zip $WORK_OTA_BOSCH_CONTAINER_DIR/sec/update_enc_signed.zip
        exit 1
        echo "Secure container file copied from $WORK_OTA_BOSCH_PLAINTEXT_PKG_DIR/unsigned_inc to $WORK_OTA_BOSCH_CONTAINER_DIR/sec"
    fi
fi

echo "══════════════════════════════════════════════════════════════════"
echo "                    All steps completed"
echo "══════════════════════════════════════════════════════════════════"