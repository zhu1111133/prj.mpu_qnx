#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

if (${AR_VERSION} STREQUAL "R1810")
setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
                PRIVATE
                ara_exec_r1810_UT.cpp
                Execution_Client_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/ara_exec_r1810/src/ExecutionClient.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/ara_exec_r1810/src/VersionInfo_LibrbAraExec_R1810.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/exclt/src/ExecutionClientImpl.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/exclt/src/ExecutionClientExt.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/exclt/src/ExecutionClientExtImpl.cpp
              )

    target_link_libraries(${THIS_TEST_NAME}
        PRIVATE ${GTEST_LIBS}
        PRIVATE EXM::ARA_EXEC
        PRIVATE EXM::TEST_COMMON
        PRIVATE test_support)

    target_include_directories(${THIS_TEST_NAME} PRIVATE
        ${EM_APPL}/deliverables/src/ara_exec_r1810/inc/)

endif()