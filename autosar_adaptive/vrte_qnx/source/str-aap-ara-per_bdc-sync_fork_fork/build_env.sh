#!/bin/sh
# @copyright 2021 Robert Bosch GmbH. All rights reserved.

export RB_VRTE_STR_ROOT=$PWD

echo 'RB_VRTE_STR_ROOT='$RB_VRTE_STR_ROOT

#build and install path specified for project
export LIN_INSTALL_DIR=install

echo 'LIN_INSTALL_DIR = '$LIN_INSTALL_DIR

export LIN_BUILD_DIR=build

echo 'LIN_BUILD_DIR='$LIN_BUILD_DIR

echo "execute the script do_build_linux.sh now..."
