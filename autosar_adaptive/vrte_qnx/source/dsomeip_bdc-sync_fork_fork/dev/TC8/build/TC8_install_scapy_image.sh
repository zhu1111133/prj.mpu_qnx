#!/usr/bin/env bash
set -euxo pipefail

SCAPY_DIR="_TC8/scapy"
mkdir -p "${SCAPY_DIR}"

SCAPY_DL_DIR="${SCAPY_DIR}/dl"
mkdir -p "${SCAPY_DL_DIR}"

QEMU_DIR="${SCAPY_DIR}/qemu"
mkdir -p "${QEMU_DIR}"

conan install yocto-image-dev/3.5.0-202207b1@vrte-ci/tools \
  -s os=Linux \
  -s arch=x86_64 \
  -s os.distro=Yocto \
  -s os.distro.version=3.1.9 \
  -o target=qemu \
  --generator=deploy \
  -if "${SCAPY_DL_DIR}"

DL_ARTIFACTS_DIR="${SCAPY_DL_DIR}/yocto-image-dev"

DL_ROOTFS="${DL_ARTIFACTS_DIR}/core-image-rta-vrte-dev-qemux86-64.ext4"
DL_KERNEL="${DL_ARTIFACTS_DIR}/bzImage"

QEMU_ROOTFS="${QEMU_DIR}/yocto-poky-rfs-scapy.qcow2"
QEMU_KERNEL="${QEMU_DIR}/bzImage-scapy"

qemu-img convert -O qcow2 "${DL_ROOTFS}" "${QEMU_ROOTFS}"
cp "${DL_KERNEL}" "${QEMU_KERNEL}"
