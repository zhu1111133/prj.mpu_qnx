#!/bin/bash

SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)

export ROOT_PATH=$SCRIPT_DIR/../..
export ROOT_CUSTOMER_PATH=$SCRIPT_DIR/../../customers/jetour

source $ROOT_CUSTOMER_PATH/scripts/platform_build.sh

platform_setup

bd otapackage all