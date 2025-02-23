#!/bin/bash

function handle_toolchain()
{
    cd toolchain
    toolchain_name=`ls`
    tar Jxf $toolchain_name -C ./
    toolchain_name=${toolchain_name%*.tar.xz}
    echo $toolchain_name
}

function get_HB_LDFLAGS()
{
    for line in $(find ./appuser/hobot/lib -type d | grep -v "modules" | grep -v "firmware"); do
        line=${line#.*}
        ldflags+="-L${top}${line} "
        ldflags+="${rpath_link}${top}${line} "
    done
    ldflags+="-L${top}/appuser/hobot/usr/lib "
    ldflags+="${rpath_link}${top}/appuser/hobot/usr/lib "
    ldflags+="-L${top}/appuser/usr/lib "
    ldflags+="${rpath_link}${top}/hobot/usr/lib "
}

top=`pwd`
toolchain_name=""
ldflags=""
rpath_link="-Wl,-rpath-link="
# handle_toolchain
cd $top
get_HB_LDFLAGS

# # HB_INCS
export CROSS_COMPILE=${top}/toolchain/${toolchain_name}/bin/aarch64-linux-gnu-
export LD_LIBRARY_PATH="${top}/toolchain/${toolchain_name}/lib/x86_64-linux-gnu:$LD_LIBRARY_PATH"
export HB_LDFLAGS=$ldflags
export HB_INCS="-I${top}/appuser/hobot/include/"

echo "Changed Environment variables:"
echo -e "\tCROSS_COMPILE: $CROSS_COMPILE"
echo -e "\tLD_LIBRRARY_PATH: $LD_LIBRARY_PATH"

echo "Please read the detailed description of \"HB_LDFLAGS\" and \"HB_INCS\" in Readme before compiling"
