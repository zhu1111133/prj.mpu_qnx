#!/bin/bash

OS=$1
install=${2:-1}

usage()
{
    echo "Usage is $0 [OS_NAME linux|qnx] <skip_install(1)|0>"
    exit 1
}

install_and_build()
{
    os=$1
    install=${2:-0} # install is happening by default
    if [ ! -d "_sys_variants" ]; then # variants not fetched
        conan search system_variant_profiles # this is just for listing the available variants.
        variants=$(conan search system_variant_profiles | tail -n 1) # fetch last available variant from remotes
        conan install "${variants}" -u # install variants
    fi
    
    if [ $os = "linux" -a $install -eq 1 ]; then
        conan install conanfile.py -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality
        
    elif [ $os = "qnx" -a $install -eq 1 ]; then
        conan install conanfile.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality 
    
    else
        if [ $os != "linux" -a $os != "qnx" ]; then  # wrong OS
            usage
            exit 1
        else
            echo Install skipped.
        fi
    fi

    conan build . # build
}

if [ $# -lt 1 -o $# -gt 2 ]; then
    usage
fi

install_and_build $OS $install

exit 0
