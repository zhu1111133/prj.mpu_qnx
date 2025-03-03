#! /bin/bash

CONAN_FILE=`pwd`/conanbuildinfo.cmake
NM_FILES=`pwd`/_bin
ROOT_PATH_PWD=`pwd`
VRTE_PATH=/opt/vrte
VRTE_LIB_DIR=$VRTE_PATH/lib
VRTE_BIN_DIR=$VRTE_PATH/bin
VRTE_ETC_DIR=$VRTE_PATH/etc
VRTE_TEST_DIR=$VRTE_PATH/share
DOCKER_PATH=`pwd`/ubuntu_tests
DOCKER_SHARED_FOLDER=$DOCKER_PATH/shared_folder
DOCKER_SDK_PATH=$DOCKER_PATH/sdk
DOCKER_SDK_LIB_DIR=$DOCKER_SDK_PATH/$VRTE_LIB_DIR
DOCKER_SDK_BIN_DIR=$DOCKER_SDK_PATH/$VRTE_BIN_DIR
DOCKER_SDK_ETC_DIR=$DOCKER_SDK_PATH/$VRTE_ETC_DIR
DOCKER_SDK_TEST_DIR=$DOCKER_SDK_PATH/$VRTE_TEST_DIR
DOCKER_SDK_NM_DIR=$DOCKER_SDK_PATH/$VRTE_PATH/nm-network-manager/bin
DOCKER_SDK_ECUCFG_DIR=$DOCKER_SDK_ETC_DIR/config
SUBNET=nm-test-net
SUBNETMASK=192.168.111.1/24
SHMSIZE=500000000
MQSIZE=50000000
MQMSG_SIZE=131072
UT_WAIT=60
QT_WAIT=600
debug_mode=OFF
COPY_RESULT=-c

CONAN_BIN_VARS="CONAN_COM-COMMUNICATION-MANAGER_ROOT"
CONAN_LIB_VARS="CONAN_SAFE-JSON-PARSER-LIB_ROOT CONAN_EXM-EXECUTIONCLIENT-LIB_ROOT CONAN_CORE-TYPES_ROOT CONAN_FLATCFG-LIB_ROOT CONAN_LOG-FRAMEWORK-IF_ROOT CONAN_LOG-FRAMEWORK-CORE_ROOT CONAN_LOG-DLT-LIB_ROOT CONAN_COM-COMMUNICATION-MANAGER_ROOT"

showHelp() {
    echo "./do_test_linux-conan.sh COMMAND [OPTION]"
    echo ""
    echo "COMMAND:"
    echo "createImage                         - creates the docker image containing all the test applications.
                                      Before using this command, the test artifacts should be created. The
                                      test artifacts can be crated by setting env variable CREATE_ARTIFACT=YES
                                      and using the './do_build_linux.sh' command"
    echo "clean                               - removes the created files from workarea"
    echo -e "Run a test by specifing the test name"
    echo "Unit tests list:"
    for test in $UT_list
    do
    echo "    "$test
    done
    echo "Quality tests list:"
    for test in $QT_list
    do
    echo "    "$test
    done
    echo "Binary tests list:"
    for test in $BT_list
    do
    echo "    "$test
    done
    echo "If the tests lists are empty , the docker image needs to be created first"
    echo "run_all                             - run all the unit and binary tests"
    echo "run_BT_all                          - run all the binary tests"
    echo "run_UT_all                          - run all the unit tests"
    echo "help                                - shows this help"
    echo ""
    echo "OPTIONS:"
    echo "-c                                  - copy logs to data directory"
}

if [[ -d "$DOCKER_SDK_TEST_DIR/tests/" ]]
then
    if [[ -d "$DOCKER_SDK_TEST_DIR/tests/VRTE_UT" ]]; then
        UT_list=`ls $DOCKER_SDK_TEST_DIR/tests/VRTE_UT`
    fi
    if [[ -d "$DOCKER_SDK_TEST_DIR/tests/VRTE_BT" ]]; then
        BT_list=`ls $DOCKER_SDK_TEST_DIR/tests/VRTE_BT`
    fi
fi

