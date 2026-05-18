#!/bin/bash
# update binary images for QEMU target
bash updateimage.sh
DEPLOY_PATH="$HOME/mnt/ws/chipcode/j6b_sdk/out/debug-qnx-64/target/deploy"
echo "Checking if deploy path exists: $DEPLOY_PATH"
if [ ! -d "$DEPLOY_PATH" ]; then
    echo "ERROR: Deploy path '$DEPLOY_PATH' does not exist."
    echo "Please build the source code to generate the deploy directory."
    exit 1
fi
source $HOME/mnt/ws/_build/qnxsdp_setup.sh
mkqnximage --type=qemu --arch=aarch64le --build --ip=192.168.115.15 --sshd-pregen=yes
mkifs output/build/ifs.build output/rb_arm64qemu.ifs
qemu-img convert -f vmdk -O qcow2 output/disk-qemu.vmdk output/disk-qemu.qcow2
qemu-img resize output/disk-qemu.qcow2 +4G