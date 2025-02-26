#!/bin/bash
set -x

usage()
{
    echo "Usage is ${0} <linux|qnx> <astree|coverity> <single_existing_file|single_existing_dir|all> <setup>. Build must be done before AND setup must be done!"
    exit 1
}

if [ $# -lt 1 -o $# -gt 4 ]; then
    usage
fi

OS=${1:-"linux"}
tool=${2:-"both"}
run_mode=${3:-"all"}

if [[ "${tool}" != "astree" && "${tool}" != "coverity" && "${tool}" != "both" ]]; then
    echo "Wrong tool! Use either astree, coverity or leave blank (for both of them)"
    usage
fi

if [ $# -eq 4 ]; then ## perform setup also
    if [[ "${OS}" == "linux" ]]; then
        ara-dev setup --variant prp_class1_linux_qemu_x86
    elif [[ "${OS}" == "qnx" ]]; then
        ara-dev setup --variant prp_class1_qnx_qemu_x86
    else
        echo Unknown OS.
        usage
    fi
fi

## this is needed
ara-dev build-software-binaries --install
export PATH=/cov-analysis-linux64-2023.3.0/bin:"$PATH"


if [ -f $run_mode ]; then ## run on single file
    if [[ "${tool}" == "both" ]]; then
        ara-dev sca run --single-file $run_mode
    elif [[ "${tool}" == "astree" ]]; then #skip coverity
        ara-dev sca run --single-file $run_mode --skip-coverity
    elif [[ "${tool}" == "coverity" ]]; then #skip astree
        ara-dev sca run --single-file $run_mode --skip-astree
    fi ## we are checking for wrong tool above
elif [ -d $run_mode ]; then ## run on single dir
    if [[ "${tool}" == "both" ]]; then
        ara-dev sca run --single-directory $run_mode
    elif [[ "${tool}" == "astree" ]]; then #skip coverity
        ara-dev sca run --single-directory $run_mode --skip-coverity
    elif [[ "${tool}" == "coverity" ]]; then #skip astree
        ara-dev sca run --single-directory $run_mode --skip-astree
    fi ## we are checking for wrong tool above
elif [[ "${run_mode}" == "all" ]]; then # entire project
    echo "Will run for the entire project."
    if [[ "${tool}" == "both" ]]; then
        ara-dev sca run
    elif [[ "${tool}" == "astree" ]]; then ## skip coverity
        ara-dev sca run --skip-coverity
    else ## skip astree
        ara-dev sca run --skip-astree
    fi
else
    echo "Unknown option for the target files/directories/project!?"
    usage
fi
