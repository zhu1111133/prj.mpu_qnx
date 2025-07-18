#!/bin/bash

function mk_hsm()
{
	target_mode="debug"
	if [ x"$1" == x"release" ];then
		target_mode="release"
	fi
	cd hsm_j6p_keymgt_v2/

	# make hck or hrk images
	mkdir -p out/hsm_ohp
	mkdir -p out/hsm
	mkdir -p out/hsm_L0 # 0 key

	cp ./images/in/${target_mode}/* ./images/in/
	KEY_PATH=${PART_CRYPT_KEY_PATH}/hpack/keys/
	# make zero hck images
	cp ${KEY_PATH}/efusekey/efuse_hck.key ${KEY_PATH}/efusekey/efuse_hck.key.tmp
	dd if=/dev/zero of=${KEY_PATH}/efusekey/efuse_hck.key bs=1 count=16 2>&1
	./mk_pkg_input_key.sh
	cp -r ./output/secure/efusekey/fips_lc_less_hip/hsmfw_se.pkg out/hsm_L0/hsmfw_se_L0.pkg    
	cp -r ./output/secure/efusekey/fips_lc_less_hip/hsmrca.pkg out/hsm_L0/hsmrca_L0.pkg        
	cp -r ./output/secure/efusekey/fips_lc_less_hip/cmd_load_hsmfw out/hsm_L0/cmd_load_hsmfw_L0
	cp -r ./output/secure/efusekey/fips_lc_less_hip/cmd_exit_hsmfw out/hsm_L0/cmd_exit_hsmfw_L0
	rm -rf ./output

	mv ${KEY_PATH}/efusekey/efuse_hck.key.tmp ${KEY_PATH}/efusekey/efuse_hck.key
	# make hck or hrk images
	./mk_pkg_input_key.sh
	cp -r ./output/secure/efusekey/fips_lc_less_hip/* out/hsm/
	cp -r ./output/secure/efusekey/fips_lc_more_hip/* out/hsm_ohp/
	rm -rf ./output

	echo "outbin out/hsm out/hsm_ohp out/hsm_L0"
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

	if [ x"$1" != x"" ];then
		fpt_conf=$1
	fi
	if [ x"$2" != x"" ];then
		FLASH_MODEL=$2
	fi
	fpt_bin=`basename $fpt_conf .json`.bin

	cd ${TOP_DIR}/fpt_input_key
	mkdir -p out/fpt
	cp -r fips_j6p/* out/fpt/
	export TARGET_DEPLOY_DIR=${PWD}/out
	cd hpack/
	./mk_pkg_input_key.sh ${FLASH_MODEL}
	cd -
	cp flash_key.pkg out/fpt
	./gen_fpt.py -f fips_j6p/${fpt_conf}
	cd ${TOP_DIR}/fpt_input_key/hpack/
	if [[ "$fpt_conf" == *"_L0.json" ]];then
		KEY_PATH=${PART_CRYPT_KEY_PATH}/hpack/keys/
		mv $KEY_PATH/efusekey/efuse_hck.key $KEY_PATH/efusekey/efuse_hck.key.old
		dd if=/dev/zero of=$KEY_PATH/efusekey/efuse_hck.key bs=1 count=16 2>&1
		./hpack_j6p -f ./xml/j6p/j6p_file_info.xml -a 0 -s 1 -p 0 -k 0 -n -g ${TARGET_DEPLOY_DIR}/fpt/${fpt_bin}
		mv $KEY_PATH/efusekey/efuse_hck.key.old $KEY_PATH/efusekey/efuse_hck.key
	else
		./hpack_j6p -f ./xml/j6p/j6p_file_info.xml -a 0 -s 1 -p 0 -k 0 -n -g ${TARGET_DEPLOY_DIR}/fpt/${fpt_bin}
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

