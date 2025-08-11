#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end

function all
{
	CFG_TEE_CLIENT_LOAD_PATH=/usr/hobot/lib:/lib make build-tee-supplicant O=${OUT_DIR}/tee-supplicant-emu-rpmb
	mv ${OUT_DIR}/tee-supplicant-emu-rpmb/tee-supplicant/tee-supplicant ${OUT_DIR}/tee-supplicant-emu-rpmb/tee-supplicant/tee-supplicant-emu-rpmb
	install -m 0755 ${OUT_DIR}/tee-supplicant-emu-rpmb/tee-supplicant/tee-supplicant-emu-rpmb ${TARGET_DEPLOY_DIR}/rootfs/usr/sbin/
	CFG_TEE_CLIENT_LOAD_PATH=/usr/hobot/lib:/lib RPMB_EMU=0 make build-tee-supplicant O=${OUT_DIR}/tee-supplicant-real-rpmb
	install -m 0755 ${OUT_DIR}/tee-supplicant-real-rpmb/tee-supplicant/tee-supplicant ${TARGET_DEPLOY_DIR}/rootfs/usr/sbin/
if [ x"${USE_MINI_HSM}" != "xtrue" ]; then
	install -m 0755 tee-supplicant/tee-supplicant.sh ${TARGET_DEPLOY_DIR}/rootfs/usr/sbin/
else
	install -m 0755 tee-supplicant/tee-supplicant_minihsm.sh ${TARGET_DEPLOY_DIR}/rootfs/usr/sbin/tee-supplicant.sh
fi
	CFG_TEE_CLIENT_LOAD_PATH=/usr/hobot/lib:/lib make build-libckteec O=${OUT_DIR}/
	install -m 0755 ${OUT_DIR}/libckteec/libckteec.so.0.1.0 ${TARGET_DEPLOY_DIR}/rootfs/usr/lib/aarch64-linux-gnu/
	ln -sf libckteec.so.0.1.0 ${TARGET_DEPLOY_DIR}/rootfs/usr/lib/aarch64-linux-gnu/libckteec.so.0
	ln -sf libckteec.so.0 ${TARGET_DEPLOY_DIR}/rootfs/usr/lib/aarch64-linux-gnu/libckteec.so
	
	install -m 0755 ${OUT_DIR}/libckteec/libckteec.so.0.1.0 ${TARGET_DEPLOY_DIR}/rootfs-dev/usr/lib/aarch64-linux-gnu/
}

function clean
{
	make clean O=${OUT_DIR}/tee-supplicant-emu-rpmb
	make clean O=${OUT_DIR}/tee-supplicant-real-rpmb
}

cd ${SRC_EXTERNAL_DIR}/optee_client

# export OUT_DIR
set_out_path
cmd=$1

if [ "$cmd" = "clean" ]
then
    clean
else
    all
fi


