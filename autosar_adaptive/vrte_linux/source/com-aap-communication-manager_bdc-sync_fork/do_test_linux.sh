#! /bin/bash

DOCKER_PATH=`pwd`/linux_tests
DOCKER_SHARED_FOLDER=$DOCKER_PATH/shared_folder
SUBNET=com-test-net
SUBNETMASK=192.168.111.1/24
SHMSIZE=500000000
MQSIZE=50000000
MQMSG_SIZE=131072
UT_WAIT=60
IT_WAIT=300
debug_mode=OFF

showHelp() {
    echo "./do_test_linux.sh OPTION"
    echo ""
    echo "OPTIONS:"
    echo "createImage                         - creates the docker image containing all the test applications.
                                      Before using this command, the test artifacts should be created. The
                                      test artifacts can be crated by setting env variable CREATE_ARTIFACT=YES
                                      and using the './do_build_linux.sh' command"
    echo "stop                                - stops running containers"
    echo "clean                               - removes the created files from workarea"
    echo "ConfigReader_CT                     - starts the ConfigReader_CT tests"
    echo "GeneratorTemplates_CT               - starts the GeneratorTemplates_CT tests"
    echo -e "Run a test by specifing the test name"
    echo "Unit tests list:"
    for test in $UT_list
    do
    echo "    "$test
    done
    echo "Integration tests list:"
    for test in $IT_list
    do
    echo "    "$test
    done
    echo "If the tests lists are empty , the docker image needs to be created first"
    echo "run_coverage                        - run coverage tests"
    echo "run_all                             - run all the unit and integration tests"
    echo "help                                - shows this help"
}

if [[ -d "$DOCKER_PATH/sdk/opt/vrte/share/tests/" ]]
then
    UT_list=`ls $DOCKER_PATH/sdk/opt/vrte/share/tests/UTs`
    IT_list=`ls $DOCKER_PATH/sdk/opt/vrte/share/tests/BTs`
fi

if [ $# -ne 1 ] ; then
    showHelp
    exit 1
fi

stopRunningContainers(){
    echo "Stop running com_test containers ..."
    RUNNING_CONTAINERS=`sudo docker ps --filter ancestor=com_test -q`
    for CONTAINER in $RUNNING_CONTAINERS
    do
        echo "Killing container $CONTAINER ..."
        sudo docker kill $CONTAINER
    done

    if [ -d $DOCKER_SHARED_FOLDER ] ; then
        echo "Removing shared folder logs ..."
        sudo rm -rf $DOCKER_SHARED_FOLDER/*
    fi
}

stopRunningContainers

createDockerFile()
{
cat > $DOCKER_PATH/Dockerfile << EOF
FROM ubuntu:bionic
# Define and install all required packages.
RUN /bin/bash -c 'apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y net-tools tcpdump'

COPY sdk/ /

CMD /bin/bash
    
EOF
}

createTestImage() {

    if [ -z "$SDK_PATH" ] ; then
        echo "Error: SDK is not sourced!"
        exit 1
    fi

    sudo rm -rf $DOCKER_PATH
    mkdir -p $DOCKER_SHARED_FOLDER
    mkdir -p $DOCKER_PATH/sdk
    cp -r $SDK_PATH/* $DOCKER_PATH/sdk
    cp -r `pwd`/artifact_dir/* $DOCKER_PATH/sdk
    createDockerFile
    sudo docker build --tag com_test:latest $DOCKER_PATH
    sudo docker network inspect "$SUBNET" 2&>/dev/null || sudo docker network create --subnet="$SUBNETMASK" "$SUBNET"
}

if [ "$1" = "stop" ] ; then
    exit 0
fi

if [ "$1" == "createImage" ] ; then
    createTestImage
    exit 0
fi

if [ "$1" = "help" ] ; then
    showHelp
    exit 0
fi

if [[ ! -d "$DOCKER_PATH/sdk/opt/vrte/share/tests/" ]]
then
    echo -e "Tests folder not found!\nPlease check if the docker image was created"
    exit 1
fi

start_instance() {
    local IP="$1"
    local ENTRYPOINT_CMD="$2"
    
    if [ -z "$RUN_IN_BACKROUND" ] ; then
        gnome-terminal -- sudo docker run \
            -v $DOCKER_SHARED_FOLDER:/opt/shared_folder \
            --env SHARE_FOLDER=/opt/shared_folder \
            --env ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/etc/ \
            --entrypoint /bin/bash \
            --shm-size=$SHMSIZE \
            --network="$SUBNET" \
            --ip="$IP" \
            --ulimit msgqueue=$MQSIZE:$MQSIZE \
            --sysctl fs.mqueue.msgsize_max=$MQMSG_SIZE \
            -it com_test \
            -c "$ENTRYPOINT_CMD"
    else
        sudo docker run \
            -d \
            -v $DOCKER_SHARED_FOLDER:/opt/shared_folder \
            --env SHARE_FOLDER=/opt/shared_folder \
            --env ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/etc/ \
            --entrypoint /bin/bash \
            --shm-size=$SHMSIZE \
            --network="$SUBNET" \
            --ip="$IP" \
            --ulimit msgqueue=$MQSIZE:$MQSIZE \
            --sysctl fs.mqueue.msgsize_max=$MQMSG_SIZE \
            -t com_test \
            -c "$ENTRYPOINT_CMD"
    fi
}

saveLogs() {
    local LOG_LOCATION=$DOCKER_PATH/logs/$1_`date +%Y%m%d%H%M%S`
    mkdir -p $LOG_LOCATION
    cp -r $DOCKER_SHARED_FOLDER/* $LOG_LOCATION/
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
            saveLogs $2
            exit $TEST_RESULT
        fi
    done
    
    echo "Test did not finish in time!"
    saveLogs $2
    exit 1
}

run_ConfigReader_CT() {
    local ENTYPOINT_CMD='
    source /env.sh
    mkdir -p /opt/testapps
    cp -r /opt/vrte/share/tests/CTs/ConfigReader_CT/bin/FS1/EcuCfgTestFolders /opt/testapps
    /opt/vrte/share/tests/CTs/ConfigReader_CT/bin/FS1/ConfigReader_CT 2>&1 | tee $SHARE_FOLDER/ConfigReader_CT.log
    echo ${PIPESTATUS[0]} > $SHARE_FOLDER/RESULT
    /bin/bash
    '
    start_instance "192.168.111.20" "$ENTYPOINT_CMD"
    waitForResult $UT_WAIT ConfigReader_CT
}

run_GeneratorTemplates_CT() {
    local ENTYPOINT_CMD='
    source /env.sh
    RouDi 2&> $SHARE_FOLDER/RouDi.log &
    sleep 1
    someip_domain_gateway 2&> $SHARE_FOLDER/someip_domain_gateway.log &
    sleep 1
    /opt/vrte/share/tests/CTs/GeneratorTemplates_CT/bin/FS1/GeneratorTemplates_CT --gtest_output=xml:$SHARE_FOLDER/offline_GeneratorTemplates_CT_test_result.xml 2>&1 | tee $SHARE_FOLDER/GeneratorTemplates_CT.log
    echo ${PIPESTATUS[0]} > $SHARE_FOLDER/RESULT
    /bin/bash
    '
    start_instance "192.168.111.20" "$ENTYPOINT_CMD"
    waitForResult $UT_WAIT GeneratorTemplates_CT
}

run_coverage() {
    cd build
    make GeneratorTemplates_CT_coverage
    make E2E_UT_coverage
    make S2SEvents_UT_coverage
    make S2SLib_UT_coverage
    mkdir coverage
    lcov --add-tracefile CoverageReports/GeneratorTemplates_CT_coverage.info -a CoverageReports/E2E_UT_coverage.info -a CoverageReports/S2SEvents_UT_coverage.info -a CoverageReports/S2SLib_UT_coverage.info -o coverage/merged_coverage.info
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
    /opt/vrte/share/tests/UTs/'$1'/bin/FS1/'$1' --gtest_output=xml:$SHARE_FOLDER/offline_'$1'_test_result.xml 2>&1 | tee $SHARE_FOLDER/'$1'.log
    echo ${PIPESTATUS[0]} > $SHARE_FOLDER/RESULT
    /bin/bash
    '

    if [[ $debug_mode == "ON" ]] ; then
        echo "ENTRYPOINT_CMD for $1:"
        echo "$ENTRYPOINT_CMD"
    fi

    start_instance "192.168.111.20" "$ENTRYPOINT_CMD"
    waitForResult $UT_WAIT $1
}

run_IT()
{
    if [[ $(is_test_available $1) != 0 ]] ; then
        echo "Test not found: $1"
        showHelp
        exit 1
    fi

    local machines=`ls $DOCKER_PATH/sdk/opt/vrte/share/tests/BTs/$1/bin | wc -l`
    local test_apps=`find $DOCKER_PATH/sdk/opt/vrte/share/tests/BTs/$1/bin -iname "*_main_test_*" | wc -l`

    run_IT_all_machines $1 $test_apps $machines
}

run_IT_all_machines()
{
    local CURRENT_MACHINE=1
    local NUMEBR_OF_MACHINES=$3

    if [[ $debug_mode == "ON" ]] ; then
        echo "IPs and entrypoint commands for $1"
    fi

    while [ $CURRENT_MACHINE -le $NUMEBR_OF_MACHINES ]
    do
        local ENTRYPOINT_CMD=$( create_ENTRYPOINT_CMD $1 $CURRENT_MACHINE $2)
        local dsomeip_cfg_gw=`ls $DOCKER_PATH/sdk/opt/vrte/share/tests/BTs/$1/bin/FS${CURRENT_MACHINE}/config | grep _gw`
        local MACHINE_IP=`cat $DOCKER_PATH/sdk/opt/vrte/share/tests/BTs/$1/bin/FS${CURRENT_MACHINE}/config/$dsomeip_cfg_gw | egrep -o '([0-9]{1,3}\.){3}[0-9]{1,3}' -m 1`
        if [[ $MACHINE_IP == "" ]] ; then
            MACHINE_IP=192.168.111.1`expr $CURRENT_MACHINE - 1`
        fi

        if [[ $debug_mode == "ON" ]] ; then
            echo "IP_MACHINE$CURRENT_MACHINE: $MACHINE_IP"
            echo "ENTRYPOINT_CMD$CURRENT_MACHINE:"
            echo "$ENTRYPOINT_CMD"
        fi
        start_instance $MACHINE_IP "$ENTRYPOINT_CMD"

        CURRENT_MACHINE=$((CURRENT_MACHINE+1))
    done
    waitForResult $IT_WAIT $1
}

#input parameters : 1-test name , 2-machine number , 3-number of applications
create_ENTRYPOINT_CMD()
{
    local dsomeip_cfg_gw=`ls $DOCKER_PATH/sdk/opt/vrte/share/tests/BTs/$1/bin/FS$2/config | grep _gw`
    local dsomeip_cfg_sd=`ls $DOCKER_PATH/sdk/opt/vrte/share/tests/BTs/$1/bin/FS$2/config | grep _sd`

    local retval='
    mkdir -p /opt/vrte/etc/ar-20-11
    cp /opt/vrte/share/tests/BTs/'$1'/ecucfg/COM_nodeData.ecucfg /opt/vrte/etc/ar-20-11/'

    if [[ $dsomeip_cfg_gw != "" ]] ; then
    local retval+='
    export DSOMEIP_CONFIGURATION_GW=/opt/vrte/share/tests/BTs/'$1'/bin/FS'$2'/config/'$dsomeip_cfg_gw''
    fi

    if [[ $dsomeip_cfg_sd != "" ]] ; then
    local retval+='
    export DSOMEIP_CONFIGURATION_SD=/opt/vrte/share/tests/BTs/'$1'/bin/FS'$2'/config/'$dsomeip_cfg_sd''
    fi

    local retval+='
    source /env.sh
    export LOGTRACEDEFAULTLOGLEVEL=verbose
    sleep 1
    /opt/vrte/rb-com/bin/service_discovery_manager 2&> $SHARE_FOLDER/service_discovery_manager_M'$2'.log &
    sleep 1
    RouDi 2&> $SHARE_FOLDER/RouDi_M'$2'.log &
    sleep 1
    someip_domain_gateway 2&> $SHARE_FOLDER/someip_domain_gateway_M'$2'.log &
    sleep 1
    tcpdump -n -i eth0 -s 0 -w $SHARE_FOLDER/M'$2'.cap &
    '

    local apps=`ls $DOCKER_PATH/sdk/opt/vrte/share/tests/BTs/$1/bin/FS$2 -p | grep -v /`
    for app in $apps
    do
        retval+='
        sleep 1'
        if [[ $app == *_main_test_* ]] ; then
            if [[ $3 == 1 ]] ; then
                retval+='
                /opt/vrte/share/tests/BTs/'$1'/bin/FS'$2'/'$app' --gtest_output=xml:$SHARE_FOLDER/offline_'$app'_test_result.xml 2>&1 | tee $SHARE_FOLDER/'$app'.log
                echo ${PIPESTATUS[0]} > $SHARE_FOLDER/RESULT'
            else
                retval+='
                /opt/vrte/share/tests/BTs/'$1'/bin/FS'$2'/'$app' --gtest_output=xml:$SHARE_FOLDER/offline_'$app'_test_result.xml 2>&1 | tee $SHARE_FOLDER/'$app'.log && echo ${PIPESTATUS[0]} > $SHARE_FOLDER/RESULT_'$app' &
                '
            fi
        else
            retval+='
            /opt/vrte/share/tests/BTs/'$1'/bin/FS'$2'/'$app' 2&> $SHARE_FOLDER/'$app'.log &'
        fi
    done

    #in case there are multiple applications , merge the result of them (merge logs will be done on machine 1)
    if [[ ($3 -gt 1) && ($2 == 1) ]] ; then

        local main_apps=`find $DOCKER_PATH/sdk/opt/vrte/share/tests/BTs/$1/bin -iname "*_main_test_*" -type f -printf "%f\n"`
        local main_apps_array=($main_apps)

        retval+='
        while true
        do
            sleep 1
            if'

        for main_app in $main_apps
        do
            if [[ $main_app != ${main_apps_array[-1]} ]] ; then
                retval+=' [ -f $SHARE_FOLDER/RESULT_'$main_app' ] &&'
            else
                retval+=' [ -f $SHARE_FOLDER/RESULT_'$main_app' ]'
            fi
        done
        retval+=' ; then'

        for main_app in $main_apps
        do
            retval+='
            TEST_RESULT_'$main_app'=`cat $SHARE_FOLDER/RESULT_'$main_app'`'
        done

        retval+='
        echo $(('

        for main_app in $main_apps
        do
            if [[ $main_app != ${main_apps_array[-1]} ]] ; then
                retval+='$TEST_RESULT_'$main_app'||'
            else
                retval+='$TEST_RESULT_'$main_app
            fi
        done

        retval+=')) > $SHARE_FOLDER/RESULT
                break
            fi
        done
        '
    fi

    retval+='
    /bin/bash
    '

    echo "$retval"
}

is_test_available()
{
    if  [[ $1 == *_UT ]] ; then
        echo $UT_list | grep -w -q $1
    else
        echo $IT_list | grep -w -q $1
    fi
    echo $?
}

run_all()
{
    local failed_tests=""

    for UT in $UT_list
    do
        (run_UT $UT)
        if [[ $? != 0 ]] ; then
        failed_tests+=$UT' '
        fi
        stopRunningContainers
        sleep 1
    done

    for IT in $IT_list
    do
        (run_IT $IT)
        if [[ $? != 0 ]] ; then
        failed_tests+=$IT' '
        fi
        stopRunningContainers
        sleep 1
    done
    
    (run_ConfigReader_CT)
    if [[ $? != 0 ]] ; then
    failed_tests+='ConfigReader_CT '
    fi
    
    (run_GeneratorTemplates_CT)
    if [[ $? != 0 ]] ; then
    failed_tests+='GeneratorTemplates_CT '
    fi

    if [[ failed_tests != "" ]] ; then
        echo "failed tests: $failed_tests"
        exit 1
    fi
}

case $1 in
    IT_*)
    run_IT $1
    ;;
    *_UT)
    run_UT $1
    ;;
    clean)
    sudo rm -rf $DOCKER_PATH
    ;;
    ConfigReader_CT)
    run_ConfigReader_CT
    ;;
    GeneratorTemplates_CT)
    run_GeneratorTemplates_CT
    ;;
    run_all)
    run_all
    ;;
    run_coverage)
    run_coverage
    ;;
    *)
    echo "Invalid option: $1"
    showHelp
    exit 1
    ;;
esac

exit 0
