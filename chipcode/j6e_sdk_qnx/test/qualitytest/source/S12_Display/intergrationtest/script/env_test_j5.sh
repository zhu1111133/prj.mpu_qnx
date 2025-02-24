#!/bin/bash

export DISPLAY_TEST_PATH=/app/testcase/S12_Display/
export DISPLAY_BIN_PATH=${DISPLAY_TEST_PATH}bin/
export DISPLAY_CFG_PATH=${DISPLAY_TEST_PATH}testsuite/cfg/
export DISPLAY_RES_PATH=${DISPLAY_TEST_PATH}testsuite/res/
export PATH=${DISPLAY_TEST_PATH}testsuite/script/:$PATH
