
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

target_sources(${THIS_TEST_NAME}
        PRIVATE
        main.cpp
        ThreadClient_UT.cpp
        ThreadAttr_UT.cpp
        ThreadAttrParser_UT.cpp
        ThreadAttrParserUtility_UT.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/thclt/src/ThreadAttrParser.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/thclt/src/ThreadAttrParserUtility.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/thclt/src/Thread.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/thclt/src/ThreadAttr.cpp
        )

target_include_directories(${THIS_TEST_NAME} 
    BEFORE
    PRIVATE
    ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc
)

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::THCLT
    PRIVATE EXM::UTILS
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE test_support)
