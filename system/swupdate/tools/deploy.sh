#!/bin/bash  -e
HK_IP=127.0.0.1
FS1_IP=127.0.0.1
portHK=2211
portFS1=2210
bin_dir=_bin_qnx_x86_64
ln_arch=x86_64

local_path=$(pwd)/

QNX_TARGET=${HOME}/qnx710/target/qnx7
###############################################################################
# Functions
###############################################################################
deploy_fs()
{
    echo "Deploying Housekeeping... FS"
    sshpass -p root ssh -p ${portFS1} -o StrictHostKeyChecking=no root@${FS1_IP} exit
    #creating symlinks for apps
    echo "creating symlink for apps ${FS1_IP} ${portFS1}"
    sshpass -p root scp -P ${portFS1} "${QNX_TARGET}/${ln_arch}/bin/ln" root@${FS1_IP}:/tmp/ln
    sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "chmod 777 /tmp/ln"
    sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "mkdir -p /opt/vrte/dynamic/app"
    sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "/tmp/ln -s -f /opt/vrte/dynamic/app /opt"
    sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "rm /tmp/ln"

    #remove old binaries
    echo "Removing old files on ${FS1_IP} ${portFS1}"

    cd ${local_path}/build/${bin_dir}/fs1/opt/app/
    for file in * ; do sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "slay $file"; done
    for file in * ; do sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "rm /opt/app/$file"; done
    cd ${local_path}


    if [ -d "${local_path}/build/${bin_dir}/fs1/opt/vrte/stm-project/bin/" ]; then
        cd ${local_path}/build/${bin_dir}/fs1/opt/vrte/stm-project/bin/
        for file in * ; do sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "slay $file"; done
        for file in * ; do sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "rm /opt/vrte/stm-project/bin/$file"; done
    fi


    cd ${local_path}

    #copy binaries
    echo "copy binaries to ${FS1_IP} ${portFS1}"
    sshpass -p root scp -P ${portFS1} -r  ${local_path}/build/${bin_dir}/fs1/opt/ root@${FS1_IP}:/
    #make binaries executable
    echo "make binaries executable"
    sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "chmod -R 777 /opt/app/*"
    sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "chmod -R 777 /opt/vrte/rb-com/bin/*"
    sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "chmod 777 /opt/vrte/etc/*"
    sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "chmod -R 777 /opt/vrte/stm-project/bin/*"

    echo "Please reboot Housekeeping"
}

