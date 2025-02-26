#!/bin/bash

OS=$1
install=${2:-1}
tests=${3:-"BT"}

usage()
{
    if [ $# -gt 3 -o $# -eq 0 ]; then
        echo "Usage is $0 [OS_NAME linux|qnx] <skip_install(1)|0> <tests(BT)|UT|CT>"
        exit 1
    fi
}

install_and_run()
{
    os=$1
    install=$2
    tests=$3
    
    if [ $os = "linux" -a $install -eq 1 ]; then
        if [ $tests = "BT" ]; then
            python3 tests/VRTE_BT/scripts/bt_setup.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86 # get img dependencies
            python3 tests/VRTE_BT/scripts/bt_setup.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86 # install
        elif [ $tests = "CT" ]; then
            python3 tests/VRTE_CT/scripts/ct_setup.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86 # get img dependencies
            python3 tests/VRTE_CT/scripts/ct_setup.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86 # install
        elif [ $tests = "UT" ]; then
            python3 tests/VRTE_UT/scripts/ut_setup.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86 # get img dependencies
            python3 tests/VRTE_UT/scripts/ut_setup.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86 # install
        else
            echo "Unknown tests type!"
            usage
            exit 1
        fi
    elif [ $os = "qnx" -a $install -eq 1 ]; then
        if [ $tests = "BT" ]; then
            python3 tests/VRTE_BT/scripts/bt_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86 # get img dependencies
            python3 tests/VRTE_BT/scripts/bt_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86 # install
        elif [ $tests = "CT" ]; then
            python3 tests/VRTE_CT/scripts/ct_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86 # get img dependencies
            python3 tests/VRTE_CT/scripts/ct_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86 # install
        elif [ $tests = "UT" ]; then
            python3 tests/VRTE_UT/scripts/ut_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86 # get img dependencies
            python3 tests/VRTE_UT/scripts/ut_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86 # install
        else
            echo "Unknown tests type!"
            usage
            exit 1
        fi
    else
        if [ $os != "linux" -o $os != "qnx" ]; then  # wrong OS
            usage
            exit 1
        else
            echo Install skipped.
        fi
    fi

    if [ $tests = "BT" ]; then
        python3 -u tests/VRTE_BT/scripts/bt_run.py
    elif [ $tests = "CT" ]; then 
        python3 -u tests/VRTE_CT/scripts/ct_run.py
    elif [ $tests = "UT" ]; then
        python3 -u tests/VRTE_UT/scripts/ut_run.py
    else
        echo "Unknown tests type!"
        usage
        exit 1
    fi
}

install_and_run $OS $install $tests

exit 0