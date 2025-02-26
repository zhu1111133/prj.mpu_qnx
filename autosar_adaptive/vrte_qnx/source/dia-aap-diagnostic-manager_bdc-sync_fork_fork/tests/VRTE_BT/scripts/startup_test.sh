#!/bin/sh

# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

# **********************************************************************************************************************
# *
# *  \brief This script provides functions to handle application and daemon startup procedure instrumentalizing the
# *         restart_utilities.sh helper script.
# *
# **********************************************************************************************************************

# include utilities file
. /opt/vrte/etc/runtime_utilities.sh

if [[ $(uname) == "Linux" ]]
then
    # to enable core dump
    ulimit -c unlimited
elif [[ $(uname) == "QNX" ]]
then
    # start qconn
    qconn &
else
    echo "Unsupported platform"
    exit
fi

# run startup sequence
startup_test
