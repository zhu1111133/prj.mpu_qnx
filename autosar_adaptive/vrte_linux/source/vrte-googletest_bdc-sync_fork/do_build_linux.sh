#!/bin/bash
echo "
# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# *********************************************************************************************************************"

echo -e "Script:\t"    $0
echo -e "Date:\t"      $(date)
echo -e "Node:\t"      $(hostname)
echo -e "User:\t"      $USER
echo

ROOT_DIR=$PWD


RB_VRTE_6i_linux_gcc_x86_64_cmake_toolchain="$ROOT_DIR/_misc/cmake-toolchain/custom_gcc_toolchain_ntox86_64_linux"

# check if compatible Python version is installed 
case "$(python3 --version 2>&1)" in
    *" 3."*)
        echo "Python version found: $(python3 --version 2>&1)"
        ;;
    *)
        echo "Error: python3 not installed"
        echo "will exit with exit code 1"
        exit 1
        ;;
esac

python3 do_build_linux.py -t1=$RB_VRTE_6i_linux_gcc_x86_64_cmake_toolchain


