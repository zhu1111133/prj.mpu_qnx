#!/bin/bash
set -e
platform_setup()
{
    echo "Horizon platform setup..." 
    export RB_CUSTOMER_NAME=${CUSTOMER}
    export PF_SDK_ROOT=$ROOT_PATH/chipcode/j6e_sdk_qnx
    pushd $PF_SDK_ROOT > /dev/null
    if [ "$BUILD_TYPE"=="$DEBUG" ]; then
        make CHIP_DIR=j6 j6e_midtrim_defconfig
    elif [ "$BUILD_TYPE"=="$REL" ]; then
        make CHIP_DIR=j6 j6e_midtrim_defconfig
    fi

    if [ "${BUILD_WITH_DOCKER}" = 'true' ]; then
        source envsetup.sh
    else
        source envsetup.sh full
    fi

    tmp_environment_variables=$HR_TOP_DIR/out/tmp_environment_variables.sh
    if [ -e $tmp_environment_variables ]; then
        rm -rf $tmp_environment_variables
    fi
    echo "export ROOT_PROJECT_PATH=$ROOT_PATH" >> $tmp_environment_variables
    echo "export ROOT_VRTE_PATH=$ROOT_PATH/autosar_adaptive/vrte_linux" >> $tmp_environment_variables
    echo "export ROOT_CUSTOMER_PATH=$ROOT_CUSTOMER_PATH" >> $tmp_environment_variables
    echo "export RB_BUILD_TYPE=$BUILD_TYPE" >> $tmp_environment_variables
    echo "export RB_CUSTOMER_NAME=$CUSTOMER" >> $tmp_environment_variables
    echo "export RB_VEHICLE_TYPE=$VEHICLE_TYPE" >> $tmp_environment_variables
    echo "export RB_HARDWARE_TYPE=$HARDWARE_TYPE" >> $tmp_environment_variables
    echo "export RB_TARGET_ARCHITECTURE=$TARGET_ARCHITECTURE" >> $tmp_environment_variables
    echo "export VRTEB_SDK_COMPILER_HOME1=${OUT_TOOLCHAIN_DIR}arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/bin" >> $tmp_environment_variables
    #Override PART_BUILD_WITH_KMS_KEYS with input
    if [ -n "${PART_BUILD_WITH_KMS_KEYS_IN}" ] && [ "${PART_BUILD_WITH_KMS_KEYS_IN}" = "y" ]; then
        echo 'export PART_BUILD_WITH_KMS_KEYS="y"' >> $tmp_environment_variables
    else
        echo 'export PART_BUILD_WITH_KMS_KEYS="n"' >> $tmp_environment_variables
    fi

    chmod 755 $tmp_environment_variables

    popd > /dev/null
}

platform_build()
{
    echo "Horizon platform build JETOUR project......"
    echo "PF_SDK_ROOT=$PF_SDK_ROOT"
	local ret=0
    if [ $# -lt 2 ]; then
        return 1
    fi

    local action=$1
    local modulename=$2
    pushd $PF_SDK_ROOT > /dev/null

    if [ "$action" = "print" ]; then
        bd print_mod all
		ret=$?
    elif [ "$action" = "clean" ]; then
        if [ "$modulename" = "all" ]; then
            #bd cleanall
            bd clean_out
            ret=$?
            if [ $ret -eq 0 ]; then
                #bd clean_ccache
                rm -rf ${HR_TOP_DIR}/out
                ret=$?
            fi
        else
            bd clean $modulename
            ret=$?
        fi
    elif [ "$action" = "build" ]; then
        if [ "$modulename" = "all" ]; then
            source ${ROOT_PATH}/build/core/copy_rpu_bin_j6e.sh
            copy_rpu_bin
            if [ "${BUILD_MODULES_ONLY}" = 'true' ]; then
                echo "Compile all modules only!"
                if [ "${BUILD_WITH_DOCKER}" = 'true' ]; then
                    $HR_TOP_DIR/build.sh docker allmodules
                    ret=$?
                else
                    $HR_TOP_DIR/build.sh allmodules
                    ret=$?
                fi
            else
                $HR_TOP_DIR/build.sh docker allwithvrte
                ret=$?
                if [ $ret -eq 0 ] && $BUILD_HR_OTAPKG; then
                    echo "Build ota pkg $BUILD_HR_OTAPKG"
                    bd otapackage all
                    ret=$?           
                fi
                if [ $ret -eq 0 ] && $BUILD_DISK_IMG; then
                    echo "Build disk image $BUILD_HR_OTAPKG"
                    bd img disk
                    ret=$?
                fi
                if [ $ret -eq 0 ] && $BUILD_RECOVERY_IMG; then
                    echo "Build recovery image $BUILD_RECOVERY_IMG"
                    bd img recovery
                    ret=$?
                fi
                if [ $ret -eq 0 ] && $BUILD_UFS_IMG; then
                    echo "Build ufs_disk image $BUILD_UFS_IMG"
                    bd img ufs_disk
                    ret=$?
                fi
                if [ $ret -eq 0 ]; then
                    $HR_TOP_DIR/build.sh docker installsymbols
                    ret=$?
                fi
            fi
        else
            $HR_TOP_DIR/build.sh docker modulewithvrte $modulename
            ret=$?
        fi
    fi

    popd > /dev/null

	return $ret
}


