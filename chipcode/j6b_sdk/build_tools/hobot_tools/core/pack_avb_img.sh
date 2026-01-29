#!/bin/bash
# This file is to pack boot.img recovery.img

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e
exec 2>&1

# start export core-utils functions for everyone project
. core-utils.sh
# end

# Setup avbtool path and KMS parameters based on PART_BUILD_WITH_KMS_KEYS
if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
    echo "[INFO] Using KMS-aware avbtool for AVB signing"
    # Use KMS avbtool from system/security/kms/script
    KMS_SCRIPT_DIR="${SRC_TOP_DIR}/system/security/kms/script"
    AVBTOOL_CMD="python3 ${KMS_SCRIPT_DIR}/avbtool.py"
    
    # Get KMS smartcard PIN and key ID from environment or config
    if [ -z "${SMARTCARD_PINCODE}" ]; then
        echo "[ERROR] SMARTCARD_PINCODE not set for KMS signing"
        exit 1
    fi
    
    # Load key ID from KMS config
    if [ -z "${KMS_KEY_CFG_PATH}" ]; then
        echo "[ERROR] KMS_KEY_CFG_PATH not set"
        exit 1
    fi
    
    # Extract AVB key ID from config (assuming it's in the ota_sign_keyinfo section)
    # This matches the key use case for AVB signing
    KMS_KEY_ID=$(grep -A 5 "\[ota_sign_keyinfo\]" "${KMS_KEY_CFG_PATH}" | grep "ota_container_sign" | cut -d'=' -f2 | tr -d ' ')
    
    if [ -z "${KMS_KEY_ID}" ]; then
        echo "[ERROR] Failed to read KMS key ID from config"
        exit 1
    fi
    
    # KMS avbtool uses --pincode and --key_id parameters instead of --signing_helper_with_files
    KMS_SIGNING_PARAMS="--pincode ${SMARTCARD_PINCODE} --key_id ${KMS_KEY_ID}"
    echo "[INFO] KMS signing enabled with key_id=${KMS_KEY_ID}"
else
    echo "[INFO] Using standard avbtool with local keys"
    AVBTOOL_CMD="python3 avbtool"
    KMS_SIGNING_PARAMS="--signing_helper_with_files ${SRC_SECURE_TOOLS_DIR}/avb_pack.sh"
fi

function pack_avb_boot()
{
    local part_name=$1

    if [[ $part_name == *_r ]]; then
        local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta_r
        local part_basename=${part_name%_r}
        local boot_img=${PRODUCT_IMAGE_DIR}/recovery_img/${part_name}.img
        boot_size=$(GPTParse.py -s "${part_name}:size")
    else
        local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta
        local part_basename=$part_name
        local boot_img=${PRODUCT_IMAGE_DIR}/${part_name}.img
        boot_size=$(GPTParse.py -s "${part_name}_a:size")
    fi

    mkdir -p "${avb_out_dir}"
    echo "avbtool add_hash_footer to ${part_name}.img"
    ${AVBTOOL_CMD} add_hash_footer \
        --partition_name "${part_basename}" \
        --partition_size "${boot_size}" \
        --image "${boot_img}" \
        ${KMS_SIGNING_PARAMS} \
        --output_vbmeta_image "${avb_out_dir}/vbmeta_${part_name}.img" \
        --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem \
        --algorithm SHA256_RSA4096
}

function pack_avb_fs()
{
    local part_name=$1
    local cmdline=$2
    local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta
    local part_img=${PRODUCT_IMAGE_DIR}/${part_name}.img
    part_size=$(GPTParse.py -s "${part_name}_a:size")

    mkdir -p "${avb_out_dir}"
    echo "avbtool add_hashtree_footer to ${part_name}.img part_size="${part_size}" cmdline=$cmdline"
    ${AVBTOOL_CMD} add_hashtree_footer \
        --partition_name "${part_name}" \
        --partition_size "${part_size}" \
        --image "${part_img}" \
        ${KMS_SIGNING_PARAMS} \
        --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem \
        --algorithm SHA256_RSA4096 \
        --do_not_generate_fec \
        --do_not_append_vbmeta_image \
        --no_hashtree \
        --internal_release_string \"\"  \
        --hash_algorithm sha256 \
        --output_vbmeta_image "$avb_out_dir/vbmeta_${part_name}.img" || {
            echo "make ${part_name} vbmeta add footer failed!"
            exit 1
        }
}

function pack_avb_system()
{
    local part_name=$1
    local cmdline=$2
    local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta
    local part_img=${PRODUCT_IMAGE_DIR}/${part_name}.img
    local is_hashtree_verity=$(GPTParse.py -s "${part_name}_a:is_hashtree_verity")
    part_size=$(GPTParse.py -s "${part_name}_a:size")

    mkdir -p "${avb_out_dir}"
    echo "avbtool add_hashtree_footer to ${part_name}.img part_size="${part_size}" cmdline=$cmdline"
    if [ "${is_hashtree_verity}" == "True" ]; then
        ${AVBTOOL_CMD} add_hashtree_footer \
        --partition_name "${part_name}" \
        --partition_size "${part_size}" \
        --image "${part_img}" \
        ${KMS_SIGNING_PARAMS} \
        --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem \
        --algorithm SHA256_RSA4096 \
        --do_not_generate_fec \
        --internal_release_string \"\"  \
        --hash_algorithm sha256 \
        --output_vbmeta_image "$avb_out_dir/vbmeta_${part_name}.img" || {
            echo "make ${part_name} vbmeta add footer failed!"
            exit 1
        }
	fi
}

function pack_avb_add_verifysetup()
{
    local part_name=$1
    local cmdline=$2
    local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta
    local part_img=${PRODUCT_IMAGE_DIR}/${part_name}.img
    local is_hashtree_verity=$(GPTParse.py -s "${part_name}_a:is_hashtree_verity")
    local hashtree_data_size=$(GPTParse.py -s "${part_name}_a:hashtree_data_size")
    local part_size=$(GPTParse.py -s "${part_name}_a:size")
    local partition_align_size=$((${part_size} - ${hashtree_data_size} - 512*1024))
    local data_blksz=4096
    local data_blks=$(( ${partition_align_size} / ${data_blksz} ))

    mkdir -p "${avb_out_dir}"
    mkdir -p ${TARGET_DEPLOY_DIR}/rootfs/etc/hbverity/
    if [ "${is_hashtree_verity}" == "True" ]; then
        veritysetup \
            --data-block-size=${data_blksz} \
            --data-blocks=${data_blks} \
            --hash-offset=${partition_align_size} \
            format ${part_img} ${part_img} > ${avb_out_dir}/${part_name}_hash_info.txt
        sed -i '1d' ${avb_out_dir}/${part_name}_hash_info.txt
        cp ${avb_out_dir}/${part_name}_hash_info.txt ${TARGET_DEPLOY_DIR}/rootfs/etc/hbverity/
    fi
}

function pack_avb_vbmeta()
{
    if [[ $part_name == *_r ]]; then
        local part_name=$1
        local vbmeta_img=${PRODUCT_IMAGE_DIR}/recovery_img/${part_name}.img
        local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta_r
        local include_boot="--include_descriptors_from_image ${avb_out_dir}/vbmeta_boot_r.img"
        local include_system=""
        cmdline="bootverify "
    else
        local part_name=$1
        local vbmeta_img=${PRODUCT_IMAGE_DIR}/${part_name}.img
        local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta
        local include_boot="--include_descriptors_from_image ${avb_out_dir}/vbmeta_boot.img"
        if [ "$qnx" != "y" ]; then
            local include_system="--include_descriptors_from_image ${avb_out_dir}/vbmeta_system.img"
        fi
        cmdline="${cmdline}$(gen_dm_verity_cmdline "system" "\$(SYSTEM_PART)")"
    fi

    if [ "$qnx" != "y" ]; then
        ${AVBTOOL_CMD} make_vbmeta_image \
            --output ${vbmeta_img} \
            ${KMS_SIGNING_PARAMS} \
            --algorithm SHA256_RSA4096 \
            --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem \
            --kernel_cmdline "${cmdline}" \
                ${include_boot} \
                ${include_system} || {
                echo "Failed! ******************"
                exit 1
            }
    else
        ${AVBTOOL_CMD} make_vbmeta_image \
            --output ${vbmeta_img} \
            ${KMS_SIGNING_PARAMS} \
            --algorithm SHA256_RSA4096 \
            --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem \
            --kernel_cmdline "${cmdline}" \
            ${include_boot} || {
                echo "Failed! ******************"
                exit 1
            }
    fi
}

