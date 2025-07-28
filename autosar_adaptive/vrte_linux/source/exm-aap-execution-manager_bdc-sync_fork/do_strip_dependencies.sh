#!/bin/bash
if [ -z "${1+z}" ]; then
        echo "no component cluster argument given"
        exit 1
fi
COMPONENT_CLUSTER=$1
POSTFIX=$2

VRTE_VERSION=R18-12-plf
echo "stripping binary artifacts for ${COMPONENT_CLUSTER}"
echo "using postfix: ${POSTFIX}"

echo "${RB_VRTE_ROOT}/${VRTE_VERSION}/vrte_env.sh"
. ${RB_VRTE_ROOT}/${VRTE_VERSION}/vrte_env.sh

BINPATH=${RB_VRTE_6i_SDKS}/qnx/host/linux/x86_64/usr/bin
echo "BINPATH=${BINPATH}"

declare -a PATHS=(
        "lib/*.a"
        "lib/*.so"
         "bin/*"
        "${COMPONENT_CLUSTER}/bin/*"
        "${COMPONENT_CLUSTER}/lib/*.a"
        "${COMPONENT_CLUSTER}/lib/*.so"
)


do_strip() {
        ARCH=$1
        OS=$2
        echo "stripping debug symbols for ${OS}_${ARCH}"
        for PATH in ${PATHS[@]}; do
                shopt -s nullglob
                for f in _dep_${OS}_${ARCH}${POSTFIX}/${PATH}; do
                        echo strip file ${f}
                        if [ ${ARCH} == "aarch64" ]; then
                                ${BINPATH}/ntoaarch64-strip --strip-debug --preserve-dates ${f}
                        else
                                ${BINPATH}/ntox86_64-strip --strip-debug --preserve-dates ${f}
                        fi
                done
                shopt -u nullglob
         done
}

do_strip aarch64 qnx
do_strip x86_64 qnx
do_strip aarch64 QNX
do_strip x86_64 QNX
