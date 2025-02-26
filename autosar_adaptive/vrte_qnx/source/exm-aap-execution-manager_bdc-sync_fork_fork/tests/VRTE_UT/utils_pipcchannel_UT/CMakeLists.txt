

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

# Turn off the pedantic flag for this target (testing zero-length buffers has a problem with this option)
get_target_property(target_options ${THIS_TEST_NAME} COMPILE_OPTIONS)
list(REMOVE_ITEM target_options "-pedantic")
set_property(TARGET ${THIS_TEST_NAME} PROPERTY COMPILE_OPTIONS ${target_options})

target_sources(${THIS_TEST_NAME}
        PRIVATE
        main.cpp
        PipcChannel_UT.cpp
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
        inc/
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/process_state_notifier/inc
)

target_link_libraries(${THIS_TEST_NAME}
        PRIVATE EXM::TEST_COMMON
        PRIVATE EXM::LOG
        PRIVATE ${GTEST_LIBS}
        PRIVATE EXM::TEST_FCT_REPLACEMENT
        PRIVATE test_support
)
