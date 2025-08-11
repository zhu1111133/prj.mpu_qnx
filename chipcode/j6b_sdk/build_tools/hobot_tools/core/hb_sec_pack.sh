#!/bin/bash
#Copyright: Horizon Robotic
#Function: This script is the build highlevel interface.

function pack_j6p()
{
	pack_dir=$1

	# get secure script entry
	cp ${SRC_SECURE_TOOLS_DIR}/kms_script/hb_kms_j6p.sh ${pack_dir}/hb_kms.sh

	# copy keys
	cp -rf ${PART_CRYPT_KEY_PATH} ${pack_dir}/

	# hpack hsm hsmrca
	cp -rf ${SRC_HBBIN_DIR}/hsm/j6p/hsm_j6p_keymgt_v2 ${pack_dir}
	sed -i 's#../../../../device/horizon/j6p/#../#' ${pack_dir}/hsm_j6p_keymgt_v2/xml/j6p_cmd_info.xml
	sed -i 's#../../../../device/horizon/j6p/#../#' ${pack_dir}/hsm_j6p_keymgt_v2/xml/j6p_file_info.xml

	# efuse map
	cp -rf ${HB_PKG_MISC_TOOLS_PATH}/provision_tool/efusemap_parse_tool ${pack_dir}

	# keyimage
	cp -rf ${SRC_HOBOT_TOOLS_DIR}/keyimage_tools ${pack_dir}
	cp ${TARGET_DEPLOY_DIR}/img/keyimage.json ${pack_dir}/keyimage_tools/
	cp ${TARGET_DEPLOY_DIR}/img/keyimage_r.json ${pack_dir}/keyimage_tools/
	cp ${TARGET_DEPLOY_DIR}/img/keyimage_ohp.json ${pack_dir}/keyimage_tools/

	# fpt ivt/xspicp
	cp -rf ${SRC_HBBIN_DIR}/fpt_input_key ${pack_dir}/
	sed -i 's#../../../device/horizon/j6p/#../../#' ${pack_dir}/fpt_input_key/hpack/xml/j6p/j6p_file_info.xml
	sed -i 's#KEY_PATH=.*#KEY_PATH=${PART_CRYPT_KEY_PATH}/hpack/keys/#' ${pack_dir}/fpt_input_key/hpack/mk_pkg_input_key.sh

	# nor img add header
	mkdir -p ${pack_dir}/nor_img
	cp -rf ${SRC_SECURE_TOOLS_DIR}/pack_flash_img.py ${pack_dir}/nor_img
	cp -rf ${SRC_HOBOT_TOOLS_DIR}/core/pack_flash_img.sh ${pack_dir}/nor_img
	cp -rf ${SRC_SECURE_TOOLS_DIR}/hb_sec ${pack_dir}/nor_img
	cp -rf ${SRC_HOBOT_TOOLS_DIR}/core/parse_env.py ${pack_dir}/nor_img/
	cp -rf ${ENV_CONFIG_FILE} ${pack_dir}/nor_img/

	# gpt
	mkdir mkdir -p ${pack_dir}/config
	cp ${PRODUCT_IMAGE_DIR}/`basename ${GPT_CONFIG}` ${pack_dir}/config/
	cp ${PRODUCT_IMAGE_DIR}/`basename ${GPT_RECOVERY_CONFIG}` ${pack_dir}/config/
}

function pack_j6e()
{
	pack_dir=$1

	# get secure script entry
	cp ${SRC_SECURE_TOOLS_DIR}/kms_script/hb_kms_j6e.sh ${pack_dir}/hb_kms.sh

	# copy keys
	cp -rf ${PART_CRYPT_KEY_PATH} ${pack_dir}/
	mv ${pack_dir}/secure_keys_files/efuse/efuse_keyregion.json ${pack_dir}/secure_keys_files/efuse/j6e_efuse_keyregion.json

	# hpack hsm hsmrca

	# efuse map
	cp -rf ${HB_PKG_MISC_TOOLS_PATH}/provision_tool/efusemap_parse_tool ${pack_dir}

	# keyimage
	cp -rf ${SRC_HOBOT_TOOLS_DIR}/keyimage_tools ${pack_dir}
	cp ${TARGET_DEPLOY_DIR}/img/keyimage.json ${pack_dir}/keyimage_tools/
	cp ${TARGET_DEPLOY_DIR}/img/keyimage_r.json ${pack_dir}/keyimage_tools/
	cp ${TARGET_DEPLOY_DIR}/img/keyimage_ohp.json ${pack_dir}/keyimage_tools/

	# fpt ivt/xspicp
	cp -rf ${SRC_HBBIN_DIR}/fpt ${pack_dir}/

	# nor img add header
	mkdir -p ${pack_dir}/nor_img
	cp -rf ${SRC_SECURE_TOOLS_DIR}/pack_flash_img.py ${pack_dir}/nor_img
	cp -rf ${SRC_HOBOT_TOOLS_DIR}/core/pack_flash_img.sh ${pack_dir}/nor_img
	cp -rf ${SRC_SECURE_TOOLS_DIR}/hb_sec ${pack_dir}/nor_img
	cp -rf ${SRC_HOBOT_TOOLS_DIR}/core/parse_env.py ${pack_dir}/nor_img/
	cp -rf ${ENV_CONFIG_FILE} ${pack_dir}/nor_img/

	# gpt
	mkdir mkdir -p ${pack_dir}/config
	cp ${PRODUCT_IMAGE_DIR}/`basename ${GPT_CONFIG}` ${pack_dir}/config/
	cp ${PRODUCT_IMAGE_DIR}/`basename ${GPT_RECOVERY_CONFIG}` ${pack_dir}/config/
}

out_dir=${TARGET_DEPLOY_DIR}/sec_pack

if [ -d "${out_dir}" ];then
	rm -rf ${out_dir}
fi

mkdir -p ${out_dir}

if [ x"${HR_TARGET_PROJECT}" == x"j6p" ];then
	pack_j6p $out_dir
elif [ x"${HR_TARGET_PROJECT}" == x"j6e" ];then
	pack_j6e $out_dir
else
	echo "board ${HR_TARGET_PROJECT} not support pack sec packages"
	exit 1
fi

if [ -f ${TARGET_PRODUCT_DIR}/sec_pack.tar.gz ]; then
	rm ${TARGET_PRODUCT_DIR}/sec_pack.tar.gz
fi

cd ${out_dir}/
tar -zcf ${TARGET_PRODUCT_DIR}/sec_pack.tar.gz ./*
cd -
echo "pack ${TARGET_PRODUCT_DIR}/sec_pack.tar.gz done"

