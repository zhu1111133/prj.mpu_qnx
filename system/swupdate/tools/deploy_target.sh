#!/bin/bash  -e
FS1_IP=10.175.116.125
portFS1=22
bin_dir=_bin_qnx_aarch64
ln_arch=aarch64

local_path=$(pwd)/

QNX_TARGET=${HOME}/qnx710/target/qnx7
###############################################################################
# Functions
###############################################################################
deploy_test()
{
    echo "Deploying Housekeeping... FS"
    sshpass -p root ssh -p ${portFS1} -o StrictHostKeyChecking=no root@${FS1_IP} exit

    cd ${local_path}/build/${bin_dir}/bin/

    #copy binaries
    echo "copy binaries to ${FS1_IP} ${portFS1}"
    for file in * ; do sshpass -p root scp -P ${portFS1} -r  ${local_path}/build/${bin_dir}/bin/$file root@${FS1_IP}:/opt/app/;done
    #make binaries executable
    echo "make binaries executable"
    sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "chmod -R 777 /opt/app/*"

    echo "Please reboot Housekeeping"
}

deploy_app()
{
    echo "Deploying Application...."
    sshpass -p root ssh -p ${portHK} -o StrictHostKeyChecking=no root@${HK_IP} exit

    #remove old binaries
    echo "Removing old files on ${HK_IP} ${portHK}"
    cd ${SCRIPTPATH}/../build/${bin_dir}/bin/
    for file in * ; do sshpass -p root ssh -p ${portHK} root@${HK_IP} "slay $file"; done
    for file in * ; do sshpass -p root ssh -p ${portHK} root@${HK_IP} "rm /opt/app/$file"; done

    #copy binaries
    echo "copy binaries to ${HK_IP} ${portHK}"
    sshpass -p root ssh -p ${portHK} root@${HK_IP} "mkdir -p /opt/app/"
    for file in * ; do sshpass -p root scp -P ${portHK} -r  ${SCRIPTPATH}/../build/${bin_dir}/bin/$file root@${HK_IP}:/opt/app/;done
    for file in * ; do sshpass -p root ssh -p ${portHK} root@${HK_IP} "chmod -R 777 /opt/app/$file";done

    #make binaries executable
    echo "make binaries executable"
    sshpass -p root ssh -p ${portHK} root@${HK_IP} "chmod -R 777 /opt/app/*"

}

aarch64_deploy()
{
    echo "1 - Deploy App and vrte"
    echo "2 - Exit  "
    read -p  "Select your action:" M

    if [ "${M}x" == "1x" ]; then
        deploy_test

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
  aarch64_deploy
  RETURN_CODE=$?
else
  printf "Not a valid run option: \n"
fi

# Hanlde errors
if [ "$RETURN_CODE" -eq "2" ]; then
    echo "delpoy aarch64 faild"
fi