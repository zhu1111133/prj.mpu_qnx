#! /bin/bash

CONAN_FILE=`pwd`/conanbuildinfo.cmake
COM_FILES=`pwd`/_bin
VRTE_PATH=/opt/vrte
VRTE_LIB_DIR=$VRTE_PATH/lib
VRTE_BIN_DIR=$VRTE_PATH/bin
VRTE_ETC_DIR=$VRTE_PATH/etc
VRTE_TEST_DIR=$VRTE_PATH/share
DOCKER_PATH=`pwd`/linux_tests
DOCKER_SHARED_FOLDER="$DOCKER_PATH/shared_folder"
DOCKER_SDK_PATH="$DOCKER_PATH/sdk"
DOCKER_SDK_LIB_DIR="$DOCKER_SDK_PATH/$VRTE_LIB_DIR"
DOCKER_SDK_BIN_DIR="$DOCKER_SDK_PATH/$VRTE_BIN_DIR"
DOCKER_SDK_ETC_DIR="$DOCKER_SDK_PATH/$VRTE_ETC_DIR"
DOCKER_SDK_TEST_DIR="$DOCKER_SDK_PATH/$VRTE_TEST_DIR"
SUBNET=com-test-net
SUBNETMASK=192.168.111.1/24
DOCKER_GATEWAY_ADDRESS=192.168.111.1
DOCKER_BRIDGE_IF=br0
SHMSIZE=500000000
MQSIZE=50000000
MQMSG_SIZE=131072
UT_WAIT=60
IT_WAIT=300
SCAPY_DOCKER_IMAGE=scapy
SCAPY_WAIT=8 # seconds
debug_mode=${debug_mode:-OFF}
start_scapy=false

CRYPTO_KEYSTORE_FILES=`pwd`/tests/common/keystore
CRYPTO_PROVIDER_FILES=`pwd`/tests/common/crypto_provider
CONAN_BIN_VARS=""
CONAN_CRYPTO_BIN="CONAN_CRYPTO-UDSSHM_ROOT"
CONAN_LIB_VARS="CONAN_FLATCFG-LIB_ROOT CONAN_SAFE-JSON-PARSER-LIB_ROOT CONAN_EXM-EXECUTIONCLIENT-LIB_ROOT CONAN_CORE-TYPES_ROOT CONAN_COM-SOMEIP_ROOT CONAN_LOG-FRAMEWORK-IF_ROOT CONAN_LOG-FRAMEWORK-CORE_ROOT CONAN_LOG-DLT-LIB_ROOT CONAN_SECOC-LIB_ROOT CONAN_CRYPTO-UDSSHM_ROOT CONAN_WOLFSSL_ROOT CONAN_GOOGLETEST-VRTE_ROOT"

showHelp() {
    echo "./do_test_linux.sh OPTION"
    echo ""
    echo "OPTIONS:"
    echo "createImage                         - creates the docker image containing all the test applications.
                                      Before using this command, COM should be compiled with Conan.
                                      If the build was done for Yocto Linux, please make sure that an yocto base
                                      image is available locally with the tag 'yocto-image:latest'.
                                      If there is an yocto base image available locally but with a different name,
                                      please use 'docker tag <your_yocto_image:your_tag> yocto-image:latest'.
                                      For PiNTeam/Denso, the base yocto image can be obtained using:
                                            az acr login --name densovrte
                                            docker pull densovrte.azurecr.io/pinteam.eu/vrte-test-images/etas-linux"
    echo "stop                                - stops running containers"
    echo "clean                               - removes the created files from workarea"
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
    echo "Component tests list:"
    for test in $CT_list
    do
    echo "    "$test
    done

    echo "If the tests lists are empty , the docker image needs to be created first"
    echo "run_coverage                        - run coverage tests"
    echo "run_all                             - run all the unit and integration tests"
    echo "help                                - shows this help"
}

if [[ -d "$DOCKER_SDK_TEST_DIR" ]]
then
    UT_list=$(ls $DOCKER_SDK_TEST_DIR/tests/UTs)
    IT_list=$(ls $DOCKER_SDK_TEST_DIR/tests/BTs)
    CT_list=$(ls $DOCKER_SDK_TEST_DIR/tests/CTs)
fi

if [ $# -ne 1 ] ; then
    showHelp
    exit 1
fi

stopRunningContainers(){
    echo "Stop running com_test containers ..."
    RUNNING_CONTAINERS=$(docker ps --filter ancestor=com_test -q)
    RUNNING_CONTAINERS+=" $(docker ps --filter ancestor=$SCAPY_DOCKER_IMAGE -q)"
    local retval=$?
    if [ $retval -ne 0 ]; then
        # User cannot run docker. Try to give permission.
        sudo groupadd docker
        sudo usermod -aG docker "$USER"
        echo "$USER added to \"docker\" group. Please reboot."
        exit $retval
    fi

    for CONTAINER in $RUNNING_CONTAINERS
    do
        echo "Killing container $CONTAINER ..."
        docker kill $CONTAINER
    done

    if [ "$start_scapy" = false ] && [ -d $DOCKER_SHARED_FOLDER ] ; then
        echo "Removing shared folder logs ..."
        sudo rm -rf "$DOCKER_SHARED_FOLDER"/*
    fi
}

stopRunningContainers

createUbuntuDockerFile()
{
    cp tools/docker/dockerfiles/ubuntu/Dockerfile "$DOCKER_PATH/"
}

createYoctoDockerFile()
{
    local yoctoImage=`docker image list | grep -e 'yocto-image' | awk -F " " '{print $2}'`
    
    if [ "$yoctoImage" != "latest" ] ; then
        echo "The build was done for yocto linux. Please make sure that the base yocto image is available locally!"
        echo "If the available base yocto image doesn't have the correct name, please use:"
        echo "  docker tag <your_yocto_image:your_tag> yocto-image:latest"
        exit 1
    fi
    
    cp tools/docker/dockerfiles/yocto/Dockerfile "$DOCKER_PATH/"
}

createEnvFile()
{
cat > $DOCKER_SDK_PATH/env.sh << EOF

export PATH=$VRTE_BIN_DIR:/bin:/usr/bin:/usr/local/bin:/usr/sbin
export LD_LIBRARY_PATH=$VRTE_LIB_DIR:/lib:/usr/lib:/usr/local/lib
export ECUCFG_ENV_VAR_ROOTFOLDER=$VRTE_ETC_DIR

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

copyComFiles(){
    cp -r $COM_FILES/lib/* $DOCKER_SDK_LIB_DIR
    cp -r $COM_FILES/rb-com/bin/* $DOCKER_SDK_BIN_DIR
    cp -r $COM_FILES/share/* $DOCKER_SDK_TEST_DIR
    cp -r $COM_FILES/share/tests/lib/* $DOCKER_SDK_LIB_DIR
}

copyKeystoreFiles()
{
    mkdir -p $DOCKER_SDK_ETC_DIR/config/keystore
    cp -r $CRYPTO_KEYSTORE_FILES/* $DOCKER_SDK_ETC_DIR/config/keystore
}

copyCryptoProviderFiles()
{
    mkdir -p $DOCKER_SDK_ETC_DIR/config/crypto_provider
    cp -r $CRYPTO_PROVIDER_FILES/* $DOCKER_SDK_ETC_DIR/config/crypto_provider
}

createTestImage() {

    if [ ! -f "$CONAN_FILE" ] || [ ! -d "$COM_FILES" ] ; then
        echo "Error: Conan file does not exist or Com _bin folder is missing!"
        exit 1
    fi

    sudo rm -rf "$DOCKER_PATH"
    mkdir -p $DOCKER_SHARED_FOLDER
    mkdir -p $DOCKER_SDK_LIB_DIR
    mkdir -p $DOCKER_SDK_BIN_DIR
    mkdir -p $DOCKER_SDK_ETC_DIR
    mkdir -p $DOCKER_SDK_TEST_DIR
    copyFiles "$CONAN_LIB_VARS" lib $DOCKER_SDK_LIB_DIR
    copyFiles "$CONAN_BIN_VARS" rb-com/bin $DOCKER_SDK_BIN_DIR
    copyFiles "$CONAN_CRYPTO_BIN" crypto_daemon/bin $DOCKER_SDK_BIN_DIR
    copyComFiles
    copyKeystoreFiles
    copyCryptoProviderFiles
    createEnvFile
    local distro
    distro=$(grep -E "set\(CONAN_SETTINGS_OS_DISTRO[[:space:]]\"(.*)\"\)" "$CONAN_FILE" | awk -F "\"" '{print $2}')
    if [ "$distro" = "Yocto" ] ; then
        createYoctoDockerFile
    else
        createUbuntuDockerFile
    fi
    chmod -R 777 "$DOCKER_SDK_PATH"/*
    docker build --tag com_test:latest "$DOCKER_PATH"

    docker network rm "$SUBNET"
    tools/docker/scripts/docker_network.sh "$SUBNET" "$SUBNETMASK" "$DOCKER_GATEWAY_ADDRESS" "$DOCKER_BRIDGE_IF"

    tools/docker/dockerfiles/scapy/build_scapy.sh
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

if [[ ! -d "$DOCKER_SDK_TEST_DIR/tests/" ]]
then
    echo -e "Tests folder not found!\nPlease check if the docker image was created"
    exit 1
fi

start_instance() {
    local IP="$1"
    local ENTRYPOINT_CMD="$2"

    local common_docker_args=(
        -v $DOCKER_SHARED_FOLDER:/opt/shared_folder
        --env SHARE_FOLDER=/opt/shared_folder
        --env ECUCFG_ENV_VAR_ROOTFOLDER=$VRTE_ETC_DIR
        --entrypoint /bin/bash
        --shm-size=$SHMSIZE
        --network="$SUBNET"
        --ip="$IP"
        --ulimit msgqueue=$MQSIZE:$MQSIZE
        --sysctl fs.mqueue.msgsize_max=$MQMSG_SIZE
        --cap-add=NET_ADMIN
        --cap-add=IPC_LOCK
        --rm
        -t
        com_test
    )

    if [ -z "$RUN_IN_BACKROUND" ] ; then
        gnome-terminal -- docker run \
                            -i \
                            "${common_docker_args[@]}" \
                            -c "$ENTRYPOINT_CMD"
    else
        docker run \
            -d \
            "${common_docker_args[@]}" \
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
            if [ "$start_scapy" = true ]; then
                if [ -f $DOCKER_SHARED_FOLDER/RESULT_scapy ] ; then
                    local TEST_RESULT_scapy=`cat $DOCKER_SHARED_FOLDER/RESULT_scapy`
                    echo "Scapy finished with code: $TEST_RESULT_scapy"
                    TEST_RESULT=`echo $(( $TEST_RESULT || $TEST_RESULT_scapy))`
                fi
                sudo pkill tcpdump
            fi
            echo "Test finished with code: $TEST_RESULT"
            # Wait for completing log output by tcpdump
            sleep 2
            saveLogs $2
            return $TEST_RESULT
        fi
    done
    
    echo "Test did not finish in time!"
    saveLogs $2
    return 1
}

run_ConfigReader_CT() {
    local ENTRYPOINT_CMD='
    source /env.sh
    cp /opt/vrte/share/tests/CTs/ConfigReader_CT/flatcfg/com__SWCL_1_flatcfg.bin /opt/vrte/etc/
    /opt/vrte/share/tests/CTs/ConfigReader_CT/bin/FS1/ConfigReader_CT 2>&1 | tee $SHARE_FOLDER/ConfigReader_CT.log
    echo ${PIPESTATUS[0]} > $SHARE_FOLDER/RESULT
    /bin/bash
    '
    start_instance "192.168.111.20" "$ENTRYPOINT_CMD"
    waitForResult $UT_WAIT ConfigReader_CT
}

run_CT()
{
    if [[ $(is_test_available $1) != 0 ]] ; then
        echo "Test not found: $1"
        showHelp
        exit 1
    fi

    local ENTRYPOINT_CMD='
    source /env.sh
    /opt/vrte/share/tests/CTs/'$1'/bin/FS1/'$1' --gtest_output=xml:$SHARE_FOLDER/offline_'$1'_test_result.xml 2>&1 | tee $SHARE_FOLDER/'$1'.log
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

run_ara_com_CT() {
    local ENTRYPOINT_CMD='
    source /env.sh
    export PROCESSIDENTIFIER=aaabbb1234
    arapipcd 2&> $SHARE_FOLDER/arapipcd.log &
    sleep 1
    /opt/vrte/share/tests/CTs/ara_com_CT/bin/FS1/ara_com_CT 2>&1 | tee $SHARE_FOLDER/ara_com_CT.log
    echo ${PIPESTATUS[0]} > $SHARE_FOLDER/RESULT
    /bin/bash
    '
    start_instance "192.168.111.20" "$ENTRYPOINT_CMD"
    waitForResult $UT_WAIT ara_com_CT
}

run_GeneratorTemplates_CT() {
    local ENTRYPOINT_CMD='
    source /env.sh
    arapipcd 2&> $SHARE_FOLDER/arapipcd.log &
    sleep 1
    someip_domain_gateway 2&> $SHARE_FOLDER/someip_domain_gateway.log &
    sleep 1
    /opt/vrte/share/tests/CTs/GeneratorTemplates_CT/bin/FS1/GeneratorTemplates_CT --gtest_output=xml:$SHARE_FOLDER/offline_GeneratorTemplates_CT_test_result.xml 2>&1 | tee $SHARE_FOLDER/GeneratorTemplates_CT.log
    echo ${PIPESTATUS[0]} > $SHARE_FOLDER/RESULT
    /bin/bash
    '
    start_instance "192.168.111.20" "$ENTRYPOINT_CMD"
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
    cur_test=$1
    if [[ $(is_test_available "$cur_test") != 0 ]] ; then
        echo "Test not found: $cur_test"
        showHelp
        exit 1
    fi

    test_location=BTs
   
    local machines=$(ls $DOCKER_SDK_TEST_DIR/tests/"$test_location"/"$cur_test"/bin | wc -l)
    local test_apps=$(find $DOCKER_SDK_TEST_DIR/tests/"$test_location"/"$cur_test"/bin -iname "*_main_test_*" | wc -l)
    local dir=$(ls "$(pwd)/tests/$test_location/$cur_test")
    local flag=0

    for folder in $dir; do
        if [[ "$folder" == "scapy" ]]; then
            flag=1
        fi
    done

    if [[ $flag == 0 ]]; then
        start_scapy=false
        run_IT_all_machines "$cur_test" $test_apps $machines
    else
        start_scapy=true
        for machine_i in $(seq 1 "$machines"); do
            sudo rm -f "${DOCKER_SHARED_FOLDER}/RESULT"
            test_apps=$(find $DOCKER_SDK_TEST_DIR/tests/"$test_location"/"$cur_test"/bin/FS${machine_i} -iname "*_main_test_*" | wc -l)
            run_IT_all_machines "$cur_test" "$test_apps" "$machines" "$machine_i"
        done
        start_scapy=false
    fi
}

launch_scapy()
{
    local cur_test=$1
    local start_machine=$2
    local scapy_test_script_dir

    cur_test_source_location="$(pwd)/tests/$test_location"
    scapy_utils_location="$(pwd)/tests/common/scapy_utils"
    scapy_test_script_dir="${cur_test_source_location}/$cur_test/scapy"
    scapy_machine_dir="$scapy_test_script_dir/FS$((3-$start_machine))"

    if [[ $debug_mode == "ON" ]]; then
        echo "scapy test dir: $scapy_test_script_dir"
        echo "scapy_ip: $scapy_ip"
        echo "Launching Scapy"
    fi

    local pytest_test_file
    pytest_test_file=$(find "${scapy_machine_dir}" -name 'test_*.py')
    local app=`ls $DOCKER_SDK_TEST_DIR/tests/$test_location/$cur_test/bin/FS$start_machine -p | grep -v /`
    local junit_xml_output="${DOCKER_SHARED_FOLDER}/offline_${app}_test_result.xml"
    local log_file="${DOCKER_SHARED_FOLDER}/${app}_scapy".log
    local result_file="${DOCKER_SHARED_FOLDER}/RESULT"
    local someip_gw_log="${DOCKER_SHARED_FOLDER}/someip_domain_gateway_M${start_machine}.log"

    local test_apps=$(find $DOCKER_SDK_TEST_DIR/tests/"$test_location"/"$cur_test"/bin/FS${start_machine} -iname "*_main_test_*" | wc -l)
    if [[ test_apps -ge 1 ]] ; then
        junit_xml_output="${DOCKER_SHARED_FOLDER}/offline_${app}_test_result_scapy.xml"
        result_file="${DOCKER_SHARED_FOLDER}/RESULT_scapy"
    fi

    if [ "${start_machine}" == "1" ] ; then
        SCAPY_IP="192.168.111.11"
    else
        SCAPY_IP="192.168.111.10"
    fi

    #
    # PYTHONDONTWRITEBYTECODE=1 pytest -p no:cacheprovider ...
    # prevent pytest from creating __pycache__ and .pytest_cache directories which were owned by root
    # and caused issues for 'git clean', requiring 'sudo git clean ...'.
    #
    # The 'conftest.py' file detected by pytest is expected to be in $cur_test_source_location
    # that is in tests/BTs_DSOMEIP. pytest climbs the tree from the current directory and detects it
    # in the parent hierarchy.
    #
    docker run \
        --rm \
        --name "scapy_${app}_${start_machine}" \
        --network="$SUBNET" \
        --ip="$SCAPY_IP" \
        --env PYTHONDONTWRITEBYTECODE=1 \
        --env PYTHONUNBUFFERED=1 \
        --env PYTHONPATH=/opt/scapy_utils \
        -v"$DOCKER_SHARED_FOLDER":"$DOCKER_SHARED_FOLDER" \
        -v"$cur_test_source_location":"$cur_test_source_location" \
        -v $scapy_utils_location:/opt/scapy_utils \
        -w"$scapy_machine_dir" \
        --entrypoint "/bin/bash" \
        "$SCAPY_DOCKER_IMAGE" \
        -c "
            pytest -k \"not log and not net_delay\" -p no:cacheprovider -v -s --junitxml=\"$junit_xml_output\" \"${pytest_test_file}\" > \"${log_file}\" 2>&1
            retval=\$?
            pretty_print_xml.py \"$junit_xml_output\" > \"$junit_xml_output.formatted\"
            mv \"$junit_xml_output.formatted\"  \"$junit_xml_output\"
            cat \"${log_file}\"
            echo \$retval > \"${result_file}\"
        "

}

run_IT_all_machines()
{
    local cur_test=$1
    local CURRENT_MACHINE=1
    local NUMBER_OF_MACHINES=$3
    local START_MACHINE

    if (( $# > 3 )); then
        START_MACHINE=${4}
    fi

    if [[ $debug_mode == "ON" ]] ; then
        echo "IPs and entrypoint commands for $cur_test"
    fi

    while [ "$CURRENT_MACHINE" -le "$NUMBER_OF_MACHINES" ]
    do
        if [[ ! -z "$START_MACHINE" ]] && [ "$CURRENT_MACHINE" != "$START_MACHINE" ]; then
            if [[ $debug_mode == "ON" ]] ; then
                echo "scapy mode: Skipping launching machine $CURRENT_MACHINE"
            fi
            CURRENT_MACHINE=$((CURRENT_MACHINE+1))
            continue
        fi
        local ENTRYPOINT_CMD
        ENTRYPOINT_CMD=$(create_ENTRYPOINT_CMD $1 $CURRENT_MACHINE $2)
        local dsomeip_cfg=$(ls $DOCKER_SDK_TEST_DIR/tests/"$test_location"/$1/bin/FS${CURRENT_MACHINE}/config | grep _someip)
        local MACHINE_IP
        if [[ $dsomeip_cfg != "" ]] ; then
            MACHINE_IP=$(cat $DOCKER_SDK_TEST_DIR/tests/"$test_location"/$1/bin/FS${CURRENT_MACHINE}/config/$dsomeip_cfg | egrep -o '([0-9]{1,3}\.){3}[0-9]{1,3}' -m 1)
        fi
        if [[ "$MACHINE_IP" == "" ]] ; then
            MACHINE_IP=192.168.111.1$((CURRENT_MACHINE-1))
        fi

        if [[ $debug_mode == "ON" ]] ; then
            echo "IP_MACHINE$CURRENT_MACHINE: $MACHINE_IP"
            echo "ENTRYPOINT_CMD$CURRENT_MACHINE:"
            echo "$ENTRYPOINT_CMD"
        fi
        start_instance $MACHINE_IP "$ENTRYPOINT_CMD"

        if [ "$start_scapy" = true ]; then
            launch_scapy "$cur_test" "$START_MACHINE"
        fi

        CURRENT_MACHINE=$((CURRENT_MACHINE+1))
    done
    waitForResult $IT_WAIT "$cur_test"
    local retval=$?

    if [ "$start_scapy" = false ]; then
        exit $retval
    else 
        stopRunningContainers
        if [ $retval != 0 ]; then
            exit $retval
        fi
    fi
}

#input parameters : 1-test name , 2-machine number , 3-number of applications
create_ENTRYPOINT_CMD()
{
    local dsomeip_cfg=`ls $DOCKER_SDK_TEST_DIR/tests/"$test_location"/$1/bin/FS$2/config | grep _someip`

    local retval='
    mkdir -p /opt/vrte/etc
    cp /opt/vrte/share/tests/'$test_location'/'$1'/flatcfg/*_flatcfg.bin /opt/vrte/etc/'

    # in case of using different flatcfg files for different machines
    local flatcfg_fs_dir=`ls $DOCKER_SDK_TEST_DIR/tests/"$test_location"/$1/bin/FS$2 | grep -x flatcfg`
    if [[ $flatcfg_fs_dir != "" ]] ; then
        local retval+='
        cp /opt/vrte/share/tests/'$test_location'/'$1'/bin/FS'$2'/flatcfg/*_flatcfg.bin /opt/vrte/etc/'
    fi

    if [[ $dsomeip_cfg != "" ]] ; then
        local retval+='
        export DSOMEIP_CONFIGURATION=/opt/vrte/share/tests/'$test_location'/'$1'/bin/FS'$2'/config/'$dsomeip_cfg''
    fi

    local retval+='
    source /env.sh
    export LOGTRACEDEFAULTLOGLEVEL=verbose
    sleep 1
    pushd /opt/vrte/bin
    (
        ./crypto_daemon -k seccfg -c /opt/vrte/etc/config &
    )
    popd
    sleep 1
    arapipcd 2&> $SHARE_FOLDER/arapipcd_M'$2'.log &
    '
    if [[ $1 == *_someip_mock* ]] ; then
        retval+='
        export DSOMEIP_CONFIGURATION=""
        export LD_PRELOAD=/opt/vrte/lib/libsomeip_mock_server.so
        '
    fi

    retval+='
    sleep 1
    someip_domain_gateway 2&> $SHARE_FOLDER/someip_domain_gateway_M'$2'.log &
    sleep 1
    tcpdump -n -i eth0 -s 0 -w $SHARE_FOLDER/M'$2'.cap &
    '

    local apps=`ls $DOCKER_SDK_TEST_DIR/tests/$test_location/$1/bin/FS$2 -p | grep -v /`
    for app in $apps
    do
        retval+='
        sleep 1'
        if [[ $app == *_main_test_* ]] ; then
            if [[ $3 == 1 ]] ; then
                retval+='
                /opt/vrte/share/tests/'$test_location'/'$1'/bin/FS'$2'/'$app' --gtest_output=xml:$SHARE_FOLDER/offline_'$app'_test_result.xml 2>&1 | tee $SHARE_FOLDER/'$app'.log
                echo ${PIPESTATUS[0]} > $SHARE_FOLDER/RESULT'
            else
                retval+='
                /opt/vrte/share/tests/'$test_location'/'$1'/bin/FS'$2'/'$app' --gtest_output=xml:$SHARE_FOLDER/offline_'$app'_test_result.xml 2>&1 | tee $SHARE_FOLDER/'$app'.log && echo ${PIPESTATUS[0]} > $SHARE_FOLDER/RESULT_'$app' &
                '
            fi
        else
            retval+='
            /opt/vrte/share/tests/'$test_location'/'$1'/bin/FS'$2'/'$app' 2&> $SHARE_FOLDER/'$app'.log &'
        fi
    done

    #in case there are multiple applications, merge the result of them (merge logs will be done on machine 1)
    if [[ ($3 -gt 1) && ($2 == 1) ]] ; then

        local main_apps=`find $DOCKER_SDK_TEST_DIR/tests/"$test_location"/$1/bin -iname "*_main_test_*" -type f -printf "%f\n"`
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
    if  [[ "$1" == *_UT ]] ; then
        echo "$UT_list" | grep -w -q "$1"
    elif [[ "$1" == IT_* ]] ; then
        echo "$IT_list" | grep -w -q "$1"
    elif [[ "$1" == *_CT ]] ; then
        echo "$CT_list" | grep -w -q "$1"
    fi
    echo $?
}

run_all()
{
    local failed_tests=""
    local retval

    for UT in $UT_list
    do
        (run_UT "$UT")
        retval=$?
        if [[ "$retval" != 0 ]] ; then
        failed_tests+=$UT' '
        fi
        stopRunningContainers
        sleep 1
    done

    for IT in $IT_list
    do
        (run_IT "$IT")
        retval=$?
        if [[ "$retval" != 0 ]] ; then
        failed_tests+=$IT' '
        fi
        stopRunningContainers
        sleep 1
    done

    (run_GeneratorTemplates_CT)
    retval=$?
    if [[ "$retval" != 0 ]] ; then
    failed_tests+='GeneratorTemplates_CT '
    fi

    stopRunningContainers
    sleep 1

    (run_ConfigReader_CT)
    retval=$?
    if [[ "$retval" != 0 ]] ; then
    failed_tests+='ConfigReader_CT '
    fi

    stopRunningContainers
    sleep 1

    (run_ara_com_CT)
    retval=$?
    if [[ "$retval" != 0 ]] ; then
    failed_tests+='ara_com_CT '
    fi

    stopRunningContainers
    sleep 1

    for CT in $CT_list
    do
        if [[ "$CT" != "ConfigReader_CT" ]] && 
           [[ "$CT" != "ara_com_CT" ]] && 
           [[ "$CT" != "GeneratorTemplates_CT" ]] ; then
            (run_CT "$CT")
            retval=$?
            if [[ "$retval" != 0 ]] ; then
            failed_tests+=$CT' '
            fi
            stopRunningContainers
            sleep 1
        fi
    done

    if [[ $failed_tests != "" ]] ; then
        echo "failed tests: $failed_tests"
        exit 1
    fi
}

case "$1" in
    IT_*)
    run_IT "$1"
    ;;
    BT_*)
    run_IT "$1"
    ;;
    *_UT)
    run_UT "$1"
    ;;
    clean)
    sudo rm -rf "$DOCKER_PATH"
    ;;
    ConfigReader_CT)
    run_ConfigReader_CT
    ;;
    GeneratorTemplates_CT)
    run_GeneratorTemplates_CT
    ;;
    ara_com_CT)
    run_ara_com_CT
    ;;
    *_CT)
    run_CT "$1"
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
