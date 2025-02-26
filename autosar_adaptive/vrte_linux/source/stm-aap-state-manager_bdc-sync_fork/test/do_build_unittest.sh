#!/bin/bash
#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"

clear

BASE_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null && pwd )"
ROOT_DIR="$(cd "${BASE_DIR}/.." && pwd)"

OUTOUT_DIR=${BASE_DIR}/_build
export VRTE_ARCH="x86_64"
export VRTE_OS="QNX"
DOWNLOAD_ARTIFACT=true
if [ "$1" == "clean" ]; then
    echo "clean up ${OUTOUT_DIR}."
    if [ -d ${OUTOUT_DIR} ]; then
        rm -Rf ${OUTOUT_DIR}
    fi
    if [ -d ${ROOT_DIR}/_dep_${VRTE_OS}_${VRTE_ARCH} ]; then
        rm -Rf ${ROOT_DIR}/_dep_${VRTE_OS}_${VRTE_ARCH}
    fi
    exit 0
fi

component_arr=(fgm sm cm eh osm plugin)

###########################################################################
sub_usage()
{
    echo "Usage: $0 [-i] [component_name]..."
    echo " -i    build without download artifact "
    echo " fgm - functiongroupmanager"
    echo " sm  - startupmanager"
    echo " cm  - componentmanager"
    echo " eh  - eventhandler"
    echo " osm - operationalstatemanager"
    echo " e.g: $0 fgm"
}
ut_component_name_arr=()
build_all_flag=1
for i in "$@"; do
    case $i in
        -h|--help)
            sub_usage
            exit 1
        ;;
        -i)
            echo "Building Incremental  without download Artifact !"
            DOWNLOAD_ARTIFACT=false
        ;;
        *)
            if [[ " ${component_arr[@]} " =~ " ${i} " ]]; then
                ut_component_name_arr+=(${i})
                build_all_flag=0
            else
               echo "Error! invalid param or component name '$i'"
               sub_usage
               exit 1
            fi
        ;;
    esac
    shift
done

# let's create output dir
if [ ! -d ${OUTOUT_DIR} ]; then
    mkdir ${OUTOUT_DIR}
fi

(
    if $DOWNLOAD_ARTIFACT ; then
        cd ${ROOT_DIR}
        bash do_checkout_dependencies.sh
    fi
    export RB_VRTE_dependencies=${ROOT_DIR}/_dep_${VRTE_OS}_${VRTE_ARCH}
    export QNX_HOST=/home/$USER/qnx700_7.0-platform-20200130/host/linux/${VRTE_ARCH}
    export QNX_TARGET=/home/$USER/qnx700_7.0-platform-20200130/target/qnx7
    if [[ -z "${VRTEB_CURRENT_BUILD_DIR}" ]]; then
        export VRTEB_CURRENT_BUILD_DIR=${OUTOUT_DIR}
    fi
    cd ${OUTOUT_DIR}
    ${ROOT_DIR}/_tools/cmake/bin/cmake  \
        -DTESTS_LINUX=ON -Wno-dev \
        "${ROOT_DIR}"
    if [ "$build_all_flag" -eq 1 ];then
        CMAKE_LEGACY_CYGWIN_WIN32=0 make VERBOSE=1
        if [ "$?" != "0" ]
        then
            echo "build fail..."
            exit 1
        fi
    else
        for component_name in "${ut_component_name_arr[@]}"; do
            cd utest/$component_name; CMAKE_LEGACY_CYGWIN_WIN32=0 make stm-${component_name}-test VERBOSE=1
            if [ "$?" != "0" ]
            then
                echo "build fail..."
                exit 1
            fi
        done
    fi

    if [ $?==0 ]; then
        echo "==================================================="
        echo "all done. check '${BASE_DIR}/_build' for all binaries"
        echo "==================================================="
    fi
)
