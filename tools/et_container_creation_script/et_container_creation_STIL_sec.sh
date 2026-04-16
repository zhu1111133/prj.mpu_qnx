#!/bin/bash
set -e

# Default values
INPUT_IMG_PATH=""
BASE_ET_TMP_PATH="ET_GEN_TMP/"
BASE_STIL_TMP_PATH="STIL_GEN_TMP/"
TMP_CONTAINER_TEST="Container_test_folder/"
TMP_ET_PATH="ET_GEN_TMP/img_packages"
TMP_STIL_PATH="STIL_GEN_TMP/img_packages"
FLASHED_OUT_IMG_PATH="flashed_output"
CONFIG_PATH=""
SHOW_HELP=false
FLASH_TYPE_ENABLE="1Box"
CLEAN=true

# Parse command line arguments
while [[ $# -gt 0 ]]; do
    case $1 in
        -i|--input_ET)
            INPUT_ET_IMG_PATH="$2"
            shift 2
            ;;
        -s|--input_STIL)
            INPUT_STIL_IMG_PATH="$2"
            shift 2
            ;;
        -o|--output)
            FLASHED_OUT_IMG_PATH="$2"
            shift 2
            ;;
        -c|--config)
            CONFIG_PATH="$2"
            shift 2
            ;;
        -t|--flash_type)
            FLASH_TYPE_ENABLE="$2"
            shift 2
            ;;
        -b|--secure)
            SECURE="$2"
            shift 2
            ;;
        -n|--no-force_clean)
            CLEAN="false"
            shift
            ;;
        -h|--help)
            SHOW_HELP=true
            shift
            ;;
        *)
            shift
            ;;
    esac
done

# Help message
if [ "$SHOW_HELP" = true ]; then
    cat << EOF
Usage: $0 [OPTIONS]

Desc: Generate and flash embedded system images with configuration

OPTIONS:
    -i, --input_ET PATH         Input ET image directory path (required)
    -s, --input_STIL PATH       Input STIL image directory path (required)
    -o, --output PATH        Output directory (default: flashed_output)
    -c, --config PATH        User configuration file path
    -t, --flash_type TYPE    Flash type: 1Box or 2Box (default: 1Box)
    -f, --no_force_clean        Clean output directory before flashing (true/false, default: true)
    -h, --help               Show this help message

EXAMPLES: where input/img_packages.tar.gz
    And is side we have 
    -input/img_packages/HSM_FW.img                        input/img_packages/MCU_J6B_MPC4_2B_B0_V1.0_nose.img  input/img_packages/bsw.img           input/img_packages/optee.img
    -input/img_packages/HSM_FW_L0.img                     input/img_packages/SBL.img                           input/img_packages/calib.img         input/img_packages/spl.img
    -input/img_packages/IVF.img                           input/img_packages/SBL_nose.img                      input/img_packages/fpt.img           input/img_packages/spl_nose.img
    -input/img_packages/IVF_L0.img                        input/img_packages/SBL_ohp.img                       input/img_packages/fpt_L0.img        input/img_packages/system.img
    -input/img_packages/IVF_nose.img                      input/img_packages/acore_cfg.img                     input/img_packages/fpt_nose.img      input/img_packages/system_verity.img
    -input/img_packages/MCU.img                           input/img_packages/asw.img                           input/img_packages/gpt_backup.img    input/img_packages/uboot.img
    -input/img_packages/MCU_J6B_MPC4_1B_B0_V1.0.img       input/img_packages/basesystem.img                    input/img_packages/gpt_main.img      input/img_packages/vbmeta.img
    -input/img_packages/MCU_J6B_MPC4_1B_B0_V1.0_nose.img  input/img_packages/bl31.img                          input/img_packages/keyimage.img
    -input/img_packages/MCU_J6B_MPC4_2B_B0_V1.0.img       input/img_packages/boot.img                          input/img_packages/keyimage_ohp.img
          And where config/*.xml
    Customer.xml  Flashcontainer_32MB_NOR.xml  Flashcontainer_8GB_EMMC.xml
    $0 -i ./input/img_packages.tar.gz
    $0 -i ./input/img_packages.tar.gz -o ./output_2box -c config/ -t 2Box -n
    $0 -i ./output2/img_packages.tar.gz -o ./flashed_output_2box -c config/ -t 2Box -n
EOF
    exit 0
fi

# Validate ET and STIL required arguments
if [ -z "$INPUT_ET_IMG_PATH" ]; then
    echo "Error: Input ET image path is required (-i/--input_ET)"
    exit 1
fi
if [ ! -f "$INPUT_ET_IMG_PATH" ]; then
    echo "Error: Input ET image file not found: $INPUT_ET_IMG_PATH"
    exit 1
fi

if [ -z "$INPUT_STIL_IMG_PATH" ]; then
    echo "Error: Input STIL image path is required (-s/--input_STIL)"
    exit 1
fi
if [ ! -f "$INPUT_STIL_IMG_PATH" ]; then
    echo "Error: Input STIL image file not found: $INPUT_STIL_IMG_PATH"
    exit 1
fi

#extract ET image packages
mkdir -p $TMP_ET_PATH/
if [ -z "$TMP_ET_PATH" ] || [ "$TMP_ET_PATH" = "/" ]; then
    echo "Error: Invalid TMP_ET_PATH: $TMP_ET_PATH"
    exit 1
fi
if [ $CLEAN ] ; then rm -rf "$TMP_ET_PATH" ; fi
# tar -xzf $INPUT_ET_IMG_PATH -C $BASE_ET_TMP_PATH/
if [ -f "$INPUT_ET_IMG_PATH" ] ; then
    # Input is a tar.gz file, extract it
    echo "Extracting tar.gz: $INPUT_ET_IMG_PATH"
    tar -xzf "$INPUT_ET_IMG_PATH" -C $BASE_ET_TMP_PATH/
    IMG_ET_PACKAGES_DIR="$(find $BASE_ET_TMP_PATH/ -name img_packages.tar.gz)"
    # extract the first time if instead  of folder img_packages we have the img_packages.tar.gz
    # extract again 
    if [ -f "$IMG_ET_PACKAGES_DIR" ] && [ ! -d "$TMP_ET_PATH" ]; then
        # img_packages.tar.gz exists in the directory, extract it
        echo "Found img_packages.tar.gz in $INPUT_ET_IMG_PATH, extracting..."
        tar -xzf "${IMG_ET_PACKAGES_DIR}" -C "$BASE_ET_TMP_PATH/"
        echo "Extracted to: $BASE_ET_TMP_PATH/"
    fi 
fi

#extract STIL image packages
mkdir -p $TMP_STIL_PATH/
if [ -z "$TMP_STIL_PATH" ] || [ "$TMP_STIL_PATH" = "/" ]; then
    echo "Error: Invalid TMP_STIL_PATH: $TMP_STIL_PATH"
    exit 1
fi
if [ $CLEAN ] ; then rm -rf "$TMP_STIL_PATH" ; fi
# tar -xzf $INPUT_STIL_IMG_PATH -C $BASE_STIL_TMP_PATH/
if [ -f "$INPUT_STIL_IMG_PATH" ] ; then
    # Input is a tar.gz file, extract it
    echo "Extracting tar.gz: $INPUT_STIL_IMG_PATH"
    unzip "$INPUT_STIL_IMG_PATH" -d $BASE_STIL_TMP_PATH/
    IMG_STIL_PACKAGES_DIR="$(find $BASE_STIL_TMP_PATH/ -name img_packages.tar.gz)"
    # extract the first time if instead  of folder img_packages we have the img_packages.tar.gz
    # extract again 
    if [ -f "$IMG_STIL_PACKAGES_DIR" ] && [ ! -d "$TMP_STIL_PATH" ]; then
        # img_packages.tar.gz exists in the directory, extract it
        echo "Found img_packages.tar.gz in $INPUT_STIL_IMG_PATH, extracting..."
        tar -xzf "${IMG_STIL_PACKAGES_DIR}" -C "$BASE_STIL_TMP_PATH/"
        echo "Extracted to: $BASE_STIL_TMP_PATH/"
    fi 
fi

# Validate flash type
if [[ ! "$FLASH_TYPE_ENABLE" =~ ^(1Box|2Box)$ ]]; then
    echo "Error: Invalid flash type. Must be 1Box or 2Box"
    exit 1
fi

# Display configuration
echo "========================================="
echo "Image Flashing Configuration"
echo "========================================="
echo "TMP_PATH:        $TMP_PATH"
echo "FLASHED_OUT_IMG_PATH:  $FLASHED_OUT_IMG_PATH"
echo "CONFIG_PATH:           ${CONFIG_PATH:-None}"
echo "CLEAN:                 $CLEAN"
echo "FLASH_TYPE_ENABLE:     $FLASH_TYPE_ENABLE"
echo "========================================="
echo ""

# Create output directory
if [ -z "$FLASHED_OUT_IMG_PATH" ] || [ "$FLASHED_OUT_IMG_PATH" = "/" ]; then
    echo "Error: Invalid FLASHED_OUT_IMG_PATH: $FLASHED_OUT_IMG_PATH"
    exit 1
fi
if [ $CLEAN ] ; then rm -rf "$FLASHED_OUT_IMG_PATH" ; fi # to avoid remove 
mkdir -p "$FLASHED_OUT_IMG_PATH"

# Determine MCU,Static_config and Calib flash types based on FLASH_TYPE_ENABLE
echo "Processing image: $TMP_PATH (Type: $FLASH_TYPE_ENABLE)"
if [[ "$FLASH_TYPE_ENABLE" == "1Box" ]]; then
    if [[ "$SECURE" == "true" ]]; then
        BANK_FPT="fpt_L0.img"
        BANK_IVF="IVF_L0.img"
        BANK_HSM="HSM_FW_L0.img"
        BANK_SBL="SBL.img"
        BANK_SPL="spl.img"
        BANK_A_MCU_FLASH_TYPE="MCU_J6B_MPC4_1BB_B2_V1.0.img"
        BANK_B_MCU_FLASH_TYPE=$BANK_A_MCU_FLASH_TYPE
        BANK_STATIC_CONFIG="static_config_J6B_MPC4_1BB_B2_V1.0.img"
        BANK_CALIB="calib_static.img"
        echo "Using 1Box configuration"
    else
        BANK_FPT="fpt_nose.img"
        BANK_IVF="IVF.img"
        BANK_SBL="SBL_nose.img"
        BANK_SPL="spl_nose.img"
        BANK_A_MCU_FLASH_TYPE="MCU_J6B_MPC4_1B_B0_V1.0_nose.img"
        BANK_B_MCU_FLASH_TYPE=$BANK_A_MCU_FLASH_TYPE
        BANK_STATIC_CONFIG="static_config_J6B_MPC4_1B_B0_V1.0_nose.img"
        BANK_CALIB="calib_static.img"
        echo "Using 1Box configuration without secure"
    fi
elif [[ "$FLASH_TYPE_ENABLE" == "2Box" ]]; then
    if [[ "$SECURE" == "true" ]]; then
        BANK_FPT="fpt_L0.img"
        BANK_IVF="IVF_L0.img"
        BANK_HSM="HSM_FW_L0.img"
        BANK_SBL="SBL.img"
        BANK_SPL="spl.img"
        BANK_A_MCU_FLASH_TYPE="MCU_J6B_MPC4_2BB_B2_V1.0.img"
        BANK_B_MCU_FLASH_TYPE=$BANK_A_MCU_FLASH_TYPE
        BANK_STATIC_CONFIG="static_config_J6B_MPC4_2BB_B2_V1.0.img"
        BANK_CALIB="calib.img"
        echo "Using 2Box configuration"
    else
        BANK_FPT="fpt_nose.img"
        BANK_IVF="IVF.img"
        BANK_SBL="SBL_nose.img"
        BANK_SPL="spl_nose.img"
        BANK_A_MCU_FLASH_TYPE="MCU_J6B_MPC4_2BB_B2_V1.0_nose.img"
        BANK_B_MCU_FLASH_TYPE=$BANK_A_MCU_FLASH_TYPE
        BANK_STATIC_CONFIG="static_config_J6B_MPC4_2BB_B2_V1.0_nose.img"
        BANK_CALIB="calib.img"
        echo "Using 2Box configuration without secure"
    fi
else 
    echo "Error: Flash type must be 1Box or 2Box"
    exit 1
fi

# Rename STIL image files to Bank B naming convention (_B suffix)
echo "Renaming STIL image files with _B suffix..."
mv "${TMP_STIL_PATH}/keyimage.img"   "${TMP_STIL_PATH}/keyimage_B.img"
if [[ "$SECURE" == "true" ]]; then
    mv "${TMP_STIL_PATH}/HSM_FW_L0.img"   "${TMP_STIL_PATH}/HSM_FW_L0_B.img"
    mv "${TMP_STIL_PATH}/SBL.img"         "${TMP_STIL_PATH}/SBL_B.img"
    mv "${TMP_STIL_PATH}/spl.img"         "${TMP_STIL_PATH}/spl_B.img"
    mv "${TMP_STIL_PATH}/${BANK_B_MCU_FLASH_TYPE}" "${TMP_STIL_PATH}/${BANK_B_MCU_FLASH_TYPE%.img}_B.img"
else
    mv "${TMP_STIL_PATH}/SBL_nose.img"   "${TMP_STIL_PATH}/SBL_nose_B.img"
    mv "${TMP_STIL_PATH}/spl_nose.img"   "${TMP_STIL_PATH}/spl_nose_B.img"
    mv "${TMP_STIL_PATH}/${BANK_B_MCU_FLASH_TYPE}" "${TMP_STIL_PATH}/${BANK_B_MCU_FLASH_TYPE%.img}_B.img"
fi
mv "${TMP_STIL_PATH}/acore_cfg.img"  "${TMP_STIL_PATH}/acore_cfg_B.img"
mv "${TMP_STIL_PATH}/bl31.img"       "${TMP_STIL_PATH}/bl31_B.img"
mv "${TMP_STIL_PATH}/optee.img"      "${TMP_STIL_PATH}/optee_B.img"
mv "${TMP_STIL_PATH}/uboot.img"      "${TMP_STIL_PATH}/uboot_B.img"
mv "${TMP_STIL_PATH}/vbmeta.img"     "${TMP_STIL_PATH}/vbmeta_B.img"
mv "${TMP_STIL_PATH}/boot.img"       "${TMP_STIL_PATH}/boot_B.img"
mv "${TMP_STIL_PATH}/system.img"     "${TMP_STIL_PATH}/system_B.img"
mv "${TMP_STIL_PATH}/basesystem.img" "${TMP_STIL_PATH}/basesystem_B.img"
BANK_B_MCU_FLASH_TYPE="${BANK_B_MCU_FLASH_TYPE%.img}_B.img"
echo "STIL image files renamed successfully"

# Initialize NOR flash image (32MB)
dd if=/dev/zero of="${FLASHED_OUT_IMG_PATH}/nor_flash.img" bs=1M count=32
dd if="${TMP_ET_PATH}/${BANK_FPT}" of="${FLASHED_OUT_IMG_PATH}/nor_flash.img" bs=1K seek=0 conv=notrunc

# Flash IVF images (Bank A and Bank B)
dd if="${TMP_ET_PATH}/${BANK_IVF}" of="${FLASHED_OUT_IMG_PATH}/nor_flash.img" bs=1K seek=32 conv=notrunc
dd if="${TMP_ET_PATH}/${BANK_IVF}" of="${FLASHED_OUT_IMG_PATH}/nor_flash.img" bs=1K seek=64 conv=notrunc

# Flash HSM_FW images (Bank A and Bank B) for secure container
if [[ "$SECURE" == "true" ]]; then
    dd if="${TMP_ET_PATH}/${BANK_HSM}" of="${FLASHED_OUT_IMG_PATH}/nor_flash.img" bs=1K seek=160 conv=notrunc
    dd if="${TMP_STIL_PATH}/${BANK_HSM%.img}_B.img" of="${FLASHED_OUT_IMG_PATH}/nor_flash.img" bs=1K seek=544 conv=notrunc
fi

# Flash Keyimage image (Bank B)
dd if="${TMP_STIL_PATH}/keyimage_B.img" of="${FLASHED_OUT_IMG_PATH}/nor_flash.img" bs=1K seek=960 conv=notrunc

# Flash SBL images (Bank A and Bank B)
dd if="${TMP_ET_PATH}/${BANK_SBL}" of="${FLASHED_OUT_IMG_PATH}/nor_flash.img" bs=1K seek=992 conv=notrunc
dd if="${TMP_STIL_PATH}/${BANK_SBL%.img}_B.img"" of="${FLASHED_OUT_IMG_PATH}/nor_flash.img" bs=1K seek=1760 conv=notrunc

# Flash SPL images (Bank A and Bank B)
dd if="${TMP_ET_PATH}/${BANK_SPL}" of="${FLASHED_OUT_IMG_PATH}/nor_flash.img" bs=1K seek=2528 conv=notrunc
dd if="${TMP_STIL_PATH}/${BANK_SPL%.img}_B.img" of="${FLASHED_OUT_IMG_PATH}/nor_flash.img" bs=1K seek=2912 conv=notrunc

dd if="${TMP_ET_PATH}/$BANK_A_MCU_FLASH_TYPE" of=${FLASHED_OUT_IMG_PATH}/nor_flash.img bs=1K seek=3296 conv=notrunc
dd if="${TMP_STIL_PATH}/$BANK_B_MCU_FLASH_TYPE" of=${FLASHED_OUT_IMG_PATH}/nor_flash.img bs=1K seek=8928 conv=notrunc

dd if="${TMP_ET_PATH}/$BANK_STATIC_CONFIG" of=${FLASHED_OUT_IMG_PATH}/nor_flash.img bs=1K seek=16320 conv=notrunc

dd if="${TMP_ET_PATH}/plant_mode_entry.img" of=${FLASHED_OUT_IMG_PATH}/nor_flash.img bs=1K seek=16352 conv=notrunc

###########################################################
###########################################################
# Initialize EMMC NOR flash image (8GB)
dd if=/dev/zero of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=1M count=7300
dd if="${TMP_ET_PATH}/gpt_main.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=1M seek=0 conv=notrunc

dd if="${TMP_ET_PATH}/acore_cfg.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=5120 conv=fsync
dd if="${TMP_STIL_PATH}/acore_cfg_B.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=9216 conv=fsync

dd if="${TMP_ET_PATH}/bl31.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=13312 conv=fsync
dd if="${TMP_STIL_PATH}/bl31_B.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=17408 conv=fsync

dd if="${TMP_ET_PATH}/optee.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=21504 conv=fsync
dd if="${TMP_STIL_PATH}/optee_B.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=37888 conv=fsync

dd if="${TMP_ET_PATH}/uboot.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=54272 conv=fsync
dd if="${TMP_STIL_PATH}/uboot_B.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=70656 conv=fsync

dd if="${TMP_ET_PATH}/vbmeta.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=87040 conv=fsync
dd if="${TMP_STIL_PATH}/vbmeta_B.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=89088 conv=fsync

dd if="${TMP_ET_PATH}/boot.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=91136 conv=notrunc
dd if="${TMP_STIL_PATH}/boot_B.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=214016 conv=notrunc

dd if="${TMP_ET_PATH}/system.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=336896 conv=notrunc
dd if="${TMP_STIL_PATH}/system_B.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=951296 conv=notrunc

dd if="${TMP_ET_PATH}/basesystem.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=1565696 conv=notrunc
dd if="${TMP_STIL_PATH}/basesystem_B.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=1606656 conv=notrunc

dd if="${TMP_ET_PATH}/asw.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=1647616 conv=notrunc

dd if="${TMP_ET_PATH}/bsw.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=7939072 conv=notrunc

dd if="${TMP_ET_PATH}/$BANK_CALIB" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=14361600 conv=notrunc

dd if="${TMP_ET_PATH}/dataset.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=14363648 conv=notrunc

set -x

# Apply configuration if provided
if [ -n "$CONFIG_PATH" ]; then
    echo "Applying configuration from: $CONFIG_PATH"
    if [ -n "$CONFIG_PATH" ] && [ -f "${CONFIG_PATH}/Customer.xml" ]; then
        cp $CONFIG_PATH/Customer.xml ${FLASHED_OUT_IMG_PATH}/Customer.xml
    fi
    # Generate MD5 checksums for all images
    NOR_32MB_FPT_NOSE_IMAGE_HASH=$(md5sum "${TMP_ET_PATH}/${BANK_FPT}" | awk '{print $1}')

    NOR_32MB_IVF_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/${BANK_IVF}" | awk '{print $1}')
    NOR_32MB_IVF_IMAGE_B_HASH=$(md5sum "${TMP_ET_PATH}/${BANK_IVF}" | awk '{print $1}')

    NOR_32MB_KEY_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/keyimage_B.img" | awk '{print $1}')

    NOR_32MB_SBL_NODE_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/${BANK_SBL}" | awk '{print $1}')
    NOR_32MB_SBL_NODE_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/${BANK_SBL%.img}_B.img" | awk '{print $1}')

    NOR_32MB_SPL_NODE_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/${BANK_SPL}" | awk '{print $1}')
    NOR_32MB_SPL_NODE_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/${BANK_SPL%.img}_B.img" | awk '{print $1}')

    NOR_32MB_MCU_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/${BANK_A_MCU_FLASH_TYPE}" | awk '{print $1}')
    NOR_32MB_MCU_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/${BANK_B_MCU_FLASH_TYPE}" | awk '{print $1}')

    NOR_32MB_STATIC_CONFIG_HASH=$(md5sum "${TMP_ET_PATH}/${BANK_STATIC_CONFIG}" | awk '{print $1}')

    NOR_32MB_PLANT_MODE_ENTRY_HASH=$(md5sum "${TMP_ET_PATH}/plant_mode_entry.img" | awk '{print $1}')

    # Update XML configuration with MD5 checksums
    if [ -n "$CONFIG_PATH" ] && [ -f "${CONFIG_PATH}/Flashcontainer_32MB_NOR.xml" ]; then
        sed -e "s/BANK_FPT_IMAGE/${BANK_FPT}/g" \
            -e "s/BANK_IVF_IMAGE/${BANK_IVF}/g" \
            -e "s/BANK_SBL_IMAGE_A/${BANK_SBL}/g" \
            -e "s/BANK_SBL_IMAGE_B/${BANK_SBL%.img}_B.img/g" \
            -e "s/BANK_SPL_IMAGE_A/${BANK_SPL}/g" \
            -e "s/BANK_SPL_IMAGE_B/${BANK_SPL%.img}_B.img/g" \
            -e "s/BANK_MCU_IMAGE_A/${BANK_A_MCU_FLASH_TYPE}/g" \
            -e "s/BANK_MCU_IMAGE_B/${BANK_B_MCU_FLASH_TYPE}/g" \
            -e "s/BANK_STATIC_CONFIG_IMAGE/${BANK_STATIC_CONFIG}/g" \
            -e "s/32MB_NOR_FPT_NOSE_IMAGE_HASH/${NOR_32MB_FPT_NOSE_IMAGE_HASH}/g" \
            -e "s/32MB_NOR_IVF_IMAGE_A_HASH/${NOR_32MB_IVF_IMAGE_A_HASH}/g" \
            -e "s/32MB_NOR_IVF_IMAGE_B_HASH/${NOR_32MB_IVF_IMAGE_B_HASH}/g" \
            -e "s/32MB_NOR_KEY_IMAGE_B_HASH/${NOR_32MB_KEY_IMAGE_B_HASH}/g" \
            -e "s/32MB_NOR_SBL_NODE_IMAGE_A_HASH/${NOR_32MB_SBL_NODE_IMAGE_A_HASH}/g" \
            -e "s/32MB_NOR_SBL_NODE_IMAGE_B_HASH/${NOR_32MB_SBL_NODE_IMAGE_B_HASH}/g" \
            -e "s/32MB_NOR_SPL_NODE_IMAGE_A_HASH/${NOR_32MB_SPL_NODE_IMAGE_A_HASH}/g" \
            -e "s/32MB_NOR_SPL_NODE_IMAGE_B_HASH/${NOR_32MB_SPL_NODE_IMAGE_B_HASH}/g" \
            -e "s/32MB_NOR_MCU_IMAGE_A_HASH/${NOR_32MB_MCU_IMAGE_A_HASH}/g" \
            -e "s/32MB_NOR_MCU_IMAGE_B_HASH/${NOR_32MB_MCU_IMAGE_B_HASH}/g" \
            -e "s/32MB_NOR_STATIC_CONFIG_HASH/${NOR_32MB_STATIC_CONFIG_HASH}/g" \
            -e "s/32MB_NOR_PLANT_MODE_ENTRY_HASH/${NOR_32MB_PLANT_MODE_ENTRY_HASH}/g" \
            "${CONFIG_PATH}/Flashcontainer_32MB_NOR.xml" > "${FLASHED_OUT_IMG_PATH}/Flashcontainer_32MB_NOR.xml"
            echo "XML configuration updated with checksums"
    fi

    EMMC_8GB_GPT_MAIN_IMAGE_HASH=$(md5sum "${TMP_ET_PATH}/gpt_main.img" | awk '{print $1}')

    EMMC_8GB_ACORECFG_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/acore_cfg.img" | awk '{print $1}')
    EMMC_8GB_ACORECFG_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/acore_cfg_B.img" | awk '{print $1}')

    EMMC_8GB_BL31_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/bl31.img" | awk '{print $1}')
    EMMC_8GB_BL31_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/bl31_B.img" | awk '{print $1}')

    EMMC_8GB_OPTEE_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/optee.img" | awk '{print $1}')
    EMMC_8GB_OPTEE_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/optee_B.img" | awk '{print $1}')

    EMMC_8GB_UBOOT_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/uboot.img" | awk '{print $1}')
    EMMC_8GB_UBOOT_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/uboot_B.img" | awk '{print $1}')

    EMMC_8GB_VBMETA_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/vbmeta.img" | awk '{print $1}')
    EMMC_8GB_VBMETA_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/vbmeta_B.img" | awk '{print $1}')

    EMMC_8GB_BOOT_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/boot.img" | awk '{print $1}')
    EMMC_8GB_BOOT_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/boot_B.img" | awk '{print $1}')

    EMMC_8GB_SYSTEM_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/system.img" | awk '{print $1}')
    EMMC_8GB_SYSTEM_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/system_B.img" | awk '{print $1}')

    EMMC_8GB_BASESYSTEM_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/basesystem.img" | awk '{print $1}')
    EMMC_8GB_BASESYSTEM_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/basesystem_B.img" | awk '{print $1}')

    EMMC_8GB_ASW_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/asw.img" | awk '{print $1}')
    # EMMC_8GB_ASW_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/asw.img" | awk '{print $1}')

    EMMC_8GB_BSW_IMAGE_A_HASH=$(md5sum "${TMP_ET_PATH}/bsw.img" | awk '{print $1}')
    # EMMC_8GB_BSW_IMAGE_B_HASH=$(md5sum "${TMP_STIL_PATH}/bsw.img" | awk '{print $1}')

    EMMC_8GB_CALIB_HASH=$(md5sum "${TMP_ET_PATH}/$BANK_CALIB" | awk '{print $1}')

    EMMC_8GB_DATASET_HASH=$(md5sum "${TMP_ET_PATH}/dataset.img" | awk '{print $1}')

    # Update 8GB EMMC XML configuration with MD5 checksums
    if [ -n "$CONFIG_PATH" ] && [ -f "${CONFIG_PATH}/Flashcontainer_8GB_EMMC.xml" ]; then
        sed -e "s/8G_EMMC_GPT_MAIN_IMAGE_HASH/${EMMC_8GB_GPT_MAIN_IMAGE_HASH}/g" \
            -e "s/8G_EMMC_ACORECFG_IMAGE_A_HASH/${EMMC_8GB_ACORECFG_IMAGE_A_HASH}/g" \
            -e "s/8G_EMMC_ACORECFG_IMAGE_B_HASH/${EMMC_8GB_ACORECFG_IMAGE_B_HASH}/g" \
            -e "s/8G_EMMC_BL31_IMAGE_A_HASH/${EMMC_8GB_BL31_IMAGE_A_HASH}/g" \
            -e "s/8G_EMMC_BL31_IMAGE_B_HASH/${EMMC_8GB_BL31_IMAGE_B_HASH}/g" \
            -e "s/8G_EMMC_OPTEE_IMAGE_A_HASH/${EMMC_8GB_OPTEE_IMAGE_A_HASH}/g" \
            -e "s/8G_EMMC_OPTEE_IMAGE_B_HASH/${EMMC_8GB_OPTEE_IMAGE_B_HASH}/g" \
            -e "s/8G_EMMC_UBOOT_IMAGE_A_HASH/${EMMC_8GB_UBOOT_IMAGE_A_HASH}/g" \
            -e "s/8G_EMMC_UBOOT_IMAGE_B_HASH/${EMMC_8GB_UBOOT_IMAGE_B_HASH}/g" \
            -e "s/8G_EMMC_VBMETA_IMAGE_A_HASH/${EMMC_8GB_VBMETA_IMAGE_A_HASH}/g" \
            -e "s/8G_EMMC_VBMETA_IMAGE_B_HASH/${EMMC_8GB_VBMETA_IMAGE_B_HASH}/g" \
            -e "s/8G_EMMC_BOOT_IMAGE_A_HASH/${EMMC_8GB_BOOT_IMAGE_A_HASH}/g" \
            -e "s/8G_EMMC_BOOT_IMAGE_B_HASH/${EMMC_8GB_BOOT_IMAGE_B_HASH}/g" \
            -e "s/8G_EMMC_SYSTEM_IMAGE_A_HASH/${EMMC_8GB_SYSTEM_IMAGE_A_HASH}/g" \
            -e "s/8G_EMMC_SYSTEM_IMAGE_B_HASH/${EMMC_8GB_SYSTEM_IMAGE_B_HASH}/g" \
            -e "s/8G_EMMC_BASESYSTEM_IMAGE_A_HASH/${EMMC_8GB_BASESYSTEM_IMAGE_A_HASH}/g" \
            -e "s/8G_EMMC_BASESYSTEM_IMAGE_B_HASH/${EMMC_8GB_BASESYSTEM_IMAGE_B_HASH}/g" \
            -e "s/8G_EMMC_ASW_IMAGE_A_HASH/${EMMC_8GB_ASW_IMAGE_A_HASH}/g" \
            -e "s/8G_EMMC_ASW_IMAGE_B_HASH/${EMMC_8GB_ASW_IMAGE_B_HASH}/g" \
            -e "s/8G_EMMC_BSW_IMAGE_A_HASH/${EMMC_8GB_BSW_IMAGE_A_HASH}/g" \
            -e "s/8G_EMMC_BSW_IMAGE_B_HASH/${EMMC_8GB_BSW_IMAGE_B_HASH}/g" \
            -e "s/8G_EMMC_CALIB_HASH/${EMMC_8GB_CALIB_HASH}/g" \
            -e "s/8G_EMMC_DATASET_HASH/${EMMC_8GB_DATASET_HASH}/g" \
            "${CONFIG_PATH}/Flashcontainer_8GB_EMMC.xml" > "${FLASHED_OUT_IMG_PATH}/Flashcontainer_8GB_EMMC.xml"
        echo "8GB EMMC XML configuration updated with checksums"
    fi
fi

#create test container folder for verification
mkdir -p "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}"
cp "${FLASHED_OUT_IMG_PATH}/nor_flash.img"             "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/nor_flash.img"
cp "${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio"         "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/emmc_flash.dataio"
cp "${FLASHED_OUT_IMG_PATH}/Flashcontainer_32MB_NOR.xml" "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/Flashcontainer_32MB_NOR.xml"
cp "${FLASHED_OUT_IMG_PATH}/Flashcontainer_8GB_EMMC.xml" "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/Flashcontainer_8GB_EMMC.xml"

# Copy ET image files used during container creation
echo "Copying ET image files to test folder..."
cp "${TMP_ET_PATH}/${BANK_FPT_IMAGE}"            "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/${BANK_IVF_IMAGE}"                 "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/${BANK_SBL_IMAGE_A}"            "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/${BANK_SPL_IMAGE_A}"            "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/${BANK_MCU_IMAGE_A}" "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/${BANK_STATIC_CONFIG}"   "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/plant_mode_entry.img"    "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/gpt_main.img"            "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/acore_cfg.img"           "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/bl31.img"                "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/optee.img"               "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/uboot.img"               "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/vbmeta.img"              "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/boot.img"                "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/system.img"              "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/basesystem.img"          "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/asw.img"                 "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/bsw.img"                 "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/${BANK_CALIB}"           "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/dataset.img"             "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true

# Copy STIL (Bank B) image files used during container creation
echo "Copying STIL image files to test folder..."
cp "${TMP_STIL_PATH}/IVF_B.img"             "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/keyimage_B.img"        "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/SBL_nose_B.img"        "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/spl_nose_B.img"        "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/${BANK_B_MCU_FLASH_TYPE}" "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/acore_cfg_B.img"       "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/bl31_B.img"            "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/optee_B.img"           "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/uboot_B.img"           "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/vbmeta_B.img"          "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/boot_B.img"            "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/system_B.img"          "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/basesystem_B.img"      "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/" 2>/dev/null || true
echo "Image files copied to: ${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}"

# Run flash container verification and store output in log files
echo "Running flash container verification..."
NOR_LOG="${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/compare_NOR_32MB.log"
EMMC_LOG="${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/compare_EMMC_8GB.log"

python3 tools/et_container_creation_script/compare_nor_emmc_flash_container.py \
    "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/Flashcontainer_32MB_NOR.xml" \
    "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/nor_flash.img" \
    --dir "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}" \
    2>&1 | tee "${NOR_LOG}"
echo "NOR verification log saved to: ${NOR_LOG}"

python3 tools/et_container_creation_script/compare_nor_emmc_flash_container.py \
    "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/Flashcontainer_8GB_EMMC.xml" \
    "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}/emmc_flash.dataio" \
    --dir "${FLASHED_OUT_IMG_PATH}/${TMP_CONTAINER_TEST}" \
    2>&1 | tee "${EMMC_LOG}"
echo "EMMC verification log saved to: ${EMMC_LOG}"

# Create tar.gz archives
echo "Creating tar.gz archives..."
cd "${FLASHED_OUT_IMG_PATH}"
tar -czf "NOR_Flash_container.tar.gz" \
    "nor_flash.img"
rm -rf nor_flash.img

if [ $? -eq 0 ]; then
    echo "✓ NOR_Flash_container.tar.gz created successfully"
else
    echo "✗ Error creating NOR_Flash_container.tar.gz"
    exit 1
fi

# Create EMMC Flash container
tar -czf "EMMC_Flash_container.tar.gz" \
    "emmc_flash.dataio" 

if [ $? -eq 0 ]; then
    echo "✓ EMMC_Flash_container.tar.gz created successfully"
else
    echo "✗ Error creating EMMC_Flash_container.tar.gz"
    exit 1
fi
rm -rf emmc_flash.dataio

echo "========================================="
echo "Image flashing completed successfully!"
echo "Output Archives:"
echo "        ${FLASHED_OUT_IMG_PATH}/NOR_Flash_container.tar.gz"
echo "        ${FLASHED_OUT_IMG_PATH}/EMMC_Flash_container.tar.gz"
echo "        ${FLASHED_OUT_IMG_PATH}/Customer.xml"
echo "        ${FLASHED_OUT_IMG_PATH}/Flashcontainer_32MB_NOR.xml"
echo "        ${FLASHED_OUT_IMG_PATH}/Flashcontainer_8GB_EMMC.xml"
echo "========================================="