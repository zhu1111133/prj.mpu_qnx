#!/bin/bash
# This file contains public environment variables

export HR_TOP_DIR=`pwd`

if [[ "$1" == "lunch" ]] || [[ "$1" == "CHIP_DIR="* && "$2" == *"defconfig" ]];then
    if (set -x; make clean && make "$@"); then
        echo "Configuration created from " "$@"
    else
        echo "Configuration failed! Abort!"
        return
    fi
fi

is_in_docker=$(ps -o comm= 1 | grep -Eq "systemd|init" || echo "in_docker")

# .config depends on previous declaration of SRC directories and partition names
if [ ! -f ${HR_TOP_DIR}/out/.config ];then
    echo "Please run make menuconfig, and config project!"
    return
fi

unset_env=`cat ${HR_TOP_DIR}/out/.config | grep "is not set" | cut -d ' ' -f 3`
unset $unset_env HB_PKG_LANTINHV KEYMGT_V2

source ${HR_TOP_DIR}/out/.config

# set qnx config
if [  "$qnx" = "y" ]; then
    for var in QNX_HOST QNX_TARGET MAKEFLAGS CCFLAGS CXXFLAGS; do

        # get raw value
        val="${!var}"

        # judge
        if [ "$var" = "CCFLAGS" ] || [ "$var" = "CXXFLAGS" ]; then
            if [ "$J6P" = "y" ] && [[ ! "$val" =~ -DCONFIG_ARCH_HOBOT_SOC_SIGIP=y ]]; then
                val="$val -DCONFIG_ARCH_HOBOT_SOC_SIGIP=y"
            elif [ "$J6E" = "y" ] && [[ ! "$val" =~ -DCONFIG_ARCH_HOBOT_SOC_SIGIE=y ]]; then
                val="$val-DCONFIG_ARCH_HOBOT_SOC_SIGIE=y"
            elif [ "$J6B" = "y" ] && [[ ! "$val" =~ -DCONFIG_ARCH_HOBOT_SOC_SIGIB=y ]]; then
                val="$val-DCONFIG_ARCH_HOBOT_SOC_SIGIB=y"
            fi
            if [ "$var" = "CCFLAGS" ]; then
            	val="\"$val -std=c11 -D_QNX_SOURCE\""
	    elif [ "$var" = "CXXFLAGS" ]; then
            	val="\"$val -std=c++17 -D_QNX_SOURCE\""
	    fi

        fi

        # set into .config
        if ! grep -q "^export $var=" out/.config; then
            echo "export $var=$val" >> out/.config
        else
            sed -i "s|^export $var=.*|export $var=$val|" out/.config
        fi
    done
    # If in docker, build will not source again, let's source for config again
    source ${HR_TOP_DIR}/out/.config
fi

function printconfig()
{
    if [ -n "$1" ];then
        str=$(export|grep "$1=")
        echo $1=${str#*=}
    fi
}

if [ ! "$qnx" = "y" ]; then
    kernel_version=$(awk '/^VERSION =/{print $3}' ${SRC_KERNEL_DIR}/Makefile)
    kernel_patch_lvl=$(awk '/^PATCHLEVEL =/{print $3}' ${SRC_KERNEL_DIR}/Makefile)
    kernel_sublevel=$(awk '/^SUBLEVEL =/{print $3}' ${SRC_KERNEL_DIR}/Makefile)
    export KERNEL_VER="${kernel_version}.${kernel_patch_lvl}.${kernel_sublevel}"
fi

# add tools and script directory to system PATH
export PYTHONPATH="${SRC_CORE_SCRIPTS_DIR}":\
"${SRC_PARTITION_TOOLS_DIR}":\
"${SRC_KBUILD_TOOLS_DIR}":\
"${PYTHONPATH}"

# secure tools part
export SECURE_PATH=${SRC_HOBOT_TOOLS_DIR}/secure_tools/

export PATH="${SRC_CORE_SCRIPTS_DIR}":\
"${SRC_PARTITION_TOOLS_DIR}":\
"${SRC_SDK_TOOLS_DIR}":\
"${SRC_OTA_TOOLS_DIR}":\
"${SRC_MISC_TOOLS_DIR}":\
"${SRC_BEAR_TOOLS_DIR}":\
"${SRC_ROOTFS_DIR}/source/scripts/":\
"${SECURE_PATH}":\
"${PATH}"

# Only default ccache env vars when not already set by the caller (e.g. CI
# pipeline provides CCACHE_DIR/CCACHE_BASEDIR/CCACHE_NOHASHDIR/CCACHE_SLOPPINESS
# pointing at the shared pipeline cache). Using := keeps local dev behaviour.
: "${CCACHE_DIR:=${HR_TOP_DIR}/../../.ccache}"
: "${CCACHE_BASEDIR:=${HR_TOP_DIR}/../..}"
: "${CCACHE_NOHASHDIR:=1}"
: "${CCACHE_UMASK:=002}"
export CCACHE_DIR CCACHE_BASEDIR CCACHE_NOHASHDIR CCACHE_UMASK

# CCACHE_DEBUG writes per-compile debug files and slows the build.
# Keep it for local developers, but never enable it in CI (TF_BUILD is the
# built-in Azure Pipelines marker, CI is honoured for other runners).
if [ -z "${CI:-}" ] && [ -z "${TF_BUILD:-}" ]; then
    export CCACHE_DEBUG=1
    export CCACHE_LOGFILE=${HR_TOP_DIR}/out/ccache_log_test_$(date +%Y-%m-%d_%H-%M-%S).log
fi

mkdir -p "${CCACHE_DIR}"

# prepare env for making rootfs before usage
if [ -f "${SRC_ROOTFS_DIR}/source/scripts/make_rootfs.sh" ]; then
    bash "${SRC_ROOTFS_DIR}/source/scripts/make_rootfs.sh" prepare
fi
if [[ "$1" == full ]];then
    # configure ccache
    if [ ${HR_CCACHE_SUPPORT} = "true" ]
    then
        echo "ccache function on."
        export CCACHE_COMMAND=ccache
        ${CCACHE_COMMAND} -M 10G
        # export CROSS_COMPILE="${SRC_PREBUILTS_DIR}/host/ccache/bin/ccache $CROSS_COMPILE"
        export APPEND_CXX_OPTIONS="-DCMAKE_CXX_COMPILER="${CCACHE_COMMAND}" -DCMAKE_CXX_COMPILER_ARG1="${CROSS_COMPILE}g++" -DCMAKE_C_COMPILER="${CCACHE_COMMAND}" -DCMAKE_C_COMPILER_ARG1="${CROSS_COMPILE}gcc""
    else
        echo "ccache function off."
        export APPEND_CXX_OPTIONS=""
        export CCACHE_COMMAND=""
    fi

    # check rootfs before usage
    if [ -f "${SRC_ROOTFS_DIR}/source/scripts/make_rootfs.sh" ]; then
        bash "${SRC_ROOTFS_DIR}/source/scripts/make_rootfs.sh" make
    fi

    # download package
    bash "${SRC_CORE_SCRIPTS_DIR}/install_deb_pkg.sh" || {
        echo "deb package download failed : $?"
        exit 1
    }

    # configure python environment
    # cd ${OUTPUT_DIR}
    if [ ! -z "$is_in_docker" ];then
        py_venv_path="/root/.local/build-python3-env"
    else
        py_venv_path="${HOME}/.local/build-python3-env"
    fi
    py_venv_activate="${py_venv_path}/bin/activate"

    function py_ver_satisfied()
    {
        origPy3Ver="$(python3 --version 2>&1)"
        origPy3Ver=${origPy3Ver#* }
        ver_nums=(${origPy3Ver//./ })
        # requirement: ver_nums[0]: Major >= 3, ver_nums[1]: Minior >= 8
        if [ "${ver_nums[0]}" -lt 3 ] || [ "${ver_nums[1]}" -lt 8 ];then
            echo 0
        else
            echo 1
        fi
    }
    RED="\033[0;31m"
    GREEN="\033[0;32m"
    NC="\033[0m"

    if [ ! -f "${py_venv_activate}" ];then
        echo -e "Python3 virtual environment is ${RED}NOT${NC} properly set up!"
        echo -e "Executing \"bash install_host_deps.sh\""
        bash build_tools/hobot_tools/install_host_deps.sh || {
            echo -e "bash install_host_deps.sh ${RED}FAILED${NC} with error: $?!"
            return 1
        }
    fi
    source "${py_venv_activate}"

    if [ "$(py_ver_satisfied)" -ne 1 ];then
        echo -e "Python virtual environment corrupted! Python version less than Python3.8!"
        echo -e "${RED}REMOVING${NC} virtual environment and retry venv setup!"
        deactivate
        (set -x; rm -rf ${py_venv_path})
        echo -e "Executing \"bash install_host_deps.sh\""
        bash build_tools/hobot_tools/install_host_deps.sh || {
            echo -e "bash install_host_deps.sh ${RED}FAILED${NC} with error: $?!"
            return 1
        }
        source "${py_venv_activate}"
    fi
    echo -e "Python virtual environment set up ${GREEN}successful${NC}, use bash cmd: \"deactivate\" to exit."
fi
# configure compilation parameter completion
complete -W "all cleanall diskimg otapackage bootloader uboot kernel hbre system info testapp external debs sdk yocto bootpkg docker" build.sh

echo "========================================="
printconfig BOARD_CONFIG
printconfig ARCH
printconfig CROSS_COMPILE
printconfig HR_TARGET_VENDOR
printconfig HR_TARGET_PROJECT
printconfig HR_TARGET_MODE
printconfig HR_TARGET_BIT
if [ ! "$qnx" = "y" ]; then
    printconfig KERNEL_VER
fi
echo "========================================="

# Define shortcut functions
source ${SRC_CORE_SCRIPTS_DIR}/handle_shortcuts.sh
export MENUCONFIG_ENVSETUP="true"
echo "========================================="
