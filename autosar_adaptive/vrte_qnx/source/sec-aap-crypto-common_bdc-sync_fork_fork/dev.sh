#!/bin/bash

# set -x
# set -e

build_dir=_build
bin_dir=_bin


# set default options
cmake_options="-GNinja -DSTRIP_BINS=OFF -DVERBOSE_LOGGING=ON"
cmake_options="$cmake_options -DENABLE_DAEMON=ON"
cmake_options="$cmake_options -DENABLE_API=ON"
cmake_options="$cmake_options -DENABLE_TESTS=ON"
cmake_options="$cmake_options -DENABLE_API_UT=ON"
cmake_options="$cmake_options -DENABLE_DAEMON_UT=ON"
cmake_options="$cmake_options -DENABLE_BT=ON"
cmake_options="$cmake_options -DENABLE_SCT=ON"
cmake_options="$cmake_options -DENABLE_HEAP_TESTS=ON"


function help() {
    case "$1" in
        configure)
            cat <<EOF
Usage: $0 configure [OPTIONS]

Options:
    --asan             enable AddressSanitizer
    --tsan             enable ThreadSanitizer
    --valgrind         enable Valgrind memcheck
    --code-coverage    enable code coverage
    --strip-bins       strip binaries
    --no-tests         disable all tests
    --no-daemon        disable crypto_daemon build
    --no-api           disable libcrypto_api.so build
    --no-ut            disable unit tests
    --no-ct            disable component tests
    --no-qt            disable qualification tests
EOF
            ;;
        deps)
            cat <<EOF
Usage: $0 deps profile

Profiles:
    qnx             use QNX QEMU x86 profile from variant_config_sets_deploy
    qnx.quality     same as qnx but with quality settings(i.e. static code analysis, code coverage etc.)
    linux           use Yocto Linux x86 profile from variant_config_sets_deploy
    linux.quality   same as yocto but with quality settings(i.e. static code analysis, code coverage etc.)
EOF
            ;;
        *)
            cat <<EOF
Usage: $0 command [OPTIONS]

Commands:
    help       show this message
    deps       install dependencies(via conan)
    configure  run cmake for the project
    build      compile project
    tests      run tests
    coverage   generate coverage reports
    install    install artifacts(headers, libs etc.)
    clean      remove build artifacts(binaries, libs, object files etc.)

Run '$0 help command' for more information about a command.
EOF
            ;;
    esac
}

function deps() {
    [[ $# -lt 1 ]] && echo "provide profile" && exit 1
    local profile="$1"
    shift 1

    local conanfile=conanfile-dev.py

    conan config install \
          https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/conan-config \
          --type git \
          --args "-b develop-vrte"

    conan install "system_variant_profiles/2.19.37@vrte-ci-prj10/stable" -u

    case $profile in
        "qnx")
            conan install $conanfile \
                  -u \
                  -pr:b=default \
                  -pr:h="_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX" \
                  "$@"
            ;;
        "qnx.quality")
            conan install $conanfile \
                  -u \
                  -pr:b=default \
                  -pr:h="_sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality"
            ;;
        "linux")
            conan install $conanfile \
                  -u \
                  -pr:b=default \
                  -pr:h="_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux" \
                  "$@"
            ;;
        "linux.quality")
            conan install $conanfile \
                  -u \
                  -pr:b=default \
                  -pr:h="_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality"
            ;;
        *)
            echo "unknown profile: $profile"
            exit 1
            ;;
    esac
}

function check_build_dir() {
    if [ ! -e $build_dir ]
    then
        echo "'$build_dir' directory does not exist"
        exit 1
    fi
}

function clean() {
    rm -rf \
       $build_dir \
       $bin_dir \
       compile_commands.json
}

function configure_add_option() {
    if [ $# -ne 3 ]
    then
        echo "missing option value(on|off) for option '$1'"
        exit 1
    fi
    if [ "$2" == "on" ]
    then
        cmake_options="$cmake_options -D$3=ON"
    elif [ "$2" == "off" ]
    then
        cmake_options="$cmake_options -D$3=OFF"
    else
        echo "unknown value '$2' for flag '$1'"
        exit 1
    fi
}

function configure_add_flag() {
    if [ $# -ne 1 ]
    then
        echo "missing flag"
        exit 1
    fi
    cmake_options="$cmake_options -D$1=ON"
}

function configure() {
    clean

    mkdir -p $build_dir

    while [ $# -gt 0 ]
    do
        case "$1" in
            --asan)
                configure_add_flag USE_ASAN
                shift
                ;;
            --tsan)
                configure_add_flag USE_TSAN
                shift
                ;;
            --valgrind)
                configure_add_flag USE_VALGRIND
                shift
                ;;
            --no-tests)
                configure_add_option "$1" "off" ENABLE_TESTS
                shift
                ;;
            --no-api)
                configure_add_option "$1" "off" ENABLE_API
                shift
                ;;
            --no-daemon)
                configure_add_option "$1" "off" ENABLE_DAEMON
                shift
                ;;
            --no-ut)
                configure_add_option "$1" "off" ENABLE_API_UT
                configure_add_option "$1" "off" ENABLE_DAEMON_UT
                shift
                ;;
            --no-ct)
                configure_add_option "$1" "off" ENABLE_SCT
                shift
                shift
                ;;
            --no-qt)
                configure_add_option "$1" "off" ENABLE_BT
                shift
                shift
                ;;
            --code-coverage)
                configure_add_flag ENABLE_GCOV_COVERAGE
                shift
                ;;
            --strip-bins)
                configure_add_flag STRIP_BINS
                shift
                ;;
            *)
                echo "unknown flag '$1'"
                exit 1
                ;;
        esac
    done

    source ./activate.sh

    cmake_options="$cmake_options -DCMAKE_TOOLCHAIN_FILE=$CONAN_CMAKE_TOOLCHAIN_FILE"

    cmake -S . -B "$build_dir" $cmake_options

    ln -sf $build_dir/compile_commands.json .

    source ./deactivate.sh
}

function build() {
    check_build_dir
    source ./activate.sh
    cmake --build "$build_dir" "$@"
    source ./deactivate.sh
}

function tests() {
    check_build_dir
    ctest --test-dir "$build_dir" "$@"
}

function coverage_tools() {
    if [[ ! $(which gcov 1>/dev/null) ]]
    then
        sudo apt install build-essential
    fi

    if [[ ! $(which gcovr 1>/dev/null) ]]
    then
        sudo pip3 install gcovr
    fi
}

function coverage() {
    check_build_dir
    coverage_tools
    source ./activate.sh
    cmake --build $build_dir --target coverage
    source ./deactivate.sh
}

function install() {
    check_build_dir

    mkdir -p $build_dir
    source ./activate.sh
    cmake --build $build_dir --target install
    source ./deactivate.sh
}

case $1 in
    deps|configure|build|tests|coverage|install|clean|help);;
    *)
        [[ ! $# -eq 0 ]] && echo -e "unknown command '$1'\n"
        help "$@"
        exit 1
        ;;
esac

"$@"