function pack_avb_vbmeta_append()
{
    if [[ $part_name == *_r ]]; then
        local part_name=$1
        local vbmeta_img=${PRODUCT_IMAGE_DIR}/recovery_img/${part_name}.img
        local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta_r
        local include_boot="--include_descriptors_from_image ${avb_out_dir}/vbmeta_boot_r.img"
        local include_system=""
    else
        local part_name=$1
        local vbmeta_img=${PRODUCT_IMAGE_DIR}/${part_name}.img
        local avb_out_dir=${TARGET_DEPLOY_DIR}/vbmeta
        local include_boot="--include_descriptors_from_image ${avb_out_dir}/vbmeta_boot.img"
        local include_system="--include_descriptors_from_image ${avb_out_dir}/vbmeta_system.img"
    fi
	if [ "$DM_VERIFY_ENABLE" = "y" ]; then
	    cmdline="bootverify dm-verity open dm-mod.waitfor=\$(SYSTEM_PART) dm-mod.create=\""
	    cmdline="${cmdline}$(gen_dm_verity_cmdline_from_vbmeta "system" "\$(SYSTEM_PART)")"
        cmdline="${cmdline}\" root=/dev/dm-0"
	else
        echo "dm-verity closed"
    fi

    ${AVBTOOL_CMD} make_vbmeta_image \
        --output ${vbmeta_img} \
        ${KMS_SIGNING_PARAMS} \
        --algorithm SHA256_RSA4096 \
        --key ${PART_CRYPT_KEY_PATH}/avb/shared.priv.pem \
        --kernel_cmdline "${cmdline}" \
        ${include_boot} \
        ${include_system} || {
            echo "Failed! ******************"
            exit 1
        }
}

cmdline=''

