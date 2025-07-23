#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

if (${AR_VERSION} STREQUAL "R2011")

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
                PRIVATE
                ara_exec_r2011_UT.cpp
                T_ARA_EXEC_r2011_Execution_Client.cpp
                )

target_link_libraries(${THIS_TEST_NAME}
        PRIVATE EXM::ARA_EXEC
        PRIVATE EXM::TEST_COMMON
        PRIVATE EXM::TEST_FCT_REPLACEMENT
        PRIVATE test_support)

# exclude rapidjson from coverage
# target_include_directories(${THIS_TEST_NAME} PRIVATE ${EM_APPL}/test/OSS/rapidjson/include)
target_include_directories(${THIS_TEST_NAME} PRIVATE ${EM_APPL}/deliverables/src/ara_exec_execution_client/inc/)
target_include_directories(${THIS_TEST_NAME} PUBLIC ${EM_APPL}/deliverables/inc/${AR_VERSION}/)

endif()
