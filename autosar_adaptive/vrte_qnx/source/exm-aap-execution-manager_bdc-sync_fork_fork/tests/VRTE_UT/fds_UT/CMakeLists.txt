

#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

setup_unit_test_base()

# If you want to include the "PrivatePipeGoodCase" test, you will need to find
# a mechanism to build the child executable...
# Child_UT.cpp
target_sources(${THIS_TEST_NAME}
    PRIVATE
    main.cpp
    FDS_Unit_UT.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/fds/src/FileDescriptorServer.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/fds/src/ProcessFdInfo.cpp
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/deliverables/src/fds/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc
    ${CMAKE_SOURCE_DIR}/deliverables/inc
)

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::FDS
    PRIVATE EXM::UTILS
    PRIVATE EXM::REP
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE test_support)
