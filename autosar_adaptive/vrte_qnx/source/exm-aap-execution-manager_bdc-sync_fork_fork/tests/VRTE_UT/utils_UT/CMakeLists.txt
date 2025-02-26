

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
        ProcessLimits_UT.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/ProcessLimits.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Channel.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/PipcChannelSTM.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Expectations.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/IpcChannel.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/IpcClient.cpp
        LinearObjAllocator_UT.cpp
        AppContainer_UT.cpp
        Channel_UT.cpp
        Credentials_UT.cpp
        ExecInstanceAttr_UT.cpp
        Expectations_UT.cpp
        IpcChannel_UT.cpp
        IpcClient_UT.cpp
        IpcServer_UT.cpp
        Misc_UT.cpp
        Mutex_UT.cpp
        MutexGuard_UT.cpp
        PipcChannelSTM_UT.cpp
        ResourceGroup_UT.cpp
        RingBuffer_UT.cpp
        RingBufferExpectation_UT.cpp
        Serialization_UT.cpp
        Thread_UT.cpp
        ThreadCancelling_UT.cpp
        ThreadNoExecute_UT.cpp
        Time_UT.cpp
        Timeout_UT.cpp
        TimeoutServer_UT.cpp
        TimeoutServerLock_UT.cpp
        Vector_UT.cpp
        String_UT.cpp
        Memory_UT.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/ProcessLimits.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Channel.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Expectations.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/IpcChannel.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/IpcClient.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/IpcServer.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Mutex.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/ResourceGroup.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Thread.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Time.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Timeout.cpp
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/process_state_notifier/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/ses_reporter/inc
)

target_link_libraries(${THIS_TEST_NAME}
        PRIVATE EXM::TEST_COMMON
        PRIVATE EXM::UTILS
        PRIVATE EXM::SES_REPORTER
        PRIVATE ${GTEST_LIBS}
        PRIVATE EXM::TEST_FCT_REPLACEMENT
        PRIVATE test_support
)
