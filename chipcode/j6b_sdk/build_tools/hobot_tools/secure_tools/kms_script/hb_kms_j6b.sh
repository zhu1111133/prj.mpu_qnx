#!/bin/bash

function mk_hsm()
{
	target_mode="debug"
	if [ x"$1" == x"release" ];then
		target_mode="release"
	fi
	cd hsm/

	# make hck or hrk images
	mkdir -p out/hsm_ohp
	mkdir -p out/hsm

	export TARGET_DEPLOY_DIR=${PWD}/out
	KEY_PATH=${PART_CRYPT_KEY_PATH}/hpack/keys/
	./mk_pkg.sh

	echo "outbin out/hsm out/hsm_ohp"
	cd -
}

function mk_efuse()
{
	cd efusemap_parse_tool/
	./run.sh
	echo "outbin: efuse_map.bin.enc"
	cd -
}

function mk_keyimage()
{
	part_conf=keyimage_a.json

	if [ x"$1" != x"" ];then
		part_conf=$1
	fi
	cd keyimage_tools
	./key_image.sh debug key_image.json 
	ls -al out/keyimage.bin
	mkdir -p out/keyimage
	ls -al out/keyimage.bin
	echo "outbin: out/keyimage/keyimage.bin"

	# add header
	export TARGET_DEPLOY_DIR=./out
	# encrypt keyimage
	cp out/keyimage.bin out/keyimage/keyimage.bin
	../nor_img/pack_flash_img.sh add_header ${part_conf} out/keyimage/keyimage.bin
	mv out/keyimage/keyimage.bin out/keyimage/keyimage_sec.bin

	echo "outbin: out/keyimage/keyimage_sec.bin"
	cd -
}

function mk_fpt()
{
	fpt_conf=fpt.json
	FLASH_MODEL="gd25"

	if [ x"$1" != x"" ];then
		fpt_conf=$1
	fi
	if [ x"$2" != x"" ];then
		FLASH_MODEL=$2
	fi
	fpt_bin=`basename $fpt_conf .json`.bin

	cd ${TOP_DIR}/fpt
	mkdir -p out/fpt
	cp -r fips/* out/fpt/
	rm out/fpt/*.bin
	export TARGET_DEPLOY_DIR=${PWD}/out
	cd hpack/
	./mk_pkg.sh ${FLASH_MODEL}
	cd -
	cp flash_key.pkg out/fpt
	./gen_fpt.py -f fips/${fpt_conf}
	cd ${TOP_DIR}/fpt/hpack/
	if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ] && [ -n "${KMS_HPACK_KEY_PATH}" ]; then
		export HPACK_KEY_PATH="${KMS_HPACK_KEY_PATH}"
	else
		export HPACK_KEY_PATH=${PART_CRYPT_KEY_PATH}/hpack/
	fi
	if [[ "$fpt_conf" == *"_nose.json" ]];then
		echo "nose no need mac"
	elif [[ "$fpt_conf" == *"_L0.json" ]];then
		python3 scripts/hb_pack.py add_mac:L0:fpt ${TARGET_DEPLOY_DIR}/fpt/fpt_L0.bin configs/fpt_gd25.json
	else
		python3 scripts/hb_pack.py add_mac:L2:fpt ${TARGET_DEPLOY_DIR}/fpt/fpt.bin configs/fpt_gd25.json
	fi

	echo "outbin: out/fpt/${fpt_bin}"
}

function mk_nor_header()
{
	local part_conf=$1
	local img_name=$2

	if [ x"$img_name" == x"" ];then
		echo "ERROR: need part_conf and img_name"
		exit 1
	fi
	./nor_img/pack_flash_img.sh add_header ${part_conf} ${img_name}
}

function help()
{
	echo "hb_kms.sh hsm"
	echo "hb_kms.sh efuse"
	echo "hb_kms.sh keyimage [part_conf]"
	echo "hb_kms.sh fpt [fpt_conf]"
	echo "hb_kms.sh nor_header {part_conf} {img_name}"
	echo "hb_kms.sh help"
}

TOP_DIR=${PWD}
export HR_TOP_DIR=${TOP_DIR}
export SRC_SECURE_TOOLS_DIR=${TOP_DIR}/nor_img/
export PART_CRYPT_KEY_PATH=${TOP_DIR}/secure_keys_files
export ENV_CONFIG_FILE=${TOP_DIR}/nor_img/part_env.json
export ENV_SECURE_CONFIG_FILE=${PART_CRYPT_KEY_PATH}/secure_env.json
export HR_TARGET_PROJECT=j6p
export GPT_CONFIG=`ls ${TOP_DIR}/config/*gpt.json`
export GPT_RECOVERY_CONFIG=`ls ${TOP_DIR}/config/*gpt-recovery.json`
export PRODUCT_IMAGE_DIR=${TOP_DIR}/config/
export OUTPUT_LOG_DIR=${TOP_DIR}/out/log
export J6P=y
mkdir -p ${OUTPUT_LOG_DIR}

case "$1" in
	"hsm")
		mk_hsm "${@:2}"
		;;
	"efuse")
		mk_efuse
		;;
	"keyimage")
		mk_keyimage "${@:2}"
		;;
	"fpt")
		mk_fpt "${@:2}"
		;;
	"nor_header")
		mk_nor_header "${@:2}"
		;;
	"help")
		help
		exit 0
		;;
	*)
		echo "invalid cmd $1"
		help
		exit 1
		;;
esac

