#!/bin/bash

# set -x
# set -e

build_dir=_build
bin_dir=_bin

cmake_options="-DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DSTRIP_BINS=OFF"

function help() {
    case $1 in
        configure)
            cat <<EOF
Usage: $0 configure [OPTIONS]

Options:
    --asan           enable AddressSanitizer
    --tsan           enable ThreadSanitizer
    --valgrind       enable Valgrind memcheck
    --tests on|off   enable/disable all tests
    --sw on|off      enable/disable functional code
    --ut on|off      enable/disable unit tests
    --qt on|off      enable/disable qualification tests
    --code-coverage  enable code coverage
    --no-cflags      ignore external CFLAGS/CXXFLAGS
    --strip-bins     strip binaries
EOF
            ;;
        deps)
            cat <<EOF
Usage: $0 deps conanfile profile

Conanfiles:
    conanfile-udsshm.py    for UDS SHM package
    conanfile-aracom.py    for ARA COM package

Profiles:
    qnx             use QNX QEMU x86 profile from variant_config_sets_deploy
    qnx.quality     same as qnx but with quality settings(i.e. static code analysis, code coverage etc.)
    yocto           use Yocto Linux x86 profile from variant_config_sets_deploy
    yocto.quality   same as yocto but with quality settings(i.e. static code analysis, code coverage etc.)
    ubuntu          use local Ubuntu Linux profile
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
    [[ $# -lt 1 ]] && echo "provide conanfile" && exit 1
    local conanfile=$1
    shift 1

    [[ $# -lt 1 ]] && echo "provide profile" && exit 1
    local profile=$1
    shift 1

    case $conanfile in
        "conanfile-udsshm.py"|"conanfile-aracom.py")
        ;;
        *)
            echo "unknown conanfile: $conanfile"
            exit 1
        ;;
    esac

    conan config install \
          https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/conan-config \
          --type git \
          --args "-b develop-vrte"

    conan install "system_variant_profiles/2.13.12@vrte-ci-prj4/stable" -u

    local package_name="crypto-"$(echo $conanfile | cut -d '.' -f 1 | cut -d '-' -f 2)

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
        "yocto")
            conan install $conanfile \
                  -u \
                  -pr:b=default \
                  -pr:h="_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux" \
                  "$@"
            ;;
        "yocto.quality")
            conan install $conanfile \
                  -u \
                  -pr:b=default \
                  -pr:h="_sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality"
            ;;
        "ubuntu")
            #cd dn_conan/wolfssl-dn/; conan create . vrte-ci/baselines; cd -
            conan install $conanfile \
                  -u \
                  --build=missing \
                  -pr=dn_conan/ubuntu_profile \
                  "$@"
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
        case $1 in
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
            --tests)
                configure_add_option $1 $2 ENABLE_TESTS
                shift
                shift
                ;;
            --api)
                configure_add_option $1 $2 ENABLE_API
                shift
                shift
                ;;
            --daemon)
                configure_add_option $1 $2 ENABLE_DAEMON
                shift
                shift
                ;;
            --ut)
                configure_add_option $1 $2 ENABLE_UT
                shift
                shift
                ;;
            --qt)
                configure_add_option $1 $2 ENABLE_QT
                shift
                shift
                ;;
            --code-coverage)
                configure_add_flag ENABLE_GCOV_COVERAGE
                shift
                ;;
            --no-cflags)
                configure_add_flag IGNORE_EXT_CFLAGS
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

    cmake -S . -B $build_dir $cmake_options

    ln -sf $build_dir/compile_commands.json .

    source ./deactivate.sh
}

function build() {
    check_build_dir
    cmake --build $build_dir $@
}

function tests() {
    check_build_dir
    cd $build_dir; ctest $@ ; cd ..
}

function coverage_tools() {
    which gcov 1>/dev/null
    if [[ $? -ne 0 ]]
    then
        sudo apt install build-essential
    fi
    which gcovr 1>/dev/null
    if [[ $? -ne 0 ]]
    then
        sudo pip3 install gcovr
    fi
}

function coverage() {
    check_build_dir
    coverage_tools
    cmake --build $build_dir --target coverage
}

function install() {
    check_build_dir

    mkdir -p $build_dir
    cmake --build $build_dir --target install
}

case $1 in
    deps|configure|build|tests|coverage|install|clean|help);;
    *)
        [[ ! $# -eq 0 ]] && echo -e "unknown command '$1'\n"
        help
        exit 1
        ;;
esac

"$@"