if [ $# -gt 2 ] ; then
    showHelp
    exit 1
fi

stopRunningContainers(){
    echo "Stop running nm_test containers ..."
    RUNNING_CONTAINERS=`docker ps --filter ancestor=nm_test -q`
    for CONTAINER in $RUNNING_CONTAINERS
    do
        echo "Killing container $CONTAINER ..."
        docker kill $CONTAINER
    done

    if [ -d $DOCKER_SHARED_FOLDER ] ; then
        echo "Removing shared folder logs ..."
        rm -rf $DOCKER_SHARED_FOLDER/*
    fi
}

stopRunningContainers

createDockerFile()
{
cat > $DOCKER_PATH/Dockerfile << EOF
FROM ubuntu:focal

# Define and install all required packages.
RUN /bin/bash -c 'apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y net-tools tcpdump'
RUN /bin/bash -c 'ln -s /lib64/ld-linux-x86-64.so.2 /lib/ld-linux-x86-64.so.2'

COPY sdk/ /

CMD /bin/bash

EOF
}

createEnvFile()
{
cat > $DOCKER_SDK_PATH/env.sh << EOF

export PATH=$VRTE_BIN_DIR:/bin:/usr/bin:/usr/local/bin:/opt/vrte/nm-network-manager/bin
export LD_LIBRARY_PATH=$VRTE_LIB_DIR:/lib:/usr/lib:/usr/local/lib

EOF
}

copyFiles(){
    local conanVars=$1
    local fileType=$2
    local dest=$3
    for conanVar in $conanVars; do
        echo $conanVar
        local src=`grep -E "set\($conanVar[[:space:]]\"(.*)\"\)" $CONAN_FILE | awk -F "\"" '{print $2}'`
        cp -r $src/$fileType/* $dest
        if [ $? != 0 ] ; then
            echo "Copy of $src/$fileType failed!!!"
        fi
    done
}

copyNmFiles(){
    cp -r $NM_FILES/nm-network-manager/bin/* $DOCKER_SDK_NM_DIR
    chmod 764 -R $DOCKER_SDK_NM_DIR
    cp -r $NM_FILES/share/* $DOCKER_SDK_TEST_DIR
    cp $ROOT_PATH_PWD/tests/common/logflatcfg/* $DOCKER_SDK_ECUCFG_DIR/ar-21-11
    chmod 777 $DOCKER_SDK_ECUCFG_DIR/ar-21-11/log_rb_nm__SWCL_flatcfg.bin
}

createTestImage() {

    if [ ! -f "$CONAN_FILE" ] || [ ! -d "$NM_FILES" ] ; then
        echo "Error: Conan file does not exist or Nm _bin folder is missing!"
        exit 1
    fi

    rm -rf $DOCKER_PATH
    mkdir -p $DOCKER_SHARED_FOLDER
    mkdir -p $DOCKER_SDK_LIB_DIR
    mkdir -p $DOCKER_SDK_BIN_DIR
    mkdir -p $DOCKER_SDK_TEST_DIR
    mkdir -p $DOCKER_SDK_NM_DIR
    mkdir -p $DOCKER_SDK_ECUCFG_DIR/ar-21-11

    copyFiles "$CONAN_LIB_VARS" lib $DOCKER_SDK_LIB_DIR
    copyFiles "$CONAN_BIN_VARS" rb-com/bin $DOCKER_SDK_BIN_DIR

    copyNmFiles
    createEnvFile

    chmod -R 764 $DOCKER_SDK_PATH
    # nm requires upper libstdc++.so.6.0.26
    # copy libstdc++.so.6 latest version in your linux, before createDockerFile
    cp /usr/lib/x86_64-linux-gnu/libstdc++.so.6.0.29 $DOCKER_PATH
    createDockerFile

    docker build --tag nm_test:latest $DOCKER_PATH
    docker network inspect "$SUBNET" 2&>/dev/null || docker network create --subnet="$SUBNETMASK" "$SUBNET"
}

if [ "$1" == "createImage" ] ; then
    createTestImage
    exit 0
fi

if [ "$1" = "help" ] ; then
    showHelp
    exit 0
fi

if [[ ! -d "$DOCKER_SDK_TEST_DIR/tests/" ]]
then
    echo -e "Tests folder not found!\nPlease check if the docker image was created"
    exit 1
fi

start_instance() {
    local IP="$1"
    local ENTRYPOINT_CMD="$2"
    
    if [ -z "$RUN_IN_BACKROUND" ] ; then
            gnome-terminal -- docker run --rm \
            -v $DOCKER_SHARED_FOLDER:/opt/shared_folder \
            --env SHARE_FOLDER=/opt/shared_folder \
            --entrypoint /bin/bash \
            --shm-size=$SHMSIZE \
            --network="$SUBNET" \
            --ip="$IP" \
            --ulimit msgqueue=$MQSIZE:$MQSIZE \
            --sysctl fs.mqueue.msgsize_max=$MQMSG_SIZE \
            -it nm_test \
            -c "$ENTRYPOINT_CMD"
    else
            docker run --rm \
            -d \
            -v $DOCKER_SHARED_FOLDER:/opt/shared_folder \
            --env SHARE_FOLDER=/opt/shared_folder \
            --entrypoint /bin/bash \
            --shm-size=$SHMSIZE \
            --network="$SUBNET" \
            --ip="$IP" \
            --ulimit msgqueue=$MQSIZE:$MQSIZE \
            --sysctl fs.mqueue.msgsize_max=$MQMSG_SIZE \
            -t nm_test \
            -c "$ENTRYPOINT_CMD"
    fi
}

saveLogs() {
    local LOG_LOCATION=$DOCKER_PATH/logs/$1_`date +%Y%m%d%H%M%S`
    mkdir -p $LOG_LOCATION
    cp -r $DOCKER_SHARED_FOLDER/* $LOG_LOCATION/

    if [ "$2" == $COPY_RESULT ] ; then
        mkdir -p data
        cp $DOCKER_SHARED_FOLDER/offline_*.xml data
    fi
}

waitForResult() {
    echo "Waiting for $2 to finish ..."
    local TIMEOUT=$1
    while [ $TIMEOUT -ne 0 ]
    do
        TIMEOUT=$((TIMEOUT-1))
        sleep 1
        if [ -f $DOCKER_SHARED_FOLDER/RESULT ] ; then
            local TEST_RESULT=`cat $DOCKER_SHARED_FOLDER/RESULT`
            echo "Test finished with code: $TEST_RESULT"
            saveLogs $2 $3
            exit $TEST_RESULT
        fi
    done
    
    echo "Test did not finish in time!"
    saveLogs $2 $3
    exit 1
}

run_UT()
{
    if [[ $(is_test_available $1) != 0 ]] ; then
        echo "Test not found: $1"
        showHelp
        exit 1
    fi
    local ENTRYPOINT_CMD='
    source /env.sh
    /opt/vrte/share/tests/VRTE_UT/'$1'/bin/FS1/'$1'  --gtest_output=xml:$SHARE_FOLDER/offline_'$1'_test_result.xml 2>&1  | tee $SHARE_FOLDER/'$1'.log
    echo ${PIPESTATUS[0]} > $SHARE_FOLDER/RESULT
    /bin/bash
    '

    if [[ $debug_mode == "ON" ]] ; then
        echo "ENTRYPOINT_CMD for $1:"
        echo "$ENTRYPOINT_CMD"
    fi

    start_instance "192.168.111.10" "$ENTRYPOINT_CMD"
    waitForResult $UT_WAIT $1 $2
}

run_BT()
{
    if [[ $(is_test_available $1) != 0 ]] ; then
        echo "Test not found: $1"
        showHelp
        exit 1
    fi

    local machines=`ls $DOCKER_SDK_TEST_DIR/tests/VRTE_BT/$1/bin | wc -l`
    local test_apps=`find $DOCKER_SDK_TEST_DIR/tests/VRTE_BT/$1/bin -iname "*_main_test_*" | wc -l`
    run_all_machines $1 $test_apps $machines VRTE_BT $2
}

run_all_machines()
{
    local CURRENT_MACHINE=1
    local NUMEBR_OF_MACHINES=$3

    if [[ $debug_mode == "ON" ]] ; then
        echo "IPs and entrypoint commands for $1"
    fi

    while [ $CURRENT_MACHINE -le $NUMEBR_OF_MACHINES ]
    do
        local ENTRYPOINT_CMD=$( create_ENTRYPOINT_CMD $1 $CURRENT_MACHINE $2 $4)

        local MACHINE_IP=192.168.111.`expr $CURRENT_MACHINE "+" 9`

        if [[ $debug_mode == "ON" ]] ; then
            echo "IP_MACHINE$CURRENT_MACHINE: $MACHINE_IP"
            echo "ENTRYPOINT_CMD$CURRENT_MACHINE:"
            echo "$ENTRYPOINT_CMD"
        fi
        start_instance $MACHINE_IP "$ENTRYPOINT_CMD"

        CURRENT_MACHINE=$((CURRENT_MACHINE+1))
    done
    waitForResult $QT_WAIT $1 $5
}

#input parameters : 1-test name , 2-machine number , 3-number of applications 4-test type
create_ENTRYPOINT_CMD()
{
    local retval+='
    source /env.sh
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/etc/config/ar-21-11
    export PROCESSIDENTIFIER="rb_nm"
    tcpdump -n -i eth0 -s 0 -w $SHARE_FOLDER/M'$2'.cap &
    sleep 1
    arapipcd 2&> $SHARE_FOLDER/arapipcd_M'$2'.log &
    '

    if [[ $1 = BT_NmSetFatal_UnsetEnv_BT ]] ; then
        local retval+='
        sleep 1
        ./opt/vrte/share/tests/'$4'/'$1'/bin/FS'$2'/config/nm_start.sh 2&> $SHARE_FOLDER/rb-nm_M'$2'.log &
        '
    elif [[ $1 = BT_NmSetFatal_NoConfigFile_BT ]] ; then
        local retval+='
        export NM_CONFIGURATION=/opt/vrte/nm-network-manager/bin/xx_nm_config.json
        sleep 1
        ./opt/vrte/share/tests/'$4'/'$1'/bin/FS'$2'/config/nm_start.sh 2&> $SHARE_FOLDER/rb-nm_M'$2'.log &
        '
    else
        #For testing when the path of the non-existent config file is set in the environment variable
        local retval+='
        first_nm_cfg_json=`ls opt/vrte/share/tests/'$4'/'$1'/bin/FS'$2'/config | grep \.json | head -n1`
        export NM_CONFIGURATION=/opt/vrte/nm-network-manager/bin/"$first_nm_cfg_json"
        end_nm_cfg_json=`ls opt/vrte/share/tests/'$4'/'$1'/bin/FS'$2'/config | grep \.json | tail -n1`
        cp ./opt/vrte/share/tests/'$4'/'$1'/bin/FS'$2'/config/"$end_nm_cfg_json" ./opt/vrte/nm-network-manager/bin/
        cp ./opt/vrte/share/tests/'$4'/'$1'/bin/FS'$2'/config/"$end_nm_cfg_json" $SHARE_FOLDER/
        sleep 1
        ./opt/vrte/share/tests/'$4'/'$1'/bin/FS'$2'/config/nm_start.sh 2&> $SHARE_FOLDER/rb-nm_M'$2'.log &
        '
    fi

    local apps=`ls $DOCKER_PATH/sdk/opt/vrte/share/tests/$4/$1/bin/FS$2 -p | grep -v /`
    for app in $apps
    do
        retval+='
        sleep 1'
        if [[ $app == *_main_test_* ]] ; then
            if [[ $3 == 1 ]] ; then
                retval+='
                /opt/vrte/share/tests/'$4'/'$1'/bin/FS'$2'/'$app' --gtest_output=xml:$SHARE_FOLDER/offline_'$1'_test_result.xml 2>&1 | tee $SHARE_FOLDER/'$app'.log
                echo ${PIPESTATUS[0]} > $SHARE_FOLDER/RESULT'
            else
                retval+='
                /opt/vrte/share/tests/'$4'/'$1'/bin/FS'$2'/'$app' --gtest_output=xml:$SHARE_FOLDER/offline_'$1'_test_result.xml 2>&1 | tee $SHARE_FOLDER/'$app'.log && echo ${PIPESTATUS[0]} > $SHARE_FOLDER/RESULT_'$app' &
                '
            fi
        else
            retval+='
            /opt/vrte/share/tests/'$4'/'$1'/bin/FS'$2'/'$app' 2>&1 | tee $SHARE_FOLDER/'$app'.log &'
        fi
    done

    retval+='
    /bin/bash
    '

    echo "$retval"
}

is_test_available()
{
    if [[ $1 == *_UT ]] ; then
        echo $UT_list | grep -w -q $1
    elif [[ $1 == *_BT ]] ; then
        echo $BT_list | grep -w -q $1
    else
        echo $QT_list | grep -w -q $1
    fi
    echo $?
}

run_all()
{
    local failed_tests=""

    for UT in $UT_list
    do
        (run_UT $UT $1)
        if [[ $? != 0 ]] ; then
        failed_tests+=$UT' '
        fi
        stopRunningContainers
        sleep 1
    done

    for BT in $BT_list
    do
        (run_BT $BT $1)
        if [[ $? != 0 ]] ; then
        failed_tests+=$BT' '
        fi
        stopRunningContainers
        sleep 1
    done

    if [[ failed_tests != "" ]] ; then
        echo "failed tests: $failed_tests"
        exit 1
    fi
}
run_UT_all()
{
    local failed_tests=""

    for UT in $UT_list
    do
        (run_UT $UT $1)
        if [[ $? != 0 ]] ; then
        failed_tests+=$UT' '
        fi
        stopRunningContainers
        sleep 1
    done

    if [[ failed_tests != "" ]] ; then
        echo "failed tests: $failed_tests"
        exit 1
    fi
}
run_BT_all()
{
    local failed_tests=""

    for BT in $BT_list
    do
        (run_BT $BT $1)
        if [[ $? != 0 ]] ; then
        failed_tests+=$BT' '
        fi
        stopRunningContainers
        sleep 1
    done

    if [[ failed_tests != "" ]] ; then
        echo "failed tests: $failed_tests"
        exit 1
    fi
}
case $1 in
    *_UT)
    run_UT $1 $2
    ;;
    *_BT)
    run_BT $1 $2
    ;;
    clean)
    sudo rm -rf $DOCKER_PATH
    ;;
    ConfigReader_CT)
    run_ConfigReader_CT
    ;;
    run_all)
    run_all $2
    ;;
    run_BT_all)
    run_BT_all $2
    ;;
    run_UT_all)
    run_UT_all $2
    ;;
    *)
    echo "Invalid option: $1"
    showHelp
    exit 1
    ;;
esac

exit 0
