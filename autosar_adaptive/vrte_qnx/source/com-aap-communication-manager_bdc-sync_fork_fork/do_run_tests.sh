#!/bin/bash

OS=$1
install=${2:-1}
tests=${3:-"BT"}

usage()
{
    echo "Usage is $0 [OS_NAME linux|qnx] <skip_install(1)|0> <tests(BT)|BM|UT|CT|heap>"
    exit 1
}

install_and_run()
{
    os=$1
    install=$2
    tests=$3

    if [ $# -eq 0 ] || [ $# -gt 3 ]; then
        usage
    fi
    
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
        elif [ $tests = "BM" ]; then
            python3 tests/BMs/scripts/bm_setup.py install -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86 # get img dependencies
            python3 tests/BMs/scripts/bm_setup.py image+assembly -p _sys_variants -d VRTEonLinux -v prp_class1_linux_qemu_x86 # install
        elif [ $tests = "heap" ]; then
            ### TODO: change when Heap Allocation is supported also on Linux
            echo Heap Allocation is supported at the moment only on QNX.
            exit 1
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
        elif [ $tests = "BM" ]; then
            python3 tests/BMs/scripts/bm_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86 # get img dependencies
            python3 tests/BMs/scripts/bm_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86 # install
        elif [ $tests = "heap" ]; then
            python3 tests/examples_heap_free/scripts/examples_heap_free_setup.py install -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86 # get img dependencies
            python3 tests/examples_heap_free/scripts/examples_heap_free_setup.py image+assembly -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86 # install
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
    elif [ $tests = "BM" ]; then
        pytest -c pytest_bm.ini
    elif [ $tests = "heap" ]; then ## at the moment, it enters here only if the used OS is qnx
    ### otherwise, if the used OS is linux, the execution is stopped above, so, no additional check needed here.
        python3 -u tests/examples_heap_free/scripts/examples_heap_free_run.py
    else
        echo "Unknown tests type!"
        usage
        exit 1
    fi
}

install_and_run $OS $install $tests

exit 0