#!/bin/bash
set -e

# Default values
INPUT_IMG_PATH=""
BASE_ET_TMP_PATH="ET_GEN_TMP/"
BASE_STIL_TMP_PATH="STIL_GEN_TMP/"
BASE_CSW_TMP_PATH="CSW_GEN_TMP/"
TMP_CONTAINER_TEST="Container_test_folder/"
TMP_ET_PATH="ET_GEN_TMP/img_packages"
TMP_STIL_PATH="STIL_GEN_TMP/img_packages"
TMP_CSW_PATH="CSW_GEN_TMP/img_packages"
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
        -e|--input_CSW)
            INPUT_CSW_IMG_PATH="$2"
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

# Extract image packages from a .tar.gz or .zip archive into base_tmp_path.
# If the archive contains a nested img_packages.tar.gz, that is extracted too.
# Usage: extract_img_packages <input_file> <base_tmp_path> <tmp_path>
extract_img_packages() {
    local input_file="$1"
    local base_tmp_path="$2"
    local tmp_path="$3"

    if [ -z "$tmp_path" ] || [ "$tmp_path" = "/" ]; then
        echo "Error: Invalid tmp_path: $tmp_path"
        exit 1
    fi

    mkdir -p "$tmp_path/"
    if [ $CLEAN ] ; then rm -rf "$tmp_path" ; fi

    if [ -f "$input_file" ]; then
        if [[ "$input_file" == *.tar.gz ]] || [[ "$input_file" == *.tgz ]]; then
            echo "Extracting tar.gz: $input_file"
            tar -xzf "$input_file" -C "$base_tmp_path/"
        elif [[ "$input_file" == *.zip ]]; then
            echo "Extracting zip: $input_file"
            unzip "$input_file" -d "$base_tmp_path/"

        else
            echo "Error: Unsupported file type for: $input_file (expected .tar.gz or .zip)"
            exit 1
        fi

        # If extraction produced a nested img_packages.tar.gz instead of the folder, extract it too
        local img_packages_dir
        img_packages_dir="$(find "$base_tmp_path/" -name img_packages.tar.gz)"
        if [ -f "$img_packages_dir" ] && [ ! -d "$tmp_path" ]; then
            echo "Found img_packages.tar.gz in $input_file, extracting..."
            tar -xzf "${img_packages_dir}" -C "$base_tmp_path/"
            echo "Extracted to: $base_tmp_path/"
        fi

        # If extraction produced a STIL_IMG.zip, extract it and copy asw.img to img_packages
        local stil_img_zip
        stil_img_zip="$(find "$base_tmp_path/" -name STIL_IMG.zip | head -1)"
        if [ -f "$stil_img_zip" ]; then
            echo "Found STIL_IMG.zip, extracting..."
            unzip -o "$stil_img_zip" -d "$base_tmp_path/"
            echo "Extracted STIL_IMG.zip to: $base_tmp_path/"
            if [ -f "$base_tmp_path/STIL_IMG/asw.img" ]; then
                echo "Copying STIL_IMG/asw.img to $tmp_path/"
                cp "$base_tmp_path/STIL_IMG/asw.img" "$tmp_path/"
                echo "Copied asw.img to: $tmp_path/"
            else
                echo "Warning: STIL_IMG/asw.img not found after extracting STIL_IMG.zip"
            fi
        fi
    fi
}

#extract ET image packages
extract_img_packages "$INPUT_ET_IMG_PATH" "$BASE_ET_TMP_PATH" "$TMP_ET_PATH"

#extract STIL image packages
extract_img_packages "$INPUT_STIL_IMG_PATH" "$BASE_STIL_TMP_PATH" "$TMP_STIL_PATH"

#extract CSW image packages
if [ -n "$INPUT_CSW_IMG_PATH" ]; then
    extract_img_packages "$INPUT_CSW_IMG_PATH" "$BASE_CSW_TMP_PATH" "$TMP_CSW_PATH"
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
        BANK_A_MCU_FLASH_TYPE="MCU_J6B_MPC4_1BB_C0_V1.0.img"
        BANK_B_MCU_FLASH_TYPE=$BANK_A_MCU_FLASH_TYPE
        BANK_STATIC_CONFIG="static_config_J6B_MPC4_1BB_C0_V1.0.img"
        BANK_CALIB="calib_static.img"
        echo "Using 1Box configuration"
    else
        BANK_FPT="fpt_nose.img"
        BANK_IVF="IVF.img"
        BANK_SBL="SBL_nose.img"
        BANK_SPL="spl_nose.img"
        BANK_A_MCU_FLASH_TYPE="MCU_J6B_MPC4_1BB_C0_V1.0_nose.img"
        BANK_B_MCU_FLASH_TYPE=$BANK_A_MCU_FLASH_TYPE
        BANK_STATIC_CONFIG="static_config_J6B_MPC4_1BB_C0_V1.0_nose.img"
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
        BANK_A_MCU_FLASH_TYPE="MCU_J6B_MPC4_2BB_C0_V1.0.img"
        BANK_B_MCU_FLASH_TYPE=$BANK_A_MCU_FLASH_TYPE
        BANK_STATIC_CONFIG="static_config_J6B_MPC4_2BBC0_NIAASN_V1.0.img"
        BANK_CALIB="calib.img"
        echo "Using 2Box configuration"
    else
        BANK_FPT="fpt_nose.img"
        BANK_IVF="IVF.img"
        BANK_SBL="SBL_nose.img"
        BANK_SPL="spl_nose.img"
        BANK_A_MCU_FLASH_TYPE="MCU_J6B_MPC4_2BB_C0_V1.0_nose.img"
        BANK_B_MCU_FLASH_TYPE=$BANK_A_MCU_FLASH_TYPE
        BANK_STATIC_CONFIG="static_config_J6B_MPC4_2BBC0_NIAASN_V1.0_nose.img"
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
mv "${TMP_STIL_PATH}/asw.img" "${TMP_STIL_PATH}/asw_B.img"
BANK_B_MCU_FLASH_TYPE="${BANK_B_MCU_FLASH_TYPE%.img}_B.img"
echo "STIL image files renamed successfully"

# Copy static image files from the script directory into the ET package folder
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
echo "Copying plant_mode_entry.img and asw.img from ${SCRIPT_DIR} to ${TMP_ET_PATH}..."
cp "${SCRIPT_DIR}/plant_mode_entry.img" "${TMP_ET_PATH}/"
if [ -f "${TMP_CSW_PATH}/asw.img" ]; then
    cp "${TMP_CSW_PATH}/asw.img"              "${TMP_ET_PATH}/"
fi
echo "Static image files copied successfully"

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
dd if="${TMP_STIL_PATH}/${BANK_SBL%.img}_B.img" of="${FLASHED_OUT_IMG_PATH}/nor_flash.img" bs=1K seek=1760 conv=notrunc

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
dd if="${TMP_STIL_PATH}/asw_B.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=4793344 conv=notrunc

dd if="${TMP_ET_PATH}/bsw.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=7939072 conv=notrunc

dd if="${TMP_ET_PATH}/$BANK_CALIB" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=14361600 conv=notrunc

dd if="${TMP_ET_PATH}/dataset.img" of="${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio" bs=512 seek=14363648 conv=notrunc

# ─────────────────────────────────────────────────────────────────────────────
# Generate a new Flashcontainer_32MB_NOR.xml from scratch.
# Filenames and MD5 sums are resolved at runtime; start/end addresses are
# taken from the reference Flashcontainer_32MB_NOR.xml.
# ─────────────────────────────────────────────────────────────────────────────
generate_nor_xml() {
    local output_file="$1"
    local et_path="$2"
    local stil_path="$3"

    local sbl_b="${BANK_SBL%.img}_B.img"
    local spl_b="${BANK_SPL%.img}_B.img"
    local hsm_b HSM_SESSIONS

    local md5_fpt md5_ivf_a md5_ivf_b md5_key_b
    local md5_sbl_a md5_sbl_b md5_spl_a md5_spl_b
    local md5_mcu_a md5_mcu_b md5_static md5_plant
    local md5_hsm_a md5_hsm_b

    md5_fpt=$(md5sum "${et_path}/${BANK_FPT}" 2>/dev/null | awk '{print $1}')
    md5_ivf_a=$(md5sum "${et_path}/${BANK_IVF}" 2>/dev/null | awk '{print $1}')
    md5_ivf_b=${md5_ivf_a}
    md5_key_b=$(md5sum "${stil_path}/keyimage_B.img" 2>/dev/null | awk '{print $1}')
    md5_sbl_a=$(md5sum "${et_path}/${BANK_SBL}" 2>/dev/null | awk '{print $1}')
    md5_sbl_b=$(md5sum "${stil_path}/${sbl_b}" 2>/dev/null | awk '{print $1}')
    md5_spl_a=$(md5sum "${et_path}/${BANK_SPL}" 2>/dev/null | awk '{print $1}')
    md5_spl_b=$(md5sum "${stil_path}/${spl_b}" 2>/dev/null | awk '{print $1}')
    md5_mcu_a=$(md5sum "${et_path}/${BANK_A_MCU_FLASH_TYPE}" 2>/dev/null | awk '{print $1}')
    md5_mcu_b=$(md5sum "${stil_path}/${BANK_B_MCU_FLASH_TYPE}" 2>/dev/null | awk '{print $1}')
    md5_static=$(md5sum "${et_path}/${BANK_STATIC_CONFIG}" 2>/dev/null | awk '{print $1}')
    md5_plant=$(md5sum "${et_path}/plant_mode_entry.img" 2>/dev/null | awk '{print $1}')

    HSM_SESSIONS=""
    if [[ "$SECURE" == "true" ]]; then
        hsm_b="${BANK_HSM%.img}_B.img"
        md5_hsm_a=$(md5sum "${et_path}/${BANK_HSM}" 2>/dev/null | awk '{print $1}')
        md5_hsm_b=$(md5sum "${stil_path}/${hsm_b}" 2>/dev/null | awk '{print $1}')
        HSM_SESSIONS="
      <SESSION name=\"HSM_image_a\" isCertificate=\"False\">
        <BUILD-ARTEFACT>${BANK_HSM}</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00028000</TARGET-START-ADR>
        <TARGET-END-ADR>0x00088000</TARGET-END-ADR>
        <MD5SUM>${md5_hsm_a}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>

      <SESSION name=\"HSM_image_b\" isCertificate=\"False\">
        <BUILD-ARTEFACT>${hsm_b}</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00088000</TARGET-START-ADR>
        <TARGET-END-ADR>0x000e8000</TARGET-END-ADR>
        <MD5SUM>${md5_hsm_b}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>"
    fi

    cat > "$output_file" << XMLEOF_NOR
<FLASH_INFO>

  <MC-TYPES>
    <MC-TYPE flashdeviceId="0x01" name="MCU_APPLICATION">

      <SESSION name="fpt_nose_image" isCertificate="False">
        <BUILD-ARTEFACT>${BANK_FPT}</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x0</TARGET-START-ADR>
        <TARGET-END-ADR>0x00008000</TARGET-END-ADR>
        <MD5SUM>${md5_fpt}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>

      <SESSION name="IVF_image_a" isCertificate="False">
        <BUILD-ARTEFACT>${BANK_IVF}</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00008000</TARGET-START-ADR>
        <TARGET-END-ADR>0x00010000</TARGET-END-ADR>
        <MD5SUM>${md5_ivf_a}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>

      <SESSION name="IVF_image_b" isCertificate="False">
        <BUILD-ARTEFACT>${BANK_IVF}</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00010000</TARGET-START-ADR>
        <TARGET-END-ADR>0x00018000</TARGET-END-ADR>
        <MD5SUM>${md5_ivf_b}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>
${HSM_SESSIONS}

      <SESSION name="KeyImage_B" isCertificate="False">
        <BUILD-ARTEFACT>keyimage_B.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x000f0000</TARGET-START-ADR>
        <TARGET-END-ADR>0x000f8000</TARGET-END-ADR>
        <MD5SUM>${md5_key_b}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>

      <SESSION name="SBL_nose_image_a" isCertificate="False">
        <BUILD-ARTEFACT>${BANK_SBL}</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x000f8000</TARGET-START-ADR>
        <TARGET-END-ADR>0x001b8000</TARGET-END-ADR>
        <MD5SUM>${md5_sbl_a}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>

      <SESSION name="SBL_nose_image_b" isCertificate="False">
        <BUILD-ARTEFACT>${sbl_b}</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x001b8000</TARGET-START-ADR>
        <TARGET-END-ADR>0x00278000</TARGET-END-ADR>
        <MD5SUM>${md5_sbl_b}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>

      <SESSION name="spl_nose_image_a" isCertificate="False">
        <BUILD-ARTEFACT>${BANK_SPL}</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00278000</TARGET-START-ADR>
        <TARGET-END-ADR>0x002d8000</TARGET-END-ADR>
        <MD5SUM>${md5_spl_a}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>

      <SESSION name="spl_nose_image_b" isCertificate="False">
        <BUILD-ARTEFACT>${spl_b}</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x002d8000</TARGET-START-ADR>
        <TARGET-END-ADR>0x00338000</TARGET-END-ADR>
        <MD5SUM>${md5_spl_b}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>

      <SESSION name="mcu_image_a" isCertificate="False">
        <BUILD-ARTEFACT>${BANK_A_MCU_FLASH_TYPE}</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00338000</TARGET-START-ADR>
        <TARGET-END-ADR>0x008b8000</TARGET-END-ADR>
        <MD5SUM>${md5_mcu_a}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>

      <SESSION name="mcu_image_b" isCertificate="False">
        <BUILD-ARTEFACT>${BANK_B_MCU_FLASH_TYPE}</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x008b8000</TARGET-START-ADR>
        <TARGET-END-ADR>0x00e38000</TARGET-END-ADR>
        <MD5SUM>${md5_mcu_b}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>

      <SESSION name="static_config" isCertificate="False">
        <BUILD-ARTEFACT>${BANK_STATIC_CONFIG}</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00ff0000</TARGET-START-ADR>
        <TARGET-END-ADR>0x00ff8000</TARGET-END-ADR>
        <MD5SUM>${md5_static}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>

      <SESSION name="plant_mode_entry" isCertificate="False">
        <BUILD-ARTEFACT>plant_mode_entry.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00ff8000</TARGET-START-ADR>
        <TARGET-END-ADR>0x01000000</TARGET-END-ADR>
        <MD5SUM>${md5_plant}</MD5SUM>
        <Device>NOR</Device>
      </SESSION>

    </MC-TYPE>

  </MC-TYPES>
</FLASH_INFO>
XMLEOF_NOR
    echo "Generated NOR XML: $output_file"
}

# ─────────────────────────────────────────────────────────────────────────────
# Generate a new Flashcontainer_8GB_EMMC.xml from scratch.
# Filenames and MD5 sums are resolved at runtime; start/end addresses are
# taken from the reference Flashcontainer_8GB_EMMC.xml.
# ─────────────────────────────────────────────────────────────────────────────
generate_emmc_xml() {
    local output_file="$1"
    local et_path="$2"
    local stil_path="$3"

    local md5_gpt_main
    local md5_acorecfg_a md5_acorecfg_b
    local md5_bl31_a md5_bl31_b
    local md5_optee_a md5_optee_b
    local md5_uboot_a md5_uboot_b
    local md5_vbmeta_a md5_vbmeta_b
    local md5_boot_a md5_boot_b
    local md5_system_a md5_system_b
    local md5_basesystem_a md5_basesystem_b
    local md5_asw_a
    local md5_asw_b
    local md5_bsw_a
    local md5_calib
    local md5_dataset

    md5_gpt_main=$(md5sum "${et_path}/gpt_main.img" 2>/dev/null | awk '{print $1}')
    md5_acorecfg_a=$(md5sum "${et_path}/acore_cfg.img" 2>/dev/null | awk '{print $1}')
    md5_acorecfg_b=$(md5sum "${stil_path}/acore_cfg_B.img" 2>/dev/null | awk '{print $1}')
    md5_bl31_a=$(md5sum "${et_path}/bl31.img" 2>/dev/null | awk '{print $1}')
    md5_bl31_b=$(md5sum "${stil_path}/bl31_B.img" 2>/dev/null | awk '{print $1}')
    md5_optee_a=$(md5sum "${et_path}/optee.img" 2>/dev/null | awk '{print $1}')
    md5_optee_b=$(md5sum "${stil_path}/optee_B.img" 2>/dev/null | awk '{print $1}')
    md5_uboot_a=$(md5sum "${et_path}/uboot.img" 2>/dev/null | awk '{print $1}')
    md5_uboot_b=$(md5sum "${stil_path}/uboot_B.img" 2>/dev/null | awk '{print $1}')
    md5_vbmeta_a=$(md5sum "${et_path}/vbmeta.img" 2>/dev/null | awk '{print $1}')
    md5_vbmeta_b=$(md5sum "${stil_path}/vbmeta_B.img" 2>/dev/null | awk '{print $1}')
    md5_boot_a=$(md5sum "${et_path}/boot.img" 2>/dev/null | awk '{print $1}')
    md5_boot_b=$(md5sum "${stil_path}/boot_B.img" 2>/dev/null | awk '{print $1}')
    md5_system_a=$(md5sum "${et_path}/system.img" 2>/dev/null | awk '{print $1}')
    md5_system_b=$(md5sum "${stil_path}/system_B.img" 2>/dev/null | awk '{print $1}')
    md5_basesystem_a=$(md5sum "${et_path}/basesystem.img" 2>/dev/null | awk '{print $1}')
    md5_basesystem_b=$(md5sum "${stil_path}/basesystem_B.img" 2>/dev/null | awk '{print $1}')
    md5_asw_a=$(md5sum "${et_path}/asw.img" 2>/dev/null | awk '{print $1}')
    md5_asw_b=$(md5sum "${stil_path}/asw_B.img" 2>/dev/null | awk '{print $1}')
    md5_bsw_a=$(md5sum "${et_path}/bsw.img" 2>/dev/null | awk '{print $1}')
    md5_calib=$(md5sum "${et_path}/${BANK_CALIB}" 2>/dev/null | awk '{print $1}')
    md5_dataset=$(md5sum "${et_path}/dataset.img" 2>/dev/null | awk '{print $1}')

    cat > "$output_file" << XMLEOF_EMMC
<FLASH_INFO>

  <MC-TYPES>
    <MC-TYPE flashdeviceId="0x01" name="MPU_APPLICATION">

      <SESSION name="gpt_main_image" isCertificate="False">
        <BUILD-ARTEFACT>gpt_main.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x0</TARGET-START-ADR>
        <TARGET-END-ADR>0x00000400</TARGET-END-ADR>
        <MD5SUM>${md5_gpt_main}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="acorecfg_image_a" isCertificate="False">
        <BUILD-ARTEFACT>acore_cfg.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00001400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00002400</TARGET-END-ADR>
        <MD5SUM>${md5_acorecfg_a}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="acorecfg_image_b" isCertificate="False">
        <BUILD-ARTEFACT>acore_cfg_B.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00002400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00003400</TARGET-END-ADR>
        <MD5SUM>${md5_acorecfg_b}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="bl31_image_a" isCertificate="False">
        <BUILD-ARTEFACT>bl31.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00003400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00004400</TARGET-END-ADR>
        <MD5SUM>${md5_bl31_a}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="bl31_image_b" isCertificate="False">
        <BUILD-ARTEFACT>bl31_B.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00004400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00005400</TARGET-END-ADR>
        <MD5SUM>${md5_bl31_b}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="optee_image_a" isCertificate="False">
        <BUILD-ARTEFACT>optee.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00005400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00009400</TARGET-END-ADR>
        <MD5SUM>${md5_optee_a}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="optee_image_b" isCertificate="False">
        <BUILD-ARTEFACT>optee_B.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00009400</TARGET-START-ADR>
        <TARGET-END-ADR>0x0000d400</TARGET-END-ADR>
        <MD5SUM>${md5_optee_b}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="uboot_image_a" isCertificate="False">
        <BUILD-ARTEFACT>uboot.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x0000d400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00011400</TARGET-END-ADR>
        <MD5SUM>${md5_uboot_a}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="uboot_image_b" isCertificate="False">
        <BUILD-ARTEFACT>uboot_B.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00011400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00015400</TARGET-END-ADR>
        <MD5SUM>${md5_uboot_b}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="vbmeta_image_a" isCertificate="False">
        <BUILD-ARTEFACT>vbmeta.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00015400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00015c00</TARGET-END-ADR>
        <MD5SUM>${md5_vbmeta_a}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="vbmeta_image_b" isCertificate="False">
        <BUILD-ARTEFACT>vbmeta_B.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00015c00</TARGET-START-ADR>
        <TARGET-END-ADR>0x00016400</TARGET-END-ADR>
        <MD5SUM>${md5_vbmeta_b}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="boot_image_a" isCertificate="False">
        <BUILD-ARTEFACT>boot.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00016400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00034400</TARGET-END-ADR>
        <MD5SUM>${md5_boot_a}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="boot_image_b" isCertificate="False">
        <BUILD-ARTEFACT>boot_B.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00034400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00052400</TARGET-END-ADR>
        <MD5SUM>${md5_boot_b}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="system_image_a" isCertificate="False">
        <BUILD-ARTEFACT>system.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00052400</TARGET-START-ADR>
        <TARGET-END-ADR>0x000e8400</TARGET-END-ADR>
        <MD5SUM>${md5_system_a}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="system_image_b" isCertificate="False">
        <BUILD-ARTEFACT>system_B.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x000e8400</TARGET-START-ADR>
        <TARGET-END-ADR>0x0017e400</TARGET-END-ADR>
        <MD5SUM>${md5_system_b}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="basesystem_image_a" isCertificate="False">
        <BUILD-ARTEFACT>basesystem.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x0017e400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00188400</TARGET-END-ADR>
        <MD5SUM>${md5_basesystem_a}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="basesystem_image_b" isCertificate="False">
        <BUILD-ARTEFACT>basesystem_B.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00188400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00192400</TARGET-END-ADR>
        <MD5SUM>${md5_basesystem_b}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="asw_image_a" isCertificate="False">
        <BUILD-ARTEFACT>asw.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00192400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00492400</TARGET-END-ADR>
        <MD5SUM>${md5_asw_a}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="asw_image_b" isCertificate="False">
        <BUILD-ARTEFACT>asw_B.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00492400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00792400</TARGET-END-ADR>
        <MD5SUM>${md5_asw_b}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="bsw_image_a" isCertificate="False">
        <BUILD-ARTEFACT>bsw.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00792400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00892400</TARGET-END-ADR>
        <MD5SUM>${md5_bsw_a}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="calib_static_image" isCertificate="False">
        <BUILD-ARTEFACT>${BANK_CALIB}</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00DB2400</TARGET-START-ADR>
        <TARGET-END-ADR>0x00DB2C00</TARGET-END-ADR>
        <MD5SUM>${md5_calib}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

      <SESSION name="dataset_image" isCertificate="False">
        <BUILD-ARTEFACT>dataset.img</BUILD-ARTEFACT>
        <TARGET-START-ADR>0x00DB2C00</TARGET-START-ADR>
        <TARGET-END-ADR>0x00DF2C00</TARGET-END-ADR>
        <MD5SUM>${md5_dataset}</MD5SUM>
        <Device>eMMC</Device>
      </SESSION>

    </MC-TYPE>

  </MC-TYPES>
</FLASH_INFO>
XMLEOF_EMMC
    echo "Generated eMMC XML: $output_file"
}

