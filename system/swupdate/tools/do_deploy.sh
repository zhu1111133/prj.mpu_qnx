#!/bin/bash  -e
TARGET_IP=10.175.116.125
TARGET_PORT=22
bin_dir=_bin_qnx_aarch64
local_path=$(pwd)/

QNX_TARGET=${HOME}/qnx710/target/qnx7

BUILD_PATH=${local_path}/build/WAVE3.3_P/debug/${bin_dir}/out/
###############################################################################
# Functions
###############################################################################

deploy_project()
{
    echo "Deploying Housekeeping... "
    sshpass -p root ssh -p ${TARGET_PORT} -o StrictHostKeyChecking=no root@${TARGET_IP} exit

    #remove old binaries
    echo "Removing old files on ${TARGET_IP} ${TARGET_PORT}"
    cd ${BUILD_PATH}/opt/app/

    for file in * ; do sshpass -p root ssh -p ${TARGET_PORT} root@${TARGET_IP} "slay $file"; done
    for file in * ; do sshpass -p root ssh -p ${TARGET_PORT} root@${TARGET_IP} "rm /opt/app/$file"; done
    cd ${local_path}

    if [ -d "${BUILD_PATH}/opt/vrte/stm-project/bin/" ]; then
        cd ${BUILD_PATH}/opt/vrte/stm-project/bin/
        for file in * ; do sshpass -p root ssh -p ${TARGET_PORT} root@${TARGET_IP} "slay $file"; done
        for file in * ; do sshpass -p root ssh -p ${TARGET_PORT} root@${TARGET_IP} "rm /opt/vrte/stm-project/bin/$file"; done
    fi

    cd ${local_path}

    #copy binaries
    echo "copy binaries to ${TARGET_IP} ${TARGET_PORT}"
    sshpass -p root scp -P ${TARGET_PORT} -r  ${BUILD_PATH}/opt/ root@${TARGET_IP}:/
    #make binaries executable
    echo "make binaries executable"
    sshpass -p root ssh -p ${TARGET_PORT} root@${TARGET_IP} "chmod -R 777 /opt/app/*"
    sshpass -p root ssh -p ${TARGET_PORT} root@${TARGET_IP} "chmod -R 777 /opt/vrte/rb-com/bin/*"
    sshpass -p root ssh -p ${TARGET_PORT} root@${TARGET_IP} "chmod 777 /opt/vrte/etc/*"
    sshpass -p root ssh -p ${TARGET_PORT} root@${TARGET_IP} "chmod -R 777 /opt/vrte/stm-project/bin/*"

    echo "Please reboot Housekeeping"
}

deploy_app_only()
{
    echo "Deploying Application...."
    sshpass -p root ssh -p ${TARGET_PORT} -o StrictHostKeyChecking=no root@${TARGET_IP} exit

    #remove old binaries
    echo "Removing old files on ${TARGET_IP} ${TARGET_PORT}"

    cd ${BUILD_PATH}/opt/app/
    for file in * ; do sshpass -p root ssh -p ${TARGET_PORT} root@${TARGET_IP} "slay $file"; done
    for file in * ; do sshpass -p root ssh -p ${TARGET_PORT} root@${TARGET_IP} "rm /opt/app/$file"; done

    #copy binaries
    echo "copy binaries to ${TARGET_IP} ${TARGET_PORT}"
    sshpass -p root ssh -p ${TARGET_PORT} root@${TARGET_IP} "mkdir -p /opt/app/"
    for file in * ; do sshpass -p root scp -P ${TARGET_PORT} -r  ${BUILD_PATH}/app/$file root@${TARGET_IP}:/opt/app/;done
    for file in * ; do sshpass -p root ssh -p ${TARGET_PORT} root@${TARGET_IP} "chmod -R 777 /opt/app/$file";done

    #make binaries executable
    echo "make binaries executable"
    sshpass -p root ssh -p ${TARGET_PORT} root@${TARGET_IP} "chmod -R 777 /opt/app/*"

}

deploy_main()
{
    echo "1 - Deploy VRTE"
    echo "2 - Exit  "
    read -p  "Select your action:" M

    if [ "${M}x" == "1x" ]; then
        deploy_project
    else
        printf "\naction choose error\n"
        exit 1
    fi

}


###############################################################################
# Main
###############################################################################
PARAM_MODE=$1

if [ $# = "0" ] ; then
  deploy_main
  RETURN_CODE=$?
else
  printf "Not a valid run option: \n"
fi

# Hanlde errors
if [ "$RETURN_CODE" -eq "2" ]; then
    echo "delpoy  faild"
fi