#!/bin/bash

################################################################################
# C O P Y R I G H T
################################################################################
# Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
################################################################################

################################################################################
#
# --- AUTOMATED SMOKETEST ---
#
# Author     :  Suprathik Narasimhaiah (RBEI/ECF3)
# Description:  This test checks dlt logging functionality (for VRTE project)
# Group:        base,dlt
# Arch NOK:
# Board OK:
# Board NOK:
# Reset:        0
# Timeout:      10
# Check:        text
# Host-Pre:
# Host-Post:
#
################################################################################

TEST_APP_NAME=dlt-smoketest

echo "*****************************************************************************************"
echo "========================================================================================="
echo "========================================================================================="
echo "This is an AUTOMATED SMOKETEST. Application '$TEST_APP_NAME' will be executed"
echo "This is to test DLT logging functionality for VRTE project"
echo "========================================================================================="
echo "========================================================================================="
echo ""

./opt/vrte/dev-aap-dlt/bin/dlt-smoketest -n 20 "This is a demo DLT log msg"

echo ""
echo "========================================================================================="
echo "========================================================================================="
echo "The smoketest '$TEST_APP_NAME' for DLT has finished executing successfully"
echo "Information about the total number of passed/failed testcases can be seen above"
echo "========================================================================================="
echo "========================================================================================="
echo "*****************************************************************************************"
