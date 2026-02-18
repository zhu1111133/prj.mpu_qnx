#!/bin/bash

# Define build.sh command shortcuts
function b() {
	(set -x; build.sh "$@")
}
function ball() {
    (set -x; build.sh all)
}

function bm() {
    (set -x; build.sh module "$@")
}

function bkm() {
    (set -x; build.sh k_modules "$@")
}

function bkmhb() {
	bkm hobot-driver "$@"
}

function bkmk() {
	bkm kernel-driver "$@"
}

function bkmc() {
    make ARCH="${ARCH_KERNEL}" O="${OUTPUT_BUILD_DIR}/kernel" -C "${SRC_KERNEL_DIR}" "${KERNEL_DEFCONFIG}"
    make ARCH="${ARCH_KERNEL}" O="${OUTPUT_BUILD_DIR}/kernel" -C "${SRC_KERNEL_DIR}" menuconfig
}

# Define build.sh docker command shortcuts
function bd() {
    (set -x; build.sh docker "$@")
}

function bdall() {
    (set -x; build.sh docker all)
}

function bddisk() {
    (set -x; build.sh docker disk)
}

function bdm() {
    (set -x; build.sh docker module "$@")
}

function bdkm() {
    (set -x; build.sh docker k_modules "$@")
}

function bdkmhb() {
	bdkm hobot-driver "$@"
}

function bdkmk() {
	bdkm kernel-driver "$@"
}

function bdsdk() {
    (set -x; build.sh docker sdk "$@")
}

echo "Shortcut commands: "
if [ ! "$qnx" = "y" ]; then
    echo -e "\tbuild.sh docker: bd, bdall, bdm, bdkmhb, bdkmk"
    echo -e "\tkernel menuconfig: bkmc"
    echo -e "\tkernel targets: build.sh k_modules bkt <kernel-target>"
    echo -e "\t       kernel-target:"
    echo -e '\t             all		  - Build all targets marked with [*]'
    echo -e '\t             vmlinux	  - Build the bare kernel'
    echo -e '\t             modules	  - Build all modules'
    echo -e '\t             modules_install - Install all modules to INSTALL_MOD_PATH (default: /)'
    echo -e '\t             dir/            - Build all files in dir and below'
    echo -e '\t             dir/file.[ois]  - Build specified target only'
else
    echo -e "\tbuild.sh docker: bd, bdall, bdm"
fi