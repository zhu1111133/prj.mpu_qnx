#!/bin/bash

function mk_hsm()
{
	echo "j6e none"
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
	part_conf=keyimage.json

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
	PART_MISC_ENC_MODE="fips"

	if [ x"$1" != x"" ];then
		fpt_conf=$1
	fi
	if [ x"$2" != x"" ];then
		FLASH_MODEL=$2
	fi

	if [ x"$3" == x"oscca" ];then
		PART_MISC_ENC_MODE="oscca"
	fi

	cd fpt
	mkdir -p out/fpt
	export TARGET_DEPLOY_DIR=${PWD}/out
	cd hpack/
	./mk_pkg.sh ${FLASH_MODEL}
	cd -
	cp -r ./${PART_MISC_ENC_MODE}/* out/fpt/
	cp out/fpt/${FLASH_MODEL}/xspicp_nose_a.pkg out/fpt/xspicp_nose.pkg
	cp out/fpt/${FLASH_MODEL}/xspicp_se_a.pkg out/fpt/xspicp_se.pkg
	cp flash_key.pkg out/fpt
	./gen_fpt.py -f ${PART_MISC_ENC_MODE}/${fpt_conf}
	echo "outbin: out/fpt/fpt.bin"
	cd -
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
export HR_TARGET_PROJECT=j6e
export GPT_CONFIG=`ls ${TOP_DIR}/config/*gpt.json`
export GPT_RECOVERY_CONFIG=`ls ${TOP_DIR}/config/*gpt-recovery.json`
export PRODUCT_IMAGE_DIR=${TOP_DIR}/config/
export OUTPUT_LOG_DIR=${TOP_DIR}/out/log
export J6E=y
mkdir -p ${OUTPUT_LOG_DIR}

case "$1" in
	"hsm")
		mk_hsm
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

