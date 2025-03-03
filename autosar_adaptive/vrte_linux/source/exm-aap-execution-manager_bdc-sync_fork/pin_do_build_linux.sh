#! /bin/bash -e

rm -rf build; mkdir build
rm -rf artifact_dir

# if true, then the EXM needs the ucm-ipc as dependency
UCM_TRIGGER_NEEDED=0

show_help(){
    echo ""
    echo "Builds binaries for VRTE delivery"
    echo "Usage: ./pin_do_build_linux.sh <options>"
    echo ""
    echo "options:"
    echo "     test       Will also build tests"
    echo "     debug      Debugging the executables is possible. E.g. with GDB."
    echo "     araexec    Build only the Execution Client (ie, not the State Client)"
    echo "     arastate    Build only the State Client (ie, not the Execution Client)"
    echo "     ucmtrigger    Builds EXM using as dependency the ucm-ipc"
    echo ""
    exit 0
}

show_invalid_option(){
    echo ""
    echo "Invalid option $1"
    show_help
}

CMAKE_DEFINES="-DDEBUG_LEVEL=3 -DTARGET=Linux -DPINTEAM_LINUX=ON"

add_define(){
    while [ $# -ge 1 ] ; do
        CMAKE_DEFINES="$CMAKE_DEFINES $1"
        shift
    done
}

while [ $# -ge 1 ] ; do
    case $1 in
        test) add_define "-DBUILD_TESTS=TRUE";;
        debug) add_define "-DCMAKE_BUILD_TYPE=Debug";;
        araexec) add_define "-DEXM_BUILD_SCOPE=executionclient -DCONFIG_TYPE=MANUAL";;
        arastate) add_define "-DEXM_BUILD_SCOPE=stateclient -DCONFIG_TYPE=MANUAL";;
        ucmtrigger) UCM_TRIGGER_NEEDED=1;;
        help) show_help ;;
        *) show_invalid_option "$1" ;;
    esac
    shift
done

# make install only when testing locally. On CI only artifact is relevant
if [ ${UCM_TRIGGER_NEEDED} == 1 ] ; then
    echo "UCM_TRIGGER_NEEDED=${UCM_TRIGGER_NEEDED}, therefore ucm-ipc will be treated as dependency."    
    add_define "-DUCM_TRIGGER=ON"
else
    echo "UCM_TRIGGER_NEEDED=${UCM_TRIGGER_NEEDED}, therefore ucm-ipc will not be treated as dependency."
    add_define "-DUCM_TRIGGER=OFF"
fi

echo "$CMAKE_DEFINES"

# the original ExMConfig configuration per default returns GENERAL_ERROR. This will cause, that the EXM
# can be compiled, but the EXM Daemon can never start.
# Performing PiNTeam adjustments for EXM proper compilation:
echo " Performing PiNTeam adjustments for EXM proper compilation..."
cp exmconfig_for_daemon/CMakeLists.txt deliverables/src/legacy_exm_config_empty/CMakeLists.txt
echo "------ edited CMakeLists.txt"
cat deliverables/src/legacy_exm_config_empty/CMakeLists.txt
cp exmconfig_for_daemon/ExMConfig.cpp deliverables/src/legacy_exm_config_empty/src/ExMConfig.cpp
echo "------ edited ExMConfig.cpp"
cat deliverables/src/legacy_exm_config_empty/src/ExMConfig.cpp

pushd build
(
    cmake -DCMAKE_TOOLCHAIN_FILE=$LINUX_TOOLCHAIN_FILE $CMAKE_DEFINES ..
    if [ -z "$N_PROC" ] ; then
        make
    else
        make -j $N_PROC
    fi
    sudo make install
    if [ -n "$CREATE_ARTIFACT" ] ; then
        mkdir -p `pwd`/../artifact_dir
        sudo make DESTDIR=`pwd`/../artifact_dir install
        sudo chmod -R 777 `pwd`/../artifact_dir
        tar --directory=`pwd`/.. -acf ../exm-aap-execution-manager_artifacts.tar.gz artifact_dir
    fi
)
popd
