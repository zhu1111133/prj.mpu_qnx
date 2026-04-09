#!/bin/bash
set -e

platform_setup()
{
    echo "Horizon platform setup..."
    set -e

    export RB_CUSTOMER_NAME=${CUSTOMER}
    PF_SDK_ROOT=$ROOT_PATH/chipcode/j6b_sdk
    pushd $PF_SDK_ROOT > /dev/null
    if [ "$BUILD_TYPE" = "debug" ] && [ "$DV_VARIANT" = "false" ]; then
        make CHIP_DIR=j6 j6b_mpc4_debug_defconfig
    elif [ "$BUILD_TYPE" = "debug" ] && [ "$DV_VARIANT" = "true" ]; then
        make CHIP_DIR=j6 j6b_mpc4_dvt_debug_defconfig
    elif [ "$BUILD_TYPE" = "release" ] && [ "$DV_VARIANT" = "false" ]; then
        make CHIP_DIR=j6 j6b_mpc4_release_defconfig
    else
        echo "Build type or DV test parameter is invalid"
        echo "BUILD_TYPE: $BUILD_TYPE, DV_VARIANT: $DV_VARIANT"
    fi

    sed -i '/^export QTD_ENABLE=.*/c\export QTD_ENABLE="yes"' out/.config

    source envsetup.sh full

    # Restore CCACHE_DIR if set by pipeline (envsetup.sh overrides it to out/.ccache)
    if [ -n "${PIPELINE_CCACHE_DIR:-}" ]; then
      export CCACHE_DIR="${PIPELINE_CCACHE_DIR}"
      # Normalize absolute paths so cache hits work across different workspace dirs
      # (e.g. /__w/2/s vs /__w/3/s)
      export CCACHE_BASEDIR="${ROOT_PATH}"
      # Use compiler content hash instead of mtime (Conan re-extracts change mtime)
      export CCACHE_COMPILERCHECK=content
      echo "[INFO] Restored CCACHE_DIR from pipeline: ${CCACHE_DIR}"
      echo "[INFO] CCACHE_BASEDIR: ${CCACHE_BASEDIR}"
      echo "[INFO] CCACHE_COMPILERCHECK: ${CCACHE_COMPILERCHECK}"
      # Re-apply ccache max size since envsetup.sh set it on the wrong directory
      if command -v ccache &> /dev/null; then
        ccache -M 10G
        ccache -z
        echo "[INFO] ccache max size set to 10G, statistics zeroed"
      fi
    fi

    tmp_environment_variables=$HR_TOP_DIR/out/tmp_environment_variables.sh
    if [ -e $tmp_environment_variables ]; then
        rm -rf $tmp_environment_variables
    fi
    echo "export ROOT_PROJECT_PATH=$ROOT_PATH" >> $tmp_environment_variables
    echo "export ROOT_CUSTOMER_PATH=$ROOT_CUSTOMER_PATH" >> $tmp_environment_variables
    echo "export RB_BUILD_TYPE=$BUILD_TYPE" >> $tmp_environment_variables
    echo "export RB_CUSTOMER_NAME=$CUSTOMER" >> $tmp_environment_variables
    echo "export PROJECT_VARIANT=$PROJECT_VARIANT" >> $tmp_environment_variables
    echo "export RB_TARGET_ARCHITECTURE=$TARGET_ARCHITECTURE" >> $tmp_environment_variables
    echo "export VRTEB_SDK_COMPILER_HOME1=${OUT_TOOLCHAIN_DIR}arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/bin" >> $tmp_environment_variables
    echo "export SW_version=$SW_VERSION" >> $tmp_environment_variables
    echo "export RB_VRTE_6I_SDK_QNX8_HOME="$QNX_BASE"" >> $tmp_environment_variables

    chmod 755 $tmp_environment_variables

    popd > /dev/null
}

platform_build()
{
    echo "Horizon platform build......"
    echo "PF_SDK_ROOT=$PF_SDK_ROOT"
	local ret=0
    if [ $# -lt 2 ]; then
        return 1
    fi

    local action=$1
    local modulename=$2
    local project_variant=$3
    pushd $PF_SDK_ROOT > /dev/null

    if [ "$action" = "print" ]; then
        build.sh print_mod all
		ret=$?
    elif [ "$action" = "clean" ]; then
        if [ "$modulename" = "all" ]; then
            build.sh cleanall
            ret=$?
            if [ $ret -eq 0 ]; then
                #bd clean_ccache
                rm -rf ${HR_TOP_DIR}/out
                ret=$?
            fi
        else
            build.sh clean $modulename
            ret=$?
        fi
    elif [ "$action" = "build" ]; then
        if [ "$modulename" = "all" ]; then
            source ${ROOT_PATH}/build/core/copy_rpu_bin.sh "$project_variant"
            copy_rpu_bin 
            if [ "${BUILD_MODULES_ONLY}" = 'true' ]; then
                echo "Compile all modules only!"
                $HR_TOP_DIR/build.sh allmodules
                ret=$?
            else
                $HR_TOP_DIR/build.sh allwithvrte
                ret=$?

                echo "Build recovery image"
                build.sh img recovery
                ret=$?

                if [ $ret -eq 0 ]; then
                    $HR_TOP_DIR/build.sh installsymbols
                    ret=$?
                fi
            fi
        else
            $HR_TOP_DIR/build.sh modulewithvrte $modulename
            ret=$?
        fi
    fi

    popd > /dev/null

	return $ret
}


