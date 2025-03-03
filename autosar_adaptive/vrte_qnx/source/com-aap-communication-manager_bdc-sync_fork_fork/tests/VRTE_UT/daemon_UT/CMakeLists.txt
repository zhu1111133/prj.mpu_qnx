#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

# TODO:
# Gateway_UT needs to come last, not sure why
target_sources(${THIS_TEST_NAME}
    PRIVATE
        main_UT.cpp
        AraOnPipcDaemon_UT.cpp
)

# We need this include because the real header is generated with flatcfg, and we do not want
# to depend on file generation steps.
target_include_directories(${THIS_TEST_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/tests/common/stubs
    ${CMAKE_SOURCE_DIR}/tests/common/mockins
    ${CMAKE_SOURCE_DIR}/tests/common/mockins/daemon
    ${CMAKE_SOURCE_DIR}/source/sd
    ${CMAKE_SOURCE_DIR}/
)

target_link_libraries(${THIS_TEST_NAME} PRIVATE
    ara_com
    com_test_common
    pipc_tests_common
    arapipcd_lib
    ${HEAP_TRACER_LIB}
)



