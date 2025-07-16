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
/// @file      APL_APW_FGM_CT.cpp
/// @brief     Component test for the IAppInstanceWorker.hpp and
///            IAppInstanceWorkerNotificator.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Maria Sumedre
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <mutex>
#include <condition_variable>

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

class APL_APW_FGM_CT : public ::testing::Test
{
public:
    APL_APW_FGM_CT()
            : appLauncher(mockPropertiesAccessor, mockExecutor, mockCriticalError, mockAppError, mockTimeoutServer, sesrepObject),
              appWorker(appLauncher, mockCriticalError),
              funcGroupContainer(appInstanceController, mockStaticDataAccessor, mockCriticalError),
              appInstanceController(appWorker, mockStaticDataAccessor, funcGroupContainer, mockCriticalError),
              timeOut(&mockTimeout)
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

    Mock_IAppInstPropertiesAccessor mockPropertiesAccessor;
    Mock_IExecutor mockExecutor;
    Mock_ICriticalError mockCriticalError;
    Mock_IApplicationError mockAppError;
    Mock_ITimeoutServer mockTimeoutServer;
    Mock_IFuncGroupStaticDataAccessor mockStaticDataAccessor;
    Mock_ITimeout mockTimeout;

    exm::AppInstId appInstId{static_cast<exm::AppInstId>(42)};
    utils::Pipe local_pipe{};
    int fd[2];
    uint32_t val{0U};

    exm::FuncGroupIds fgIds{};
    exm::FuncGroupId fgId = static_cast<exm::FuncGroupId>(43);

    bool alreadyStarted{true};
    bool* alreadyStartedPtr{&alreadyStarted};

    exm::apl::ApplicationLauncher appLauncher;
    exm::apw::ApplicationWorker appWorker;
    ses::SesReporter sesrepObject;

    exm::fgm::FuncGroupContainer funcGroupContainer;
    exm::fgm::AppInstanceController appInstanceController;

    utils::ITimeout* timeOut = &mockTimeout;

    bool testThreadCanBeUnblocked{false};
    std::uint16_t timeoutInMilliseconds{100};
    std::mutex testMutex;
    std::condition_variable testConditionVar;
};

TEST_F(APL_APW_FGM_CT, StartStopAppInst)
{
    // helpful variables
    FuncGroupId& funcGroupId = fgId;
    FuncGroupStateId funcGroupStateId;

    // For blocking the thread until ApplicationWorker::routine can fulfill its actions
    std::unique_lock<std::mutex> testLock(testMutex);

    // ----------------------------------
    // appInstanceController.StartAppInst
    // ----------------------------------

    // Make sure appWorker is not started
    ASSERT_EQ(StdReturnType::INVALID_STATE, appWorker.Join());
    // Start appWorker
    ASSERT_EQ(StdReturnType::OK, appWorker.Start(local_pipe));

    // AppInstanceController::StartAppInst -> GetOrCreateIndexOfAppInstCounter -> CreateAppInstCounter:
    Expectation GetNumberOfRestartAttemptsCalled =
            EXPECT_CALL(mockStaticDataAccessor, GetNumberOfRestartAttempts(appInstId, val)).WillOnce(Return(StdReturnType::OK));

    // StartAppInst related to APL contains an ApplicationInstance which would call Initialize method from Timeout
    Expectation GetNewCalled = EXPECT_CALL(mockTimeoutServer, GetNew(_))
                                       .After(GetNumberOfRestartAttemptsCalled)
                                       .WillOnce(DoAll(SetArgReferee<0>(timeOut), Return(StdReturnType::OK)));

    // from inside initiateStartInternal method
    Expectation IsAssignedMoreThanOneFgCalled =
            EXPECT_CALL(mockPropertiesAccessor, IsAssignedMoreThanOneFg(_)).After(GetNewCalled).WillOnce(Return(false));

    // from accessAppConfig method called via initiateStartInternal method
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

    // ApplicationInstance::setStateInitializingIfPossible
    Expectation GetProcessRegisteredFuncGroupCalled = EXPECT_CALL(mockPropertiesAccessor, GetProcessRegisteredFuncGroup(_, _))
                                                              .Times(1)
                                                              .After(GetAppResolversCalled)
                                                              .WillOnce(DoAll(SetArgReferee<1>(funcGroupId), Return(StdReturnType::OK)));
    Expectation GetProcessStateCalled = EXPECT_CALL(mockPropertiesAccessor, GetProcessState(_, _))
                                                .Times(1)
                                                .After(GetProcessRegisteredFuncGroupCalled)
                                                .WillOnce(DoAll(SetArgReferee<1>(funcGroupStateId), Return(StdReturnType::OK)));

    // AppInstanceController::StartAppInst -> ApplicationLauncher::StartAppInst -> ApplicationInstance::initiateStart ->
    // initiateStartOperation -> initiateStartInternal -> initializeIfPossibleInternal
    // -> Operation::StartTimeout -> Timeout::Start_StartingTimeout
    Expectation StartCalled =
            EXPECT_CALL(mockTimeout, Start(_, _, _)).Times(1).After(GetProcessStateCalled).WillOnce(Return(StdReturnType::OK));

    // ApplicationInstance::initiateStartOperation
    EXPECT_CALL(mockTimeout, Cancel()).Times(1).WillOnce(Return(StdReturnType::OK));

    // ApplicationInstance::initializeIfPossibleInternal
    Expectation spawnCalled = EXPECT_CALL(mockExecutor, spawn(_, _)).Times(1).After(StartCalled).WillOnce(Return(StdReturnType::OK));

    // method to be tested
    ASSERT_EQ(StdReturnType::OK, appInstanceController.StartAppInst(appInstId, alreadyStartedPtr));

    // ApplicationInstance::setStateInitializingIfPossible
    Expectation SecondGetProcessRegisteredFuncGroupCalled =
            EXPECT_CALL(mockPropertiesAccessor, GetProcessRegisteredFuncGroup(_, _))
                    .Times(1)
                    .After(spawnCalled)
                    .WillOnce(DoAll(SetArgReferee<1>(funcGroupId), Return(StdReturnType::OK)));
    Expectation SecondGetProcessStateCalled = EXPECT_CALL(mockPropertiesAccessor, GetProcessState(_, _))
                                                      .Times(1)
                                                      .After(SecondGetProcessRegisteredFuncGroupCalled)
                                                      .WillOnce(DoAll(SetArgReferee<1>(funcGroupStateId), Return(StdReturnType::OK)));

    // ApplicationWorker::routine -> ApplicationWorkerRequest::Notify -> AppInstanceController::AppInstStatusChanged
    Expectation GetListOfFuncGroupIdsByAppIdCalled = EXPECT_CALL(mockStaticDataAccessor, GetListOfFuncGroupIdsByAppId(appInstId, _))
                                                             .Times(1)
                                                             .After(spawnCalled)
                                                             .WillOnce(DoAll(SetArgReferee<1>(fgIds), Return(StdReturnType::OK)));

    Expectation GetListOfAppInstanceIDsCalled =
            EXPECT_CALL(mockStaticDataAccessor, GetListOfAppInstanceIDs(_, _, _, _, _))
                    .Times(1)
                    .After(GetListOfFuncGroupIdsByAppIdCalled)
                    .WillOnce(DoAll(InvokeWithoutArgs([&]() -> void { testThreadCanBeUnblocked = true; }), Return(StdReturnType::OK)));

    // Call running on appInstId for AppInstanceController::AppInstStatusChanged to be executed
    appLauncher.running(appInstId);

    // Let ApplicationLauncher::running fulfill its actions
    if (!testConditionVar.wait_for(testLock, std::chrono::milliseconds(timeoutInMilliseconds), [&] { return testThreadCanBeUnblocked; }))
    {
        // expect (not assert) so that the thread can still be cancelled/joined later
        EXPECT_TRUE(false) << "Timeout occurred before the test thread could be unblocked.";
    }
    testThreadCanBeUnblocked = false;

    // ---------------------------------
    // appInstanceController.StopAppInst
    // ---------------------------------
    {
        // AppInstanceController::StopAppInst -> ApplicationLauncher::StopAppInst -> ApplicationInstance::initiateStop ->
        // initiateStopInternal -> terminateIfPossible
        // -> Operation::Cancel -> Timeout::Start_StoppingTimeout
        Expectation startStoppingTimeout = EXPECT_CALL(mockTimeout, Start(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));

        // AppInstanceController::StopAppInst -> ApplicationLauncher::StopAppInst -> ApplicationInstance::initiateStop ->
        // initiateStopInternal -> terminateIfPossible -> IExecutor::terminate
        EXPECT_CALL(mockExecutor, terminate(_, _))
                .Times(1)
                .After(startStoppingTimeout)
                .WillOnce(DoAll(InvokeWithoutArgs([&]() -> void { testThreadCanBeUnblocked = true; }), Return(StdReturnType::OK)));

        // method to be tested
        ASSERT_EQ(StdReturnType::OK, appInstanceController.StopAppInst(appInstId, alreadyStartedPtr));
    }

    // Let ApplicationWorker::routine fulfill its actions
    if (!testConditionVar.wait_for(testLock, std::chrono::milliseconds(timeoutInMilliseconds), [&] { return testThreadCanBeUnblocked; }))
    {
        // expect (not assert) so that the thread can still be cancelled/joined later
        EXPECT_TRUE(false) << "Timeout occurred before the test thread could be unblocked.";
    }

    // Cancel appWorker to exit routine
    ASSERT_EQ(StdReturnType::OK, appWorker.Cancel());
    // Stop appWorker
    ASSERT_EQ(StdReturnType::OK, appWorker.Join());
}

TEST_F(APL_APW_FGM_CT, StartCheckingForUnexpectedTermination)
{
    // ApplicationWorker::StartCheckingForUnexpectedTermination -> ApplicationWorkerRequest::StartCheckingForUnexpectedTermination
    // -> ApplicationLauncher::StartCheckingForUnexpectedTermination -> ApplicationInstance::InitiateCheckingForUnexpectedTermination
    // -> Operation::Initialize -> Timeout::Initialize
    EXPECT_CALL(mockTimeoutServer, GetNew(_)).WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(timeOut), Return(StdReturnType::OK)));

    // method to be tested
    ASSERT_EQ(StdReturnType::OK, appInstanceController.StartCheckingForUnexpectedTermination(appInstId));
}

TEST_F(APL_APW_FGM_CT, StartStopAppInstFailure)
{
    // For blocking the thread until ApplicationWorker::routine can fulfill its actions
    std::unique_lock<std::mutex> testLock(testMutex);

    // ----------------------------------
    // appInstanceController.StartAppInst
    // ----------------------------------

    // Make sure appWorker is not started
    ASSERT_EQ(StdReturnType::INVALID_STATE, appWorker.Join());
    // Start appWorker
    ASSERT_EQ(StdReturnType::OK, appWorker.Start(local_pipe));

    // report called each time error is raised
    EXPECT_CALL(mockCriticalError, report(_)).Times(AtLeast(1));

    // AppInstanceController::StartAppInst -> GetOrCreateIndexOfAppInstCounter -> CreateAppInstCounter:
    Expectation getRestartAttempts =
            EXPECT_CALL(mockStaticDataAccessor, GetNumberOfRestartAttempts(appInstId, val)).Times(1).WillOnce(Return(StdReturnType::OK));

    // ApplicationWorker::routine -> ApplicationWorkerRequest::Notify -> AppInstanceController::AppInstStatusChanged
    EXPECT_CALL(mockStaticDataAccessor, GetListOfFuncGroupIdsByAppId(appInstId, _))
            .Times(1)
            .After(getRestartAttempts)
            .WillOnce(
                    DoAll(SetArgReferee<1>(fgIds),
                          InvokeWithoutArgs([&]() -> void { testThreadCanBeUnblocked = true; }),
                          Return(StdReturnType::GENERAL_ERROR)));
    EXPECT_CALL(mockStaticDataAccessor, GetListOfAppInstanceIDs(_, _, _, _, _)).Times(0);

    // from inside initiateStartInternal method
    EXPECT_CALL(mockPropertiesAccessor, IsAssignedMoreThanOneFg(_)).Times(0);

    // StartAppInst related to APL contains an ApplicationInstance which would call Initialize method from Timeout
    // GetNew returns GENERAL_ERROR
    EXPECT_CALL(mockTimeoutServer, GetNew(_)).Times(1).WillOnce(DoAll(SetArgReferee<0>(timeOut), Return(StdReturnType::GENERAL_ERROR)));

    // from accessAppConfig method called via initiateStartInternal method
    EXPECT_CALL(mockPropertiesAccessor, GetAppInfo(_, _)).Times(0);
    EXPECT_CALL(mockPropertiesAccessor, GetAppDependencies(_, _)).Times(0);
    EXPECT_CALL(mockPropertiesAccessor, GetAppResolvers(_, _)).Times(0);

    // ApplicationInstance::setStateInitializingIfPossible
    EXPECT_CALL(mockPropertiesAccessor, GetProcessRegisteredFuncGroup(_, _)).Times(0);
    EXPECT_CALL(mockPropertiesAccessor, GetProcessState(_, _)).Times(0);

    // AppInstanceController::StartAppInst -> ApplicationLauncher::StartAppInst -> ApplicationInstance::initiateStart ->
    // initiateStartOperation -> initiateStartInternal -> initializeIfPossibleInternal
    // -> Operation::StartTimeout -> Timeout::Start_StartingTimeout
    EXPECT_CALL(mockTimeout, Start(_, _, _)).Times(0);

    // ApplicationInstance::initiateStartOperation
    EXPECT_CALL(mockTimeout, Cancel()).Times(0);

    // ApplicationInstance::initializeIfPossibleInternal
    EXPECT_CALL(mockExecutor, spawn(_, _)).Times(0);

    // method to be tested
    ASSERT_EQ(StdReturnType::FATAL_ERROR, appInstanceController.StartAppInst(appInstId, alreadyStartedPtr));

    // Call running on appInstId for AppInstanceController::AppInstStatusChanged to be executed
    appLauncher.running(appInstId);

    // ---------------------------------
    // appInstanceController.StopAppInst
    // ---------------------------------

    // AppInstanceController::StopAppInst -> ApplicationLauncher::StopAppInst -> ApplicationInstance::initiateStop ->
    // initiateStopInternal -> terminateIfPossible
    // -> Operation::Cancel -> Timeout::Start_StoppingTimeout
    EXPECT_CALL(mockTimeout, Start(_, _, _)).Times(0);

    // AppInstanceController::StopAppInst -> ApplicationLauncher::StopAppInst -> ApplicationInstance::initiateStop ->
    // initiateStopInternal -> terminateIfPossible -> IExecutor::terminate
    EXPECT_CALL(mockExecutor, terminate(_, _)).Times(0);

    // method to be tested
    ASSERT_EQ(StdReturnType::OK, appInstanceController.StopAppInst(appInstId, alreadyStartedPtr));

    // Let ApplicationWorker::routine fulfill its actions
    if (!testConditionVar.wait_for(testLock, std::chrono::milliseconds(timeoutInMilliseconds), [&] { return testThreadCanBeUnblocked; }))
    {
        // expect (not assert) so that the thread can still be cancelled/joined later
        EXPECT_TRUE(false) << "Timeout occurred before the test thread could be unblocked.";
    }

    // Cancel appWorker to exit routine
    ASSERT_EQ(StdReturnType::OK, appWorker.Cancel());
    // Stop appWorker
    ASSERT_EQ(StdReturnType::OK, appWorker.Join());
}

TEST_F(APL_APW_FGM_CT, StartCheckingForUnexpectedTerminationFailure)
{
    // report called each time error is raised
    EXPECT_CALL(mockCriticalError, report(_)).Times(AtLeast(1));

    // ApplicationWorker::StartCheckingForUnexpectedTermination -> ApplicationWorkerRequest::StartCheckingForUnexpectedTermination
    // -> ApplicationLauncher::StartCheckingForUnexpectedTermination -> ApplicationInstance::InitiateCheckingForUnexpectedTermination
    // -> Operation::Initialize -> Timeout::Initialize returns GENERAL_ERROR
    EXPECT_CALL(mockTimeoutServer, GetNew(_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(timeOut), Return(StdReturnType::GENERAL_ERROR)));

    // method to be tested
    ASSERT_EQ(StdReturnType::FATAL_ERROR, appInstanceController.StartCheckingForUnexpectedTermination(appInstId));
}

TEST_F(APL_APW_FGM_CT, InvalidId)
{
    // report called each time error is raised
    EXPECT_CALL(mockCriticalError, report(_)).Times(AtLeast(1));

    // StartAppInst, StopAppInst and StartCheckingForUnexpectedTermination called with InvalidIds (< 0)
    ASSERT_EQ(StdReturnType::INVALID_ARGUMENTS, appInstanceController.StartAppInst(exm::AppInstId::INVALID, alreadyStartedPtr));
    ASSERT_EQ(StdReturnType::FATAL_ERROR, appInstanceController.StopAppInst(exm::AppInstId::INVALID, alreadyStartedPtr));
    ASSERT_EQ(StdReturnType::INVALID_ARGUMENTS, appInstanceController.StartCheckingForUnexpectedTermination(exm::AppInstId::INVALID));
}

} // namespace testing
} // namespace exm