deploy_hk()
{
    echo "Deploying Housekeeping... HK"
    sshpass -p root ssh -p ${portHK} -o StrictHostKeyChecking=no root@${HK_IP} exit
    #creating symlinks for apps
    echo "creating symlink for apps ${HK_IP} ${portHK}"
    sshpass -p root scp -P ${portHK} "${QNX_TARGET}/${ln_arch}/bin/ln" root@${HK_IP}:/tmp/ln
    sshpass -p root ssh -p ${portHK} root@${HK_IP} "chmod 777 /tmp/ln"
    sshpass -p root ssh -p ${portHK} root@${HK_IP} "mkdir -p /opt/vrte/dynamic/app"
    sshpass -p root ssh -p ${portHK} root@${HK_IP} "/tmp/ln -s -f /opt/vrte/dynamic/app /opt"
    sshpass -p root ssh -p ${portHK} root@${HK_IP} "rm /tmp/ln"

    #remove old binaries
    echo "Removing old files on ${HK_IP} ${portHK}"

    cd ${local_path}/build/${bin_dir}/hk/opt/app/
    for file in * ; do sshpass -p root ssh -p ${portHK} root@${HK_IP} "slay $file"; done
    for file in * ; do sshpass -p root ssh -p ${portHK} root@${HK_IP} "rm /opt/app/$file"; done
    cd ${local_path}

    if [ -d "${local_path}/build/${bin_dir}/hk/opt/vrte/stm-project/bin/" ]; then
        cd ${local_path}/build/${bin_dir}/hk/opt/vrte/stm-project/bin/
        for file in * ; do sshpass -p root ssh -p ${portHK} root@${HK_IP} "slay $file"; done
        for file in * ; do sshpass -p root ssh -p ${portHK} root@${HK_IP} "rm /opt/vrte/stm-project/bin/$file"; done
    fi

    cd ${local_path}

    #copy binaries
    echo "copy binaries to ${HK_IP} ${portHK}"
    sshpass -p root scp -P ${portHK} -r  ${local_path}/build/${bin_dir}/hk/opt/ root@${HK_IP}:/
    #make binaries executable
    echo make binaries executable
    sshpass -p root ssh -p ${portHK} root@${HK_IP} "chmod -R 777 /opt/app/*"
    sshpass -p root ssh -p ${portHK} root@${HK_IP} "chmod -R 777 /opt/vrte/rb-com/bin/*"
    sshpass -p root ssh -p ${portHK} root@${HK_IP} "chmod 777 /opt/vrte/etc/*"
    sshpass -p root ssh -p ${portHK} root@${HK_IP} "chmod -R 777 /opt/vrte/stm-project/bin/*"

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

###############################################################################
# Functions
###############################################################################
deploy_ut()
{
    echo "copy ut binaries to ${FS1_IP}"
    echo "---------------------------------------------------------"
    sshpass -p root ssh -p ${portFS1} -o StrictHostKeyChecking=no root@${FS1_IP} exit

    #remove old binaries
    #copy binaries
pushd  ${SCRIPTPATH}/build/${bin_dir}/bin/ > /dev/null
    ut_files=`ls test_*`
    for file in ${ut_files} ; do sshpass -p root scp -P ${portFS1} -r $file  root@${FS1_IP}:/opt/app/;echo "==> $file"; done
popd > /dev/null

pushd  ${SCRIPTPATH}/build/${bin_dir}/lib/ > /dev/null
    ut_files=`ls lib*.so`
    for file in ${ut_files} ; do sshpass -p root scp -P ${portFS1} -r $file  root@${FS1_IP}:/opt/app/;echo "==> $file"; done
popd > /dev/null

    sshpass -p root scp -P ${portFS1} -r ${SCRIPTPATH}/tools/run_gtest_on_targer.sh  root@${FS1_IP}:/opt/app/;echo "==> run_gtest_on_targer.sh"
    #make binaries executable
    echo "make binaries executable"
    sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "chmod -R 777 /opt/app/*"

    echo "---------------------------------------------------------"
}

deploy_aarch64_ut()
{
    echo "copy aarch64 binaries to ${FS1_IP}"
    echo "---------------------------------------------------------"
    sshpass -p root ssh -p ${portFS1} -o StrictHostKeyChecking=no root@${FS1_IP} exit

    #remove old binaries
    #copy binaries
pushd  ${SCRIPTPATH}/build/_bin_qnx_aarch64/bin/ > /dev/null
    ut_files=`ls test_*`
    for file in ${ut_files} ; do sshpass -p root scp -P ${portFS1} -r $file  root@${FS1_IP}:/opt/app/;echo "==> $file"; done
popd > /dev/null

#pushd  ${SCRIPTPATH}/build/_bin_qnx_aarch64/lib/ > /dev/null
#    ut_files=`ls lib*.so`
#    for file in ${ut_files} ; do sshpass -p root scp -P ${portFS1} -r $file  root@${FS1_IP}:/opt/app/;echo "==> $file"; done
#popd > /dev/null

    sshpass -p root scp -P ${portFS1} -r ${SCRIPTPATH}/tools/run_gtest_on_targer.sh  root@${FS1_IP}:/opt/app/;echo "==> run_gtest_on_targer.sh"
    #make binaries executable
    echo "make binaries executable"
    sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "chmod -R 777 /opt/app/*"

    echo "---------------------------------------------------------"
}

deploy_examples()
{
    echo "copy example binaries to ${FS1_IP}"
    echo "---------------------------------------------------------"
    sshpass -p root ssh -p ${portFS1} -o StrictHostKeyChecking=no root@${FS1_IP} exit

    #remove old binaries
    #copy binaries
pushd  ${SCRIPTPATH}/build/${bin_dir}/bin/ > /dev/null
    ut_files=`ls test_*`
    for file in ${ut_files} ; do sshpass -p root scp -P ${portFS1} -r $file  root@${FS1_IP}:/opt/app/;echo "==> $file"; done
popd > /dev/null

pushd  ${SCRIPTPATH}/build/${bin_dir}/lib/ > /dev/null
    ut_files=`ls lib*.so`
    for file in ${ut_files} ; do sshpass -p root scp -P ${portFS1} -r $file  root@${FS1_IP}:/opt/app/;echo "==> $file"; done
popd > /dev/null

    #make binaries executable
    echo "make binaries executable"
    sshpass -p root ssh -p ${portFS1} root@${FS1_IP} "chmod -R 777 /opt/app/*"

    echo "---------------------------------------------------------"
}

x86_deploy()
{
    echo "1 - Deploy HK and FS1"
    echo "2 - Deploy HK "
    echo "3 - Deploy FS1"
    echo "4 - Deploy App"
    echo "5 - Deploy UT(x86)"
    echo "6 - Deploy examples"
    echo "7 - Deploy UT(aarch64)"
    echo "8 - Exit  "
    read -p  "Select your action:" M

    if [ "${M}x" == "1x" ]; then
        deploy_fs
        deploy_hk
    elif [ "${M}x" == "2x" ]; then
        deploy_hk
    elif [ "${M}x" == "3x" ]; then
        deploy_fs
    elif [ "${M}x" == "4x" ]; then
        deploy_app
    elif [ "${M}x" == "5x" ]; then
        deploy_ut
    elif [ "${M}x" == "6x" ]; then
        deploy_examples
    elif [ "${M}x" == "7x" ]; then
        deploy_aarch64_ut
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
  x86_deploy
  RETURN_CODE=$?
else
  printf "Not a valid run option: \n"
fi

# Hanlde errors
if [ "$RETURN_CODE" -eq "2" ]; then
    echo "delpoy x86 faild"
fi