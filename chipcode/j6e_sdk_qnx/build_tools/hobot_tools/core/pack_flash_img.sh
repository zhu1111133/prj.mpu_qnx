#!/bin/bash
# This file is to call sign, add_header

set -e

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
	if [ $# -eq 4 ]; then
		local is_kms_enabled=$4
	else
		local is_kms_enabled="n"
	fi
	signed_dir=`dirname $img_name`/$signed_dir
	if [ ! -d "$signed_dir" ];then
		mkdir -p $signed_dir
	fi
	signed_imgname=$signed_dir/`basename "$img_name" .img`_signed.img

	cp $img_name $signed_imgname
	python3 ${SRC_SECURE_TOOLS_DIR}/pack_flash_img.py add_sign \
		    --image ${signed_imgname} \
			--part_file ${part_conf} \
			--is_kms_enabled ${is_kms_enabled}
}

function add_header()
{
	local part_conf=$1
	local img_name=$2
	if [ $# -eq 4 ]; then
		local is_kms_enabled=$4
	elif [ $# -eq 3 ]; then
		local is_kms_enabled=$3
	else
		local is_kms_enabled="n"
	fi

	echo "is_kms_enabled:$is_kms_enabled"
	python3 ${SRC_SECURE_TOOLS_DIR}/pack_flash_img.py add_header \
		    --image ${img_name} \
			--part_file ${part_conf} \
			--is_kms_enabled ${is_kms_enabled}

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

	python3 ${SRC_SECURE_TOOLS_DIR}/pack_flash_img.py align_img\
		    --image ${img_name} \
			--sign_size ${align_size}
}

if [[ $(type -t "$1") == function ]];then
	$1 "${@:2}"
else
	help_msg
fi
