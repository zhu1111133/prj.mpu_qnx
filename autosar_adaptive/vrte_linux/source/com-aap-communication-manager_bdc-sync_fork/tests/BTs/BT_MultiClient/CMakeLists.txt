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

setup_int_test_base()

# Required to get RootlessExecution.hpp
link_libraries(pipc_tests_common)

add_subdirectory(app1)
add_subdirectory(app2)
add_subdirectory(app3)
add_subdirectory(app4)
add_subdirectory(app5)
add_subdirectory(cfg)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(test.json.in test.json @ONLY)
