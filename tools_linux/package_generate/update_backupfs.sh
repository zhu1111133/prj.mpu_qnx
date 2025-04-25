#!/bin/bash

#set -eu

ROOT_PATH=$(pwd)
ROOT_BUILD_PATH=${ROOT_PATH}/build_firmware
BACKUP_PATH=${ROOT_BUILD_PATH}/firmware

ETHERNET=""
BUILDINFO=""
IMGDIR=""

print_usage () {
    echo -en "Build backup firmware img\n"
    echo -en "Use -E to define the ethernet path\n"
    echo -en "Use -B to define the buildinfo path\n"
    echo -en "Use -I to define the img path\n"
}

update_firmware_fs()
{
    if [ -z "${ETHERNET}" ]; then
        echo "ERROR: ETHERNET variable is not set."
        print_usage
        return 1
    fi

    if [ -z "${IMGDIR}" ]; then
        echo "ERROR: IMGDIR variable is not set."
        print_usage
        return 1
    fi

    BACKUP_TEMP_PATH=${BACKUP_PATH}/backup_temp
    rm -rf ${BACKUP_PATH}/* || { echo "ERROR: Failed to delete directory ${BACKUP_PATH}/*"; return 1; }

    #Generate app_1 for HSM etc
    app1_cmd="${ROOT_PATH}/package_generate -A ${IMGDIR} -O ${BACKUP_TEMP_PATH} -b"
    echo -e "generate app_1 package using ${app1_cmd}"
    $app1_cmd || { echo "ERROR: calling $app1_cmd failure"; return 1; }
    unzip ${BACKUP_TEMP_PATH}/update.zip -d ${BACKUP_TEMP_PATH}/update || { echo "ERROR: Failed to unzip update.zip"; return 1; }
    unzip ${BACKUP_TEMP_PATH}/update/app_1 -d ${BACKUP_TEMP_PATH}/update/app1 || { echo "ERROR: Failed to unzip app_1"; return 1; }
    mkdir -p ${BACKUP_PATH}/ucm || { echo "ERROR: Failed to create directory ${BACKUP_PATH}/ucm"; return 1; }
    cp ${BACKUP_TEMP_PATH}/update/app1/artefact_0/clone.zip ${BACKUP_PATH}/ucm/clone.zip || { echo "ERROR: Failed to cp clone.zip"; return 1;}
    rm -rf ${BACKUP_TEMP_PATH} || { echo "ERROR: Failed to delete directory ${BACKUP_PATH}"; return 1; }
    echo -e "******************generate app_1 end*********************"

    #Generate app_3 for eth
    app3_cmd="${ROOT_PATH}/package_generate -E ${ETHERNET} -O ${BACKUP_TEMP_PATH}"
    echo -e "generate app_3 package using ${app3_cmd}"
    $app3_cmd || { echo "ERROR: calling $app3_cmd failure"; return 1; }
    unzip ${BACKUP_TEMP_PATH}/update.zip -d ${BACKUP_TEMP_PATH}/update || { echo "ERROR: Failed to unzip update.zip"; return 1; }
    mkdir -p ${BACKUP_PATH}/fla || { echo "ERROR: Failed to create directory ${BACKUP_PATH}/fla"; return 1; }
    cp ${BACKUP_TEMP_PATH}/update/app_3 ${BACKUP_PATH}/fla/app_3 || { echo "ERROR: Failed to cp app_3"; return 1;}
    rm -rf ${BACKUP_TEMP_PATH} || { echo "ERROR: Failed to delete directory ${BACKUP_TEMP_PATH}"; return 1; }
    echo -e "******************generate app_3 end*********************"

    # Copy BUILDINFO if it is provided
    if [ -n "${BUILDINFO}" ]; then
        cp ${BUILDINFO} ${BACKUP_PATH} || { echo "ERROR: Failed to copy buildinfo ${BUILDINFO} file"; return 1; }
        echo -e "******************generate buildinfo end*********************"
    fi

    return 0
}

build_firmware_img()
{
    echo -e "******************start generate firmware.img******************"
    pushd  ${ROOT_PATH}/horizon_mkfs/bin
    rm -rf firmware.img || { echo "ERROR: Failed to delete firmware.img"; return 1; }
    ./mkuserimg_mke2fs ${BACKUP_PATH} firmware.img ext4 firmware 20447232 -D 20447232 -L firmware --inode_size 256 /${ROOT_PATH}/horizon_mkfs/file_contexts ||  { echo "ERROR: Failed to make firmware imag"; return 1; }
    mv firmware.img ${IMGDIR} ||  { echo "ERROR: Failed to move firmware.img to ${IMGDIR}"; return 1; }
    popd
    rm -rf ${ROOT_BUILD_PATH} || { echo "ERROR: Failed to delete directory ${ROOT_BUILD_PATH}"; return 1; }
    echo -e "******************generate firmware.img end******************"

    return 0
}

#opt
#echo $OPTIND
while getopts E:B:I:h OPT
do
    case $OPT in
        h)
            print_usage
            exit 0
            ;;
        E)
            ETHERNET=$OPTARG
            ;;
        B)
            BUILDINFO=$OPTARG
            ;;
        I)
            IMGDIR=$OPTARG
            ;;
        ?)
            echo "ERROR: unknown parameter \"$OPT\""
            exit 1
            ;;
    esac
done

update_firmware_fs && echo "Firmware fs updated successfully." || { echo "Update firmware fs failed."; exit 1; }

build_firmware_img && { echo "Build Firmware img successfully."; exit 0; } || { echo "Build firmware img failed."; exit 1; }




