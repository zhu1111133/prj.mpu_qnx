#!/bin/bash

FLASH_MODEL=$1

function mk_pkg()
{
	export HPACK_KEY_PATH=${PART_CRYPT_KEY_PATH}/hpack/
    # make efusekey imgs
    python3 scripts/hb_pack.py pkgs all configs/${PLATFORM}/fpt_${FLASH_MODEL}.json
}

mk_pkg