set -x

# Apply configuration if provided
if [ -n "$CONFIG_PATH" ]; then
    echo "Applying configuration from: $CONFIG_PATH"
    if [ -f "${CONFIG_PATH}/Customer.xml" ]; then
        cp $CONFIG_PATH/Customer.xml ${FLASHED_OUT_IMG_PATH}/Customer.xml
    fi
else
    echo "copy default Customer.xml to output folder"
    if [ -f "${SCRIPT_DIR}/configs/Customer.xml" ]; then
        cp "${SCRIPT_DIR}/configs/Customer.xml" "${FLASHED_OUT_IMG_PATH}/Customer.xml"
    fi
fi

generate_nor_xml  "${FLASHED_OUT_IMG_PATH}/Flashcontainer_32MB_NOR.xml"  "$TMP_ET_PATH"  "$TMP_STIL_PATH"
generate_emmc_xml "${FLASHED_OUT_IMG_PATH}/Flashcontainer_8GB_EMMC.xml" "$TMP_ET_PATH" "$TMP_STIL_PATH"

#create test container folder for verification
mkdir -p "${TMP_CONTAINER_TEST}"
cp "${FLASHED_OUT_IMG_PATH}/nor_flash.img"             "${TMP_CONTAINER_TEST}/nor_flash.img"
cp "${FLASHED_OUT_IMG_PATH}/emmc_flash.dataio"         "${TMP_CONTAINER_TEST}/emmc_flash.dataio"
cp "${FLASHED_OUT_IMG_PATH}/Flashcontainer_32MB_NOR.xml" "${TMP_CONTAINER_TEST}/Flashcontainer_32MB_NOR.xml"
cp "${FLASHED_OUT_IMG_PATH}/Flashcontainer_8GB_EMMC.xml" "${TMP_CONTAINER_TEST}/Flashcontainer_8GB_EMMC.xml"

# Copy ET image files used during container creation
echo "Copying ET image files to test folder..."
cp "${TMP_ET_PATH}/${BANK_FPT}"            "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/${BANK_IVF}"                 "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
if [[ "$SECURE" == "true" ]]; then
    cp "${TMP_ET_PATH}/${BANK_HSM}"             "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
fi
cp "${TMP_ET_PATH}/${BANK_SBL}"            "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/${BANK_SPL}"            "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/${BANK_A_MCU_FLASH_TYPE}" "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/${BANK_STATIC_CONFIG}"   "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/plant_mode_entry.img"    "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/gpt_main.img"            "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/acore_cfg.img"           "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/bl31.img"                "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/optee.img"               "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/uboot.img"               "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/vbmeta.img"              "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/boot.img"                "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/system.img"              "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/basesystem.img"          "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/asw.img"                 "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/bsw.img"                 "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/${BANK_CALIB}"           "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_ET_PATH}/dataset.img"             "${TMP_CONTAINER_TEST}/" 2>/dev/null || true

# Copy STIL (Bank B) image files used during container creation
echo "Copying STIL image files to test folder..."
cp "${TMP_STIL_PATH}/${BANK_IVF}"             "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
if [[ "$SECURE" == "true" ]]; then
    cp "${TMP_STIL_PATH}/${BANK_HSM%.img}_B.img"             "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
