//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      APL_APW_PRD_CT.cpp
/// @brief     Component test for the IProcess.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Maria Sumedre
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <mutex>
#include <condition_variable>

#include "Mock_IFileDescriptor.hpp"
#include "Mock_ITimeout.hpp"
#include "Mock_IAppInstPropertiesAccessor.hpp"
#include "Mock_IExecutor.hpp"
#include "Mock_ICriticalError.hpp"
#include "Mock_IApplicationError.hpp"
#include "Mock_ITimeoutServer.hpp"
#include "Mock_IFuncGroupStaticDataAccessor.hpp"

#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"

#include "apw/ApplicationWorker.hpp"
#include "apw/ApplicationWorkerRequest.hpp"
#include "apl/ApplicationLauncher.hpp"
#include "SesReporter.hpp"

#include "fgm/AppInstanceController.hpp"
#include "fgm/FuncGroupContainer.hpp"
#include "prd_base/StateNotification.hpp"
#include "prd_base/StateReporter.hpp"
#include "utils/DaemonMemoryPool.hpp"
// clang-format on

using ::testing::_;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::Expectation;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;

namespace exm
{

namespace testing
{

class APL_APW_PRD_CT : public ::testing::Test
{
public:
    APL_APW_PRD_CT()
            : appLauncher(mockPropertiesAccessor, mockExecutor, mockCriticalError, mockAppError, mockTimeoutServer, sesrepObject),
              process(appLauncher),
              appWorker(appLauncher, mockCriticalError),
              funcGroupContainer(appInstanceController, mockStaticDataAccessor, mockCriticalError),
              appInstanceController(appWorker, mockStaticDataAccessor, funcGroupContainer, mockCriticalError),
              timeOut(&mockTimeout),
              stateNotification(mockCriticalError),
              stateReporter(mockCriticalError, mockIFileDescriptor)
    {
    }

    void SetUp() override
    {
        int ret = pipe(fd);
        ASSERT_EQ(ret, 0);
        local_pipe.read_fd = fd[0];
        local_pipe.write_fd = fd[1];
        fgIds.Push_back(fgId);
        testThreadCanBeUnblocked = false;
    }

    void TearDown() override
    {
        fgIds.clear();
    }

    /*! \brief  Sets up the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::SetUpTestCase() before running the first
     * test in test case Foo.  Hence a sub-class can define its own
     * SetUpTestCase() method to shadow the one defined in the super class
     */
    static void SetUpTestCase()
    {
        exm::utils::InitDaemonMemoryPool();
    }

    /*! \brief Tears down the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::TearDownTestCase() after running the last
     * test in test case Foo.  Hence a sub-class can define its own
     * TearDownTestCase() method to shadow the one defined in the super class
     */
    static void TearDownTestCase()
    {
        exm::utils::DeInitDaemonMemoryPool();
    }

    Mock_IAppInstPropertiesAccessor mockPropertiesAccessor;
    Mock_IExecutor mockExecutor;
    Mock_ICriticalError mockCriticalError;
    Mock_IApplicationError mockAppError;
    Mock_ITimeoutServer mockTimeoutServer;
    Mock_IFuncGroupStaticDataAccessor mockStaticDataAccessor;
    Mock_ITimeout mockTimeout;
    Mock_IFileDescriptor mockIFileDescriptor;

    const AppInstId appInstId = static_cast<AppInstId>(42);
    utils::Pipe local_pipe{};
    int fd[2];
    uint32_t val{0U};

    exm::FuncGroupIds fgIds{};
    exm::FuncGroupId fgId = static_cast<exm::FuncGroupId>(43);

    bool alreadyStarted{true};
    bool* alreadyStartedPtr{&alreadyStarted};

    exm::apl::ApplicationLauncher appLauncher;
    ses::SesReporter sesrepObject;
    exm::apl::IProcess& process;
    exm::apw::ApplicationWorker appWorker;

    exm::fgm::FuncGroupContainer funcGroupContainer;
    exm::fgm::AppInstanceController appInstanceController;

    utils::ITimeout* timeOut = &mockTimeout;

    exm::prd::StateNotification stateNotification;
    exm::prd::StateReporter stateReporter;

    bool testThreadCanBeUnblocked{false};
    bool threadsCanBeCancelled{false};
    std::uint16_t timeoutInMilliseconds{100};
    std::mutex testMutex;
    std::condition_variable testConditionVar;
};

TEST_F(APL_APW_PRD_CT, Running)
{
    // For blocking the thread until ApplicationWorker::routine and StateReporter::routine can fulfill their actions
    std::unique_lock<std::mutex> testLock(testMutex);

    // create threads
    ASSERT_EQ(StdReturnType::OK, stateReporter.Start(&process));
    ASSERT_EQ(StdReturnType::OK, appWorker.Start(local_pipe));

    // ** AppInstanceController::StartAppInst ** -> See APL_APW_FGM_CT.cpp for more details
    Expectation GetNumberOfRestartAttemptsCalled =
            EXPECT_CALL(mockStaticDataAccessor, GetNumberOfRestartAttempts(appInstId, val)).WillOnce(Return(StdReturnType::OK));

    Expectation GetNewCalled = EXPECT_CALL(mockTimeoutServer, GetNew(_))
                                       .After(GetNumberOfRestartAttemptsCalled)
                                       .WillOnce(DoAll(SetArgReferee<0>(timeOut), Return(StdReturnType::OK)));
    Expectation IsAssignedMoreThanOneFgCalled =
            EXPECT_CALL(mockPropertiesAccessor, IsAssignedMoreThanOneFg(_)).After(GetNewCalled).WillOnce(Return(false));

    Expectation GetAppInfoCalled = EXPECT_CALL(mockPropertiesAccessor, GetAppInfo(_, _))
                                           .Times(1)
                                           .After(IsAssignedMoreThanOneFgCalled)
                                           .WillOnce(Return(StdReturnType::OK));

    Expectation GetAppDependenciesCalled = EXPECT_CALL(mockPropertiesAccessor, GetAppDependencies(_, _))
                                                   .Times(1)
                                                   .After(GetAppInfoCalled)
                                                   .WillOnce(Return(StdReturnType::OK));
    Expectation GetAppResolversCalled = EXPECT_CALL(mockPropertiesAccessor, GetAppResolvers(_, _))
                                                .Times(1)
                                                .After(GetAppDependenciesCalled)
                                                .WillOnce(Return(StdReturnType::OK));
    Expectation GetProcessRegisteredFuncGroupCalled = EXPECT_CALL(mockPropertiesAccessor, GetProcessRegisteredFuncGroup(_, _))
                                                              .Times(1)
                                                              .After(GetAppResolversCalled)
                                                              .WillOnce(Return(StdReturnType::OK));
    Expectation GetProcessStateCalled = EXPECT_CALL(mockPropertiesAccessor, GetProcessState(_, _))
                                                .Times(1)
                                                .After(GetProcessRegisteredFuncGroupCalled)
                                                .WillOnce(Return(StdReturnType::OK));
    Expectation StartCalled =
            EXPECT_CALL(mockTimeout, Start(_, _, _)).Times(1).After(GetProcessStateCalled).WillOnce(Return(StdReturnType::OK));

    Expectation spawnCalled = EXPECT_CALL(mockExecutor, spawn(_, _)).Times(1).After(StartCalled).WillOnce(Return(StdReturnType::OK));
    Expectation CancelCalled = EXPECT_CALL(mockTimeout, Cancel()).Times(1).WillOnce(Return(StdReturnType::OK));

    ASSERT_EQ(StdReturnType::OK, appInstanceController.StartAppInst(appInstId, alreadyStartedPtr));

    Expectation SecondGetProcessRegisteredFuncGroup = EXPECT_CALL(mockPropertiesAccessor, GetProcessRegisteredFuncGroup(_, _))
                                                              .Times(1)
                                                              .After(spawnCalled)
                                                              .WillOnce(Return(StdReturnType::OK));
    Expectation SecondGetProcessState = EXPECT_CALL(mockPropertiesAccessor, GetProcessState(_, _))
                                                .Times(1)
                                                .After(SecondGetProcessRegisteredFuncGroup)
                                                .WillOnce(Return(StdReturnType::OK));

    Expectation GetListOfFuncGroupIdsByAppIdCalled = EXPECT_CALL(mockStaticDataAccessor, GetListOfFuncGroupIdsByAppId(appInstId, _))
                                                             .Times(1)
                                                             .After(SecondGetProcessState)
                                                             .WillOnce(DoAll(SetArgReferee<1>(fgIds), Return(StdReturnType::OK)));

    Expectation GetListOfAppInstanceIDsCalled =
            EXPECT_CALL(mockStaticDataAccessor, GetListOfAppInstanceIDs(_, _, _, _, _))
                    .Times(1)
                    .After(GetListOfFuncGroupIdsByAppIdCalled)
                    .WillOnce(DoAll(InvokeWithoutArgs([&]() -> void { threadsCanBeCancelled = true; }), Return(StdReturnType::OK)));

    // StateReporter::DirectReportState is called here, so that we can check the communication between APL and PRD Base is
    // successfully working. The target methods to be tested here are 'running()' and GetApplicationState()
    ASSERT_EQ(StdReturnType::OK, stateReporter.DirectReportState(appInstId, exm::prd::StateNotification::Type::RUNNING));

    if (!testConditionVar.wait_for(testLock, std::chrono::milliseconds(300), [&] { return threadsCanBeCancelled; }))
    {
        // expect (not assert) so that threads can still be cancelled/joined later
        EXPECT_TRUE(false) << "Timeout occurred before the threads could be cancelled.";
    }

    // terminate threads
    ASSERT_EQ(StdReturnType::OK, appWorker.Cancel());
    ASSERT_EQ(StdReturnType::OK, stateReporter.Cancel());

    ASSERT_EQ(StdReturnType::OK, appWorker.Join());
    ASSERT_EQ(StdReturnType::OK, stateReporter.Join());
}

TEST_F(APL_APW_PRD_CT, TerminatingTerminated)
{
    // helpful variables
    FuncGroupId& funcGroupId = fgId;
    FuncGroupStateId funcGroupStateId;

    // For blocking the thread until ApplicationWorker::routine and StateReporter::routine can fulfill its actions
    std::unique_lock<std::mutex> testLock(testMutex);

    // create threads
    ASSERT_EQ(StdReturnType::OK, stateReporter.Start(&process));
    ASSERT_EQ(StdReturnType::OK, appWorker.Start(local_pipe));

    // ** AppInstanceController::StartAppInst ** -> See APL_APW_FGM_CT.cpp for more details
    EXPECT_CALL(mockStaticDataAccessor, GetNumberOfRestartAttempts(appInstId, val)).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockStaticDataAccessor, GetListOfFuncGroupIdsByAppId(appInstId, _))
            .WillRepeatedly(DoAll(SetArgReferee<1>(fgIds), Return(StdReturnType::OK)));
    EXPECT_CALL(mockStaticDataAccessor, GetListOfAppInstanceIDs(_, _, _, _, _)).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, IsAssignedMoreThanOneFg(_)).WillOnce(Return(false));
    EXPECT_CALL(mockTimeoutServer, GetNew(_)).WillOnce(DoAll(SetArgReferee<0>(timeOut), Return(StdReturnType::OK)));
    EXPECT_CALL(mockPropertiesAccessor, GetAppInfo(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, GetAppDependencies(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, GetAppResolvers(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, GetProcessRegisteredFuncGroup(_, _))
            .Times(AtLeast(2))
            .WillRepeatedly(DoAll(SetArgReferee<1>(funcGroupId), Return(StdReturnType::OK)));
    EXPECT_CALL(mockPropertiesAccessor, GetProcessState(_, _))
            .Times(AtLeast(2))
            .WillRepeatedly(DoAll(SetArgReferee<1>(funcGroupStateId), Return(StdReturnType::OK)));
    EXPECT_CALL(mockTimeout, Start(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockTimeout, Cancel()).Times(AtLeast(1)).WillRepeatedly(Return(StdReturnType::OK));
    EXPECT_CALL(mockExecutor, spawn(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    ASSERT_EQ(StdReturnType::OK, appInstanceController.StartAppInst(appInstId, alreadyStartedPtr));

    // ** appInstanceController.StopAppInst ** -> See APL_APW_FGM_CT.cpp for more details
    Expectation startStoppingTimeout = EXPECT_CALL(mockTimeout, Start(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockExecutor, terminate(_, _))
            .Times(1)
            .After(startStoppingTimeout)
            .WillOnce(DoAll(InvokeWithoutArgs([&]() -> void { testThreadCanBeUnblocked = true; }), Return(StdReturnType::OK)));
    ASSERT_EQ(StdReturnType::OK, appInstanceController.StopAppInst(appInstId, alreadyStartedPtr));

    // -----------------------------------------------
    // stateReporter.DirectReportState(_, TERMINATING)
    // -----------------------------------------------

    // StateReporter::DirectReportState is called here, so that we can check the communication between APL and PRD Base is successfully
    // working. The target method to be tested here is 'terminating()'.
    siginfo_t info;
    ASSERT_EQ(StdReturnType::OK, stateReporter.DirectReportState(appInstId, exm::prd::StateNotification::Type::TERMINATING));

    // Give thread time to fulfill terminating state operations
    if (!testConditionVar.wait_for(
                testLock,
                std::chrono::milliseconds(timeoutInMilliseconds),
                [&]
                {
                    return (4U == appLauncher.GetApplicationState(appInstId)); // 4U means TERMINATING in this case
                }))
    {
        // expect (not assert) so that threads can still be cancelled/joined later
        EXPECT_TRUE(false) << "Timeout occurred and the state has not been changed to TERMINATING.";
    }

    // ----------------------------------------------
    // stateReporter.DirectReportState(_, TERMINATED)
    // ----------------------------------------------

    // StateReporter::DirectReportState is called here, so that we can check the communication between APL and PRD Base is successfully
    // working. The target method to be tested here is 'terminated()'.
    ASSERT_EQ(
            StdReturnType::OK,
            stateReporter.DirectReportState(
                    appInstId, exm::prd::StateNotification::Type::TERMINATED, exm::apl::IProcess::AppTermState::TERM_SUCCESS, info));

    // Give thread time to fulfill terminated state operations
    if (!testConditionVar.wait_for(
                testLock,
                std::chrono::milliseconds(timeoutInMilliseconds),
                [&]
                {
                    return (5U == appLauncher.GetApplicationState(appInstId)); // 5U means TERMINATED in this case
                }))
    {
        // expect (not assert) so that threads can still be cancelled/joined later
        EXPECT_TRUE(false) << "Timeout occurred and the state has not been changed to TERMINATED.";
    }

    // terminate threads
    ASSERT_EQ(StdReturnType::OK, appWorker.Cancel());
    ASSERT_EQ(StdReturnType::OK, stateReporter.Cancel());

    ASSERT_EQ(StdReturnType::OK, appWorker.Join());
    ASSERT_EQ(StdReturnType::OK, stateReporter.Join());
}

TEST_F(APL_APW_PRD_CT, ErrorReportForNonexistentAppInstId)
{
    // For blocking the thread until ApplicationWorker::routine and StateReporter::routine can fulfill its actions
    std::unique_lock<std::mutex> testLock(testMutex);

    // create threads
    ASSERT_EQ(StdReturnType::OK, stateReporter.Start(&process));
    ASSERT_EQ(StdReturnType::OK, appWorker.Start(local_pipe));

    // ** AppInstanceController::StartAppInst ** -> See APL_APW_FGM_CT.cpp for more details
    EXPECT_CALL(mockStaticDataAccessor, GetNumberOfRestartAttempts(appInstId, val)).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockStaticDataAccessor, GetListOfFuncGroupIdsByAppId(appInstId, _))
            .WillRepeatedly(DoAll(SetArgReferee<1>(fgIds), Return(StdReturnType::OK)));
    EXPECT_CALL(mockPropertiesAccessor, IsAssignedMoreThanOneFg(_)).WillOnce(Return(false));
    EXPECT_CALL(mockTimeoutServer, GetNew(_)).WillOnce(DoAll(SetArgReferee<0>(timeOut), Return(StdReturnType::OK)));
    EXPECT_CALL(mockPropertiesAccessor, GetAppInfo(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, GetAppDependencies(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, GetAppResolvers(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, GetProcessRegisteredFuncGroup(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, GetProcessState(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockTimeout, Start(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockTimeout, Cancel()).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockExecutor, spawn(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    ASSERT_EQ(StdReturnType::OK, appInstanceController.StartAppInst(appInstId, alreadyStartedPtr));

    // ----------------------------------------------------------
    // stateReporter.DirectReportState(NonExistentAppId, RUNNING)
    // ----------------------------------------------------------

    // call StateReporter::DirectReportState(NonExistentAppId, RUNNING)
    EXPECT_CALL(mockCriticalError, report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT)).Times(1);
    ASSERT_EQ(
            StdReturnType::INVALID_ARGUMENTS,
            stateReporter.DirectReportState(static_cast<AppInstId>(44), exm::prd::StateNotification::Type::RUNNING));

    // ** appInstanceController.StopAppInst ** -> See APL_APW_FGM_CT.cpp for more details
    Expectation startStoppingTimeout = EXPECT_CALL(mockTimeout, Start(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockExecutor, terminate(_, _))
            .Times(1)
            .After(startStoppingTimeout)
            .WillOnce(DoAll(InvokeWithoutArgs([&]() -> void { testThreadCanBeUnblocked = true; }), Return(StdReturnType::OK)));
    ASSERT_EQ(StdReturnType::OK, appInstanceController.StopAppInst(appInstId, alreadyStartedPtr));

    // Let ApplicationWorker::routine and StateReporter::routine fulfill their actions
    if (!testConditionVar.wait_for(testLock, std::chrono::milliseconds(timeoutInMilliseconds), [&] { return testThreadCanBeUnblocked; }))
    {
        // expect (not assert) so that threads can still be cancelled/joined later
        EXPECT_TRUE(false) << "Timeout occurred before the test thread could be unblocked.";
    }

    // terminate threads
    ASSERT_EQ(StdReturnType::OK, appWorker.Cancel());
    ASSERT_EQ(StdReturnType::OK, stateReporter.Cancel());

    ASSERT_EQ(StdReturnType::OK, appWorker.Join());
    ASSERT_EQ(StdReturnType::OK, stateReporter.Join());
}

TEST_F(APL_APW_PRD_CT, ErrorAppReportsRunningTwiceConsecutively)
{
    // helpful variables
    FuncGroupId& funcGroupId = fgId;
    FuncGroupStateId funcGroupStateId;

    // For blocking the thread until ApplicationWorker::routine and StateReporter::routine can fulfill its actions
    std::unique_lock<std::mutex> testLock(testMutex);

    // create threads
    ASSERT_EQ(StdReturnType::OK, stateReporter.Start(&process));
    ASSERT_EQ(StdReturnType::OK, appWorker.Start(local_pipe));

    // ** AppInstanceController::StartAppInst ** -> See APL_APW_FGM_CT.cpp for more details
    EXPECT_CALL(mockStaticDataAccessor, GetNumberOfRestartAttempts(appInstId, val)).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockStaticDataAccessor, GetListOfFuncGroupIdsByAppId(appInstId, _))
            .WillRepeatedly(DoAll(SetArgReferee<1>(fgIds), Return(StdReturnType::OK)));
    EXPECT_CALL(mockPropertiesAccessor, IsAssignedMoreThanOneFg(_)).WillOnce(Return(false));
    EXPECT_CALL(mockTimeoutServer, GetNew(_)).WillOnce(DoAll(SetArgReferee<0>(timeOut), Return(StdReturnType::OK)));
    EXPECT_CALL(mockPropertiesAccessor, GetAppInfo(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, GetAppDependencies(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, GetAppResolvers(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockPropertiesAccessor, GetProcessRegisteredFuncGroup(_, _))
            .Times(2)
            .WillRepeatedly(DoAll(SetArgReferee<1>(funcGroupId), Return(StdReturnType::OK)));
    EXPECT_CALL(mockPropertiesAccessor, GetProcessState(_, _))
            .Times(2)
            .WillRepeatedly(DoAll(SetArgReferee<1>(funcGroupStateId), Return(StdReturnType::OK)));
    EXPECT_CALL(mockTimeout, Start(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockTimeout, Cancel()).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockExecutor, spawn(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    ASSERT_EQ(StdReturnType::OK, appInstanceController.StartAppInst(appInstId, alreadyStartedPtr));

    // -----------------------------------------------
    // 2 x stateReporter.DirectReportState(_, RUNNING)
    // -----------------------------------------------

    // call StateReporter::DirectReportState(_, RUNNING) consecutively and expect an error on the second call
    ASSERT_EQ(StdReturnType::OK, stateReporter.DirectReportState(appInstId, exm::prd::StateNotification::Type::RUNNING));

    // Give thread time to fulfill running state operations
    if (!testConditionVar.wait_for(
                testLock,
                std::chrono::milliseconds(timeoutInMilliseconds),
                [&]
                {
                    return (3U == appLauncher.GetApplicationState(appInstId)); // 3U means RUNNING in this case
                }))
    {
        // expect (not assert) so that threads can still be cancelled/joined later
        EXPECT_TRUE(false) << "Timeout occurred and the state has not been changed to RUNNING.";
    }

    ASSERT_EQ(StdReturnType::INVALID_ARGUMENTS, stateReporter.DirectReportState(appInstId, exm::prd::StateNotification::Type::RUNNING));

    // ** appInstanceController.StopAppInst ** -> See APL_APW_FGM_CT.cpp for more details
    Expectation startStoppingTimeout = EXPECT_CALL(mockTimeout, Start(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockExecutor, terminate(_, _))
            .Times(1)
            .After(startStoppingTimeout)
            .WillOnce(DoAll(InvokeWithoutArgs([&]() -> void { testThreadCanBeUnblocked = true; }), Return(StdReturnType::OK)));
    ASSERT_EQ(StdReturnType::OK, appInstanceController.StopAppInst(appInstId, alreadyStartedPtr));

    // Let ApplicationWorker::routine and StateReporter::routine fulfill their actions
    if (!testConditionVar.wait_for(testLock, std::chrono::milliseconds(timeoutInMilliseconds), [&] { return testThreadCanBeUnblocked; }))
    {
        // expect (not assert) so that threads can still be cancelled/joined later
        EXPECT_TRUE(false) << "Timeout occurred before the test thread could be unblocked.";
    }

    // terminate threads
    ASSERT_EQ(StdReturnType::OK, appWorker.Cancel());
    ASSERT_EQ(StdReturnType::OK, stateReporter.Cancel());

    ASSERT_EQ(StdReturnType::OK, appWorker.Join());
    ASSERT_EQ(StdReturnType::OK, stateReporter.Join());
}

} // namespace testing
} // namespace exm