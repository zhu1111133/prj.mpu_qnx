#!/bin/bash

function mk_pkg()
{
    export HPACK_KEY_PATH=${PART_CRYPT_KEY_PATH}/hpack/
    export RAW_IMG_DIR=${PWD}/images/in/${HR_TARGET_MODE}/

    # make efusekey imgs
    python3 scripts/hb_pack.py pkgs all configs/${PLATFORM}/hsm.json testkey
    cp ${TARGET_DEPLOY_DIR}/hsm/cmd_load_hsmfw ${TARGET_DEPLOY_DIR}/hsm_testkey/
    cp ${TARGET_DEPLOY_DIR}/hsm/cmd_exit_hsmfw ${TARGET_DEPLOY_DIR}/hsm_testkey/
    cp ${TARGET_DEPLOY_DIR}/hsm/hsmfw_se.pkg ${TARGET_DEPLOY_DIR}/hsm_testkey/

    # make efusekey imgs
    python3 scripts/hb_pack.py pkgs all configs/${PLATFORM}/hsm.json
}

mk_pkg