fi
cp "${TMP_STIL_PATH}/keyimage_B.img"        "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/${BANK_SBL%.img}_B.img"        "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/${BANK_SPL%.img}_B.img"        "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/${BANK_B_MCU_FLASH_TYPE}" "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/acore_cfg_B.img"       "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/bl31_B.img"            "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/optee_B.img"           "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/uboot_B.img"           "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/vbmeta_B.img"          "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/boot_B.img"            "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/system_B.img"          "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/basesystem_B.img"      "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
cp "${TMP_STIL_PATH}/asw_B.img"           "${TMP_CONTAINER_TEST}/" 2>/dev/null || true
echo "Image files copied to: ${TMP_CONTAINER_TEST}"

# Run flash container verification and store output in log files
echo "Running flash container verification..."
NOR_LOG="${FLASHED_OUT_IMG_PATH}/compare_NOR_32MB.log"
EMMC_LOG="${FLASHED_OUT_IMG_PATH}/compare_EMMC_8GB.log"

python3 tools/et_container_creation_script/compare_nor_emmc_flash_container.py \
    "${TMP_CONTAINER_TEST}/Flashcontainer_32MB_NOR.xml" \
    "${TMP_CONTAINER_TEST}/nor_flash.img" \
    --dir "${TMP_CONTAINER_TEST}" \
    2>&1 | tee "${NOR_LOG}"
echo "NOR verification log saved to: ${NOR_LOG}"

python3 tools/et_container_creation_script/compare_nor_emmc_flash_container.py \
    "${TMP_CONTAINER_TEST}/Flashcontainer_8GB_EMMC.xml" \
    "${TMP_CONTAINER_TEST}/emmc_flash.dataio" \
    --dir "${TMP_CONTAINER_TEST}" \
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