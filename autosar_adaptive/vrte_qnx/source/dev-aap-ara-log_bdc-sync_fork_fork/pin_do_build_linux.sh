#! /bin/bash -e

rm -rf build; mkdir build
rm -rf artifact_dir

show_help(){
    echo ""
    echo "Builds DENSO Linux VRTE ara-log artifact"
    echo "Usage: ./pin_do_build_linux.sh <options>"
    echo ""
    echo "options:"
    echo "     test       Will also build tests"
    echo "     debug      Debugging the executables is possible. E.g. with GDB."
    echo ""
    exit 0
}

show_invalid_option(){
    echo ""
    echo "Invalid option $1"
    show_help
}

CMAKE_DEFINES="-DDEBUG_LEVEL=3 -DTARGET=Linux -DCMAKE_VERBOSE_MAKEFILE:BOOL=ON -DPINTEAM_LINUX=TRUE"

add_define(){
    while [ $# -ge 1 ] ; do
        CMAKE_DEFINES="$CMAKE_DEFINES $1"
        shift
    done
}

while [ $# -ge 1 ] ; do
    case $1 in
        test) add_define "-DARA_ENABLE_TESTS=TRUE";;
        debug) add_define "-DCMAKE_BUILD_TYPE=Debug";;
        help) show_help ;;
        *) show_invalid_option "$1" ;;
    esac
    shift
done

echo "$CMAKE_DEFINES"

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
        tar --directory=`pwd`/.. -acf ../dev-aap-ara-log_artifacts.tar.gz artifact_dir
    fi
)
popd