function parse_value(){
    local hash_txt=$1
    local label=$2
    cat ${hash_txt} |grep "${label}" |awk -F: '{print $2}'| sed 's/^[ \t]*//;s/[ \t]*$//'
}
function gen_dm_verity_cmdline(){
    local part_name=$1
    local VERITY_SB_SIZE=$((32 * 1024))
    local dev_part_num=$(GPTParse.py -s "${part_name}_a:part_num")
    local hash_part_num=$(GPTParse.py -s "${part_name}_verity_a:part_num")
    local part_img=${PRODUCT_IMAGE_DIR}/${part_name}.img
    local hash_img=${PRODUCT_IMAGE_DIR}/system_verity.img
    local hash_txt=${TARGET_DEPLOY_DIR}/vbmeta/hash_${part_name}.txt
    # local param1=10
    # local param2=$(($param1 - 2))
    local image_size=$(stat -c "%s" ${part_img})
    # local data_blks=$(((${image_size} - 1024*1024*100)/4096))
    # local data_blks=$((${image_size} / 4096 / ${param1} * ${param2}))
    #align 512 bytes
    # local hash_start_block=$((${image_size} / 512  / ${param1} * ${param2} * 512))
    # local data_len=$(($image_size / 4096 / ${param1} * ${param2} * 4096 / 512))
    # local hash_start_block=$(((${data_blks}*4096 + ${VERITY_SB_SIZE})/4096*4096 + 4096))
    local hash_start_block=1
    local data_len=$(($image_size / 512))
    dd if=/dev/zero of=${hash_img} bs=1M count=100
    # veritysetup -v --debug --data-blocks=${data_blks} --hash-offset=${hash_start_block} format ${part_img} ${hash_img} > ${hash_txt}
    veritysetup -v --debug format ${part_img} ${hash_img} > ${hash_txt}
    local roothash=$(parse_value ${hash_txt} "Root")
    local hashtype=$(parse_value ${hash_txt} "Hash type")
    local uuid=$(parse_value ${hash_txt} "UUID")
    local data_blks=$(parse_value ${hash_txt} "Data blocks")
    local data_blk_size=$(parse_value ${hash_txt} "Data block size")
    local hash_blk_size=$(parse_value ${hash_txt} "Hash block size")
    local algorithm=$(parse_value ${hash_txt} "Hash algorithm")
    local salt=$(parse_value ${hash_txt} "Salt")

    if [ "$DM_VERIFY_ENABLE" = "y" ]; then
        cmdline="dm-verity,,,ro,0 ${data_len} verity ${hashtype} \$(SYSTEM_PART) \$(SYSTEM_VERITY_PART) ${data_blk_size} ${hash_blk_size} ${data_blks} ${hash_start_block} ${algorithm} ${roothash} ${salt}"
        cmdline=$(echo bootverify dm-verity open dm-mod.waitfor=\$\(SYSTEM_PART\),\$\(SYSTEM_VERITY_PART\) dm-mod.create=\"$cmdline 1 \$\(ANDROID_VERITY_MODE\)\" root=/dev/dm-0)
    else
        echo "dm-verity closed"
    fi

    echo $cmdline >> ${hash_txt}
    echo $cmdline
}

function parse_vbmeta_value(){
    local hash_txt=$1
    local label=$2
    cat ${hash_txt} |grep "${label}" |awk -F: '{print $2}'| awk -F " " '{print $1}'
}

function gen_dm_verity_cmdline_from_vbmeta(){
    local part_name=$1
    local cmdline_part_name=$2
    local image_info_txt=${TARGET_DEPLOY_DIR}/vbmeta/image_info_${part_name}.txt
    local part_vbmeta_img=${TARGET_DEPLOY_DIR}/vbmeta/vbmeta_${part_name}.img
    python3 avbtool info_image --image ${part_vbmeta_img} > ${image_info_txt}

    local roothash=$(parse_vbmeta_value ${image_info_txt} "Root Digest")
    local image_size=$(parse_vbmeta_value ${image_info_txt} "Image Size")
    local data_len=$((${image_size} / 512))
    local hashtree_offset=$(parse_vbmeta_value ${image_info_txt} "Tree Offset")
    local hashtype="1"
    local data_blk_size=$(parse_vbmeta_value ${image_info_txt} "Data Block Size")
    local data_blks=$((${image_size} / ${data_blk_size}))
    local hash_blk_size=$(parse_vbmeta_value ${image_info_txt} "Hash Block Size")
    local hash_start_block=$((${hashtree_offset} / ${data_blk_size}))
    local algorithm=$(parse_vbmeta_value ${image_info_txt} "Hash Algorithm")
    local salt=$(parse_value ${image_info_txt} "Salt")

	if [ "$DM_VERIFY_ENABLE" = "y" ]; then
        cmdline="dm-verity-${part_name},,,ro,0 ${data_len} verity ${hashtype} ${cmdline_part_name} ${cmdline_part_name} ${data_blk_size} ${hash_blk_size} ${data_blks} ${hash_start_block} ${algorithm} ${roothash} ${salt} 1 \$(ANDROID_VERITY_MODE)"
        echo $cmdline >> ${image_info_txt}
        echo $cmdline
    else
        echo "dm-verity closed"
    fi
}

if [ -z "${SRC_AVBTOOLS_DIR}" ]; then
    echo "avbtool path is not exist"
    exit 1
fi

cd "${SRC_AVBTOOLS_DIR}/"

part_type=$1
part_name=$2

if [ "${part_type}" = "boot" ]; then
    pack_avb_boot "${part_name}"
elif [ "${part_type}" = "fs" ]; then
	pack_avb_fs "${part_name}" "-"
elif [ "${part_type}" = "system" ]; then
    pack_avb_system "${part_name}" "-"
elif [ "${part_type}" = "verifysetup" ]; then
    pack_avb_add_verifysetup "${part_name}" "-"
elif [ "${part_type}" = "vbmeta" ]; then
    pack_avb_vbmeta "${part_name}"
elif [ "${part_type}" = "vbmeta_append" ]; then
    pack_avb_vbmeta_append "${part_name}"
else
    echo "${part_type} error"
fi
