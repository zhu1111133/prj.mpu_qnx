#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
        PRIVATE
        main.cpp
        ProcessLimits_UT.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/ProcessLimits.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Channel.cpp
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
        Misc_UT.cpp
        Mutex_UT.cpp
        MutexGuard_UT.cpp
        NumCores_UT.cpp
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
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/ProcessLimits.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Channel.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Expectations.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/IpcChannel.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/IpcClient.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/IpcServer.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Mutex.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/ResourceGroup.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/SchedulingParameters.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Thread.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Time.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/src/Timeout.cpp
        )

target_link_libraries(${THIS_TEST_NAME}
        PRIVATE EXM::TEST_COMMON
        PRIVATE EXM::UTILS
        PRIVATE ${GTEST_LIBS}
        PRIVATE EXM::TEST_FCT_REPLACEMENT
        PRIVATE test_support
        )
