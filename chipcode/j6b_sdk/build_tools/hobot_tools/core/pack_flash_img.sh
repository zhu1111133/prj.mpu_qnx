#!/bin/bash
# This file is to call sign, add_header

set -e

# KMS: add KMS script directory to PYTHONPATH so pack_flash_img.py can import kms_keyderive_mcu
if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
    # Derive KMS script dir from SRC_TOP_DIR (set by hbbin/build.sh)
    # or from SRC_BUILD_TOOLS_DIR -> 3 levels up -> system/security/kms/script
    _kms_script_dir=""
    if [ -n "${SRC_TOP_DIR}" ] && [ -f "${SRC_TOP_DIR}/system/security/kms/script/kms_keyderive_mcu.py" ]; then
        _kms_script_dir="${SRC_TOP_DIR}/system/security/kms/script"
    elif [ -n "${SRC_BUILD_TOOLS_DIR}" ]; then
        # SRC_BUILD_TOOLS_DIR = <ws>/chipcode/j6b_sdk/build_tools
        # ../../../ goes: build_tools -> j6b_sdk -> chipcode -> <ws> (= mnt/ws)
        _candidate="${SRC_BUILD_TOOLS_DIR}/../../../system/security/kms/script"
        _candidate="$(cd "${_candidate}" 2>/dev/null && pwd)" || true
        if [ -n "${_candidate}" ] && [ -f "${_candidate}/kms_keyderive_mcu.py" ]; then
            _kms_script_dir="${_candidate}"
        fi
    fi
    if [ -z "${_kms_script_dir}" ] && [ -n "${SRC_SECURE_TOOLS_DIR}" ]; then
        # SRC_SECURE_TOOLS_DIR = <ws>/chipcode/j6b_sdk/build_tools/hobot_tools/secure_tools/
        # ../../../../../ goes: secure_tools -> hobot_tools -> build_tools -> j6b_sdk -> chipcode -> <ws>
        _candidate="$(cd "${SRC_SECURE_TOOLS_DIR}/../../../../../" 2>/dev/null && pwd)/system/security/kms/script" || true
        if [ -f "${_candidate}/kms_keyderive_mcu.py" ]; then
            _kms_script_dir="${_candidate}"
        fi
    fi
    if [ -n "${_kms_script_dir}" ]; then
        export PYTHONPATH="${_kms_script_dir}:${PYTHONPATH}"
        echo "[DEBUG] pack_flash_img.sh: KMS PYTHONPATH set to ${_kms_script_dir}"
        # Also export CUSTOMER_NAME and KMS_WORKSPACE_ROOT as safety net for kms_logging.py
        # (env_bootstrap.py::set_kms_config_for_customer normally sets these, but belt-and-suspenders)
        export CUSTOMER_NAME="${RB_CUSTOMER_NAME:-${OEM:-ppj_fvg4}}"
        if [ -n "${SRC_TOP_DIR}" ]; then
            export KMS_WORKSPACE_ROOT="$(dirname "${SRC_TOP_DIR}")"
        elif [ -n "${_kms_script_dir}" ]; then
            # _kms_script_dir = <ws>/system/security/kms/script -> 4 levels up = <ws> -> 1 more = parent
            export KMS_WORKSPACE_ROOT="$(cd "${_kms_script_dir}/../../../../.." 2>/dev/null && pwd)" || true
        fi
        echo "[DEBUG] pack_flash_img.sh: CUSTOMER_NAME=${CUSTOMER_NAME} KMS_WORKSPACE_ROOT=${KMS_WORKSPACE_ROOT}"
    else
        echo "[WARNING] pack_flash_img.sh: KMS enabled but could not find kms_keyderive_mcu.py dir" >&2
    fi
fi

function help_msg()
{
	echo "Usage: pack_flash_img.sh <parameters>"	
	echo "Add sign: \tpack_flash_img.sh add_sign <part_file> <out_img> out_dir"
	echo "Add header: \tpack_flash_img.sh add_header <part_file> <out_img>"
	echo "Add header_sign: \tpack_flash_img.sh add_header_sign <part_file> <out_img> out_dir"
	echo "Add align: \tpack_flash_img.sh add_align <part_file> <out_img>"
}

function add_sign()
{
	local part_conf=$1
	local img_name=$2
	local signed_dir=$3
	signed_dir=`dirname $img_name`/$signed_dir
	if [ ! -d "$signed_dir" ];then
		mkdir -p $signed_dir
	fi
	signed_imgname=$signed_dir/`basename "$img_name" .img`_signed.img

	    cp $img_name $signed_imgname
	    echo "[DEBUG] pack_flash_img.sh: Executing add_sign with part_conf=$part_conf, signed_imgname=$signed_imgname"
	    python3 ${SRC_SECURE_TOOLS_DIR}/pack_flash_img.py add_sign \
		    --image ${signed_imgname} \
		    --part_file ${part_conf}
}

function add_header()
{
	local part_conf=$1
	local img_name=$2
	    echo "[DEBUG] pack_flash_img.sh: Executing add_header with part_conf=$part_conf, img_name=$img_name"
	    python3 ${SRC_SECURE_TOOLS_DIR}/pack_flash_img.py add_header \
		    --image ${img_name} \
		    --part_file ${part_conf}

}

function add_header_sign()
{
	add_header "${@}"
	add_sign "${@}"
}

function add_align()
{
	local img_name=$1
	local align_size=$1

	    echo "[DEBUG] pack_flash_img.sh: Executing add_align with img_name=$img_name, align_size=$align_size"
	    python3 ${SRC_SECURE_TOOLS_DIR}/pack_flash_img.py align_img\
		    --image ${img_name} \
		    --sign_size ${align_size}
}

if [[ $(type -t "$1") == function ]];then
	$1 "${@:2}"
else
	help_msg
fi
