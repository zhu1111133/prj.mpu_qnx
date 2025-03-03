#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

############################################
# Set configuration parameters
############################################

set(PROXIES
    "com/testing/bt/multi_processes/bt_multiprocesses_serviceinterface")

set(SKELETONS
    "com/testing/bt/multi_processes/bt_multiprocesses_serviceinterface")

set(ARXML_FILES
    "BT_MultiProcesses_ApplicationDesign.hadl")

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "true")

setup_binary_test_gen()
