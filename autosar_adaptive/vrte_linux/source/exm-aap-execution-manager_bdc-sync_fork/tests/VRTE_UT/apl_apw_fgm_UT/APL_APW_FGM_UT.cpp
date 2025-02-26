//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      APL_APW_FGM_UT.cpp
 *  \brief     FGM Test Cases for SetState
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Christopher Schwager
 */

#include "../../../deliverables/inc/bosch/vrte/exm/StateClientResult.hpp"

#include "ExpectationsWrapper.hpp"
#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "apl/ApplicationLauncher.hpp"
#include "apw/ApplicationWorker.hpp"
#include "fgm/FuncGroupManager.hpp"

#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/TimeoutServer.hpp"

#include "mocks/Mock_IAppInstPropertiesAccessor.hpp"
#include "mocks/Mock_IAppInstanceLauncher.hpp"
#include "mocks/Mock_IApplicationError.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IExecutor.hpp"
#include "mocks/Mock_IFuncGroupNotificator.hpp"
#include "mocks/Mock_IFuncGroupStaticDataAccessor.hpp"

#include "TestSettings.hpp"
#include "helper/FunctionGroupStaticData.hpp"
#include "helper/FunctionStateStaticData.hpp"
#include <pthread.h>
#include <vector>

namespace
{
/*! AppInstId with an Id of 1 */
exm::AppInstId appWithId_1 = static_cast<exm::AppInstId>(1);
/*! AppInstId with an Id of 3 */
exm::AppInstId appWithId_3 = static_cast<exm::AppInstId>(3);
/*! AppInstId with an Id of 7 */
exm::AppInstId appWithId_7 = static_cast<exm::AppInstId>(7);
/*! AppInstId with an Id of 9 */
exm::AppInstId appWithId_9 = static_cast<exm::AppInstId>(9);
/*! AppInstId with an Id of 255 */
exm::AppInstId appWithId_255 = static_cast<exm::AppInstId>(255);
/*! FuncGroupId with an Id of 1 */
exm::FuncGroupId groupWithId_1 = static_cast<exm::FuncGroupId>(1);
/*! FuncGroupStateId with an Id of 3 */
exm::FuncGroupStateId stateWithId_3 = static_cast<exm::FuncGroupStateId>(3);
/*! FuncGroupStateId with an Id of 50 */
exm::FuncGroupStateId stateWithId_50 = static_cast<exm::FuncGroupStateId>(50);
}

namespace exm
{
namespace testing
{
using ::testing::DoAll;

/// @class APL_APW_FGM_UT
/// @brief Fixture for APL, FGM, APW unit testing
///
/// @page APL_APW_FGM_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APL_APW_FGM_UT
///      :id: TS_UT_APL_APW_FGM
///      :status: accepted
///      :tests:
///         SC_EXM_APL,
///         SC_EXM_APW,
///         SC_EXM_FGM
///
///      **Test Scope**
///
///          This test is focusing on Application Launcher, Application Worker and Functional Group Manager.
///
///      **Test Design**
///
///          Google test with mocked interfaces for APL_APW_FGM_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: APL_APW_FGM_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class APL_APW_FGM_UT : public ::testing::Test
{
public:
    static constexpr uint32_t TIMEOUT_POLL = 100;

    /*! \brief FGM Set State Test Constructor
     *
     */
    APL_APW_FGM_UT()
        : staticDataAccessor(), funcGroupNotificator(), timeoutServer(TIMEOUT_POLL), applicationLauncher(appInstancePropertiesAccessor, executor, aplCriticalErrorReporter, aplAppErrorReporter, timeoutServer), appWorker(applicationLauncher, apwCriticalErrorReporter), fgm(staticDataAccessor, appWorker, fgmErrorReporter)
    {
    }

    /*! \brief FGM Set State Test Destructor
     *
     */
    virtual ~APL_APW_FGM_UT()
    {
        // intentionally left blank
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        // first start up the apw
        {
            StdReturnType rv = StdReturnType::OK;
            int ret = pipe(fd);
            ASSERT_EQ(ret, 0);

            local_pipe.read_fd = fd[0];
            local_pipe.write_fd = fd[1];

            rv = appWorker.Start(local_pipe);
            ASSERT_EQ(rv, StdReturnType::OK);

            rv = timeoutServer.Start();
            ASSERT_EQ(rv, StdReturnType::OK);
        }

        // clear member variables
        fgStaticDataList.clear();

        // We are only testing apl good cases here. No error reporting from this side here.
        EXPECT_CALL(apwCriticalErrorReporter, report(::testing::_)).Times(0);
        EXPECT_CALL(aplCriticalErrorReporter, report(::testing::_)).Times(0);
        EXPECT_CALL(aplAppErrorReporter, report(::testing::_, ::testing::_, ::testing::_)).Times(0);

        // executor calls are always successful
        ON_CALL(executor, spawn(::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(StdReturnType::OK));
        ON_CALL(executor, terminate(::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(StdReturnType::OK));
        ON_CALL(executor, terminateForced(::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(StdReturnType::OK));

        // App have no dependencies and are reporting.
        ApplicationInfoA.isOneShot = false;
        ApplicationInfoA.isReporting = true;
        ApplicationInfoA.start_timeout = 10000;
        ApplicationInfoA.stop_timeout = 10000;

        ON_CALL(appInstancePropertiesAccessor, GetAppInfo(::testing::_, ::testing::_))
            .WillByDefault(::testing::DoAll(
                ::testing::SetArgReferee<1>(ApplicationInfoA),
                ::testing::Return(StdReturnType::OK)));

        ON_CALL(appInstancePropertiesAccessor, GetAppDependencies(::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(StdReturnType::OK));
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     */
    virtual void TearDown()
    {
        StdReturnType rv = StdReturnType::OK;

        rv = appWorker.Cancel();
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = appWorker.Join();
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = timeoutServer.cancel();
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = timeoutServer.Join();
        ASSERT_EQ(rv, StdReturnType::OK);

        close(fd[0]);
        close(fd[1]);
    }

    /*! \brief Setup SCL mock to expect the start of an AppInstId
     *
     *  \param[in]      appInstId       Application Instance Id
     *
     *  \return void
     */
    void ExpectStartOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(executor, spawn(appInstId, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::DoAll(
                ::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall),
                ::testing::Return(StdReturnType::OK)));
        expectationWaiter.IncrementExpectationsBy(1);
    }

    /*! \brief Setup SCL mock to not expect the start of an AppInstId
     *
     *  \param[in]      appInstId       Application Instance Id
     *
     *  \return void
     */
    void ExpectNoStartOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(executor, spawn(appInstId, ::testing::_))
            .Times(0);
    }

    /*! \brief Setup SCL mock to expect the stop of an AppInstId
     *
     *  \param[in]      appInstId       Application Instance Id
     *
     *  \return void
     */
    void ExpectStopOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(executor, terminate(appInstId, ::testing::Eq(true)))
            .Times(1)
            .WillOnce(::testing::Return(StdReturnType::OK));
    }

    /*! \brief Setup SCL mock to not expect the start of an AppInstId
     *
     *  \param[in]      appInstId       Application Instance Id
     *
     *  \return void
     */
    void ExpectNoStopOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(executor, terminate(appInstId, ::testing::Eq(true)))
            .Times(0);
    }

    /*! \brief Setup FGC mock to expect a state change
     *
     *  \return void
     */
    void ExpectFuncGroupStateChanged(const FuncGroupId& group, const FuncGroupStateId& state, ::bosch::vrte::exm::StateClientResult& cause)
    {
        EXPECT_CALL(funcGroupNotificator, FuncGroupStateChanged(group, state, cause))
            .Times(1)
            .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));

        expectationWaiter.IncrementExpectationsBy(1);
    }

    /*! \brief Setup FGC mock to expect a state change
     *
     *  \return void
     */
    void ExpectFuncGroupStateChanged(const FuncGroupId& group, const FuncGroupStateId& state)
    {
        EXPECT_CALL(funcGroupNotificator, FuncGroupStateChanged(group, state))
            .Times(1)
            .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));

        expectationWaiter.IncrementExpectationsBy(1);
    }

    /*! \brief Setup FGC mock to expect no state changes
     *
     *  \return void
     */
    void ExpectNoFuncGroupStateChanges()
    {
        EXPECT_CALL(funcGroupNotificator, FuncGroupStateChanged(::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup SCL mock to expect no start of AppInstIds at all
     *
     *  \return void
     */
    void ExpectNoStopOfAppInstId()
    {
        EXPECT_CALL(executor, terminate(::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup SCL mock to expect no stop of AppInstIds at all
     *
     *  \return void
     */
    void ExpectNoStartOfAppInstId()
    {
        EXPECT_CALL(executor, spawn(::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup SCL mock to expect no call to it at all
     *
     *  \return void
     */
    void ExpectNoCallToSCL()
    {
        ExpectNoStartOfAppInstId();
        ExpectNoStopOfAppInstId();
    }

    /*! \brief Setup ErrorReporter mock to expect one call.
     *
     *  \return void
     */
    void ExpectFatalError()
    {
        EXPECT_CALL(fgmErrorReporter, report(::testing::_)).Times(1);
    }

    /*! \brief Setup ErrorReporter mock to expect no call.
     *
     *  \return void
     */
    void ExpectNoFatalError()
    {
        EXPECT_CALL(fgmErrorReporter, report(::testing::_)).Times(0);
    }

    /*! \brief Verify and clear all mock expectations
     *
     *  \return void
     */
    void VerifyAndClearAllExpectations()
    {
        expectationWaiter.StartWaiting(60000);

        ::testing::Mock::VerifyAndClearExpectations(&staticDataAccessor);
        ::testing::Mock::VerifyAndClearExpectations(&funcGroupNotificator);
        ::testing::Mock::VerifyAndClearExpectations(&fgmErrorReporter);
        ::testing::Mock::VerifyAndClearExpectations(&executor);
        ::testing::Mock::VerifyAndClearExpectations(&apwCriticalErrorReporter);
        ::testing::Mock::VerifyAndClearExpectations(&aplCriticalErrorReporter);
        ::testing::Mock::VerifyAndClearExpectations(&aplAppErrorReporter);
        ::testing::Mock::VerifyAndClearExpectations(&appInstancePropertiesAccessor);
    }

    /*! \brief Setup MFE mock using the fgStaticDataList
     *
     *  \return void
     */
    void SetupFgMock()
    {
        uint32_t i;

        // All calls to the mock shall fail if they are not configured
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));

        for (auto& fgStaticData : fgStaticDataList)
        {
            SetupFunctionGroupOffState(fgStaticData.GetFuncGroupId());

            for (i = 0u; i < fgStaticData.GetNumberOfStates(); i++)
            {
                SetupListOfAppIds(fgStaticData.GetFuncGroupId(), fgStaticData.GetStateIdByIndex(i), fgStaticData.GetAppInstIdsByIndex(i), fgStaticData.GetNumberOfAppInstIdsByIndex(i));
            }

            fgStaticData.FillupAppToGroupList(fglist);
        }

        for (auto& listEntry : fglist)
        {
            SetupListOfFuncGroupIds(listEntry.first, listEntry.second);
        }
    }

    /*! \brief EXE Interface Mock */
    ::testing::NiceMock<Mock_IExecutor> executor;

    /*! \brief REP Interface Mock */
    ::testing::NiceMock<Mock_ICriticalError> fgmErrorReporter;
    ::testing::NiceMock<Mock_ICriticalError> apwCriticalErrorReporter;
    ::testing::NiceMock<Mock_ICriticalError> aplCriticalErrorReporter;
    ::testing::NiceMock<Mock_IApplicationError> aplAppErrorReporter;

    /*! \brief MFE Interface Mock */
    ::testing::NiceMock<Mock_IFuncGroupStaticDataAccessor> staticDataAccessor;
    ::testing::NiceMock<Mock_IAppInstPropertiesAccessor> appInstancePropertiesAccessor;

    /*! \brief FGC Interface Mock */
    ::testing::NiceMock<Mock_IFuncGroupNotificator> funcGroupNotificator;

    /*! \brief Component Under Test */
    utils::TimeoutServer<EXMD_MAXTIMEOUTS> timeoutServer; //template parameter MAX_TIMEOUTS value

    apl::ApplicationLauncher applicationLauncher;
    apw::ApplicationWorker appWorker;
    FuncGroupManager fgm;

    ExpectationsWrapper expectationWaiter;
    utils::ApplicationInfo ApplicationInfoA;
    uint32_t nOfDependencies;
    utils::Pipe local_pipe;
    int fd[2];
    siginfo_t siginfo;

    /*! \brief List for Function Group Static Data setup of the MFE Mocks */
    std::vector<FunctionGroupStaticData> fgStaticDataList;

private:
    /*! \brief Setup of the FunctionGroupState OFF
     *
     *  \param[in]      group           Id of the FuncGroup
     *
     *  \return void
     */
    void SetupFunctionGroupOffState(const FuncGroupId& group)
    {
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(group, FuncGroupStateId::OFF, ::testing::_, ::testing::NotNull(), ::testing::_)).WillByDefault(::testing::DoAll(::testing::SetArgPointee<3>(0), ::testing::Return(StdReturnType::OK)));
    }

    /*! \brief Setup the AppInstIds of a particular FuncGroupState
     *
     *  \param[in]     group                   Id of the FuncGroup
     *  \param[in]     state                   Id of the FuncGroupState
     *  \param[in]     activeAppInstIds        Pointer to a list of AppInstIds
     *  \param[in]     noOfActiveAppInstIds    Number of AppInstIds in activeAppInstIds
     *
     *  \return void
     */
    void SetupListOfAppIds(const FuncGroupId& group, const FuncGroupStateId& state, const AppInstId* const activeAppInstIds, const uint32_t noOfActiveAppInstIds)
    {
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(group, state, ::testing::NotNull(), ::testing::NotNull(), ::testing::Ge(noOfActiveAppInstIds))).WillByDefault(::testing::DoAll(::testing::SetArrayArgument<2>(activeAppInstIds, activeAppInstIds + noOfActiveAppInstIds), ::testing::SetArgPointee<3>(noOfActiveAppInstIds), ::testing::Return(StdReturnType::OK)));
    }

    /*! \brief Setup the list of FuncGroupIds associated with a AppInstId
     *
     *  \param[in]     appInstId           Id of the AppInstId
     *  \param[in]     funcGroupIdList     Vector of FuncGroupIds
     *
     *  \return void
     */
    void SetupListOfFuncGroupIds(const AppInstId& appInstId, std::vector<FuncGroupId>& fgIdlist)
    {
        FuncGroupIds fgIds;
        for (auto& fgId : fgIdlist)
        {
            ASSERT_OK(fgIds.try_push_back(fgId));
        }
        ON_CALL(staticDataAccessor, GetListOfFuncGroupIdsByAppId(appInstId, ::testing::_)).WillByDefault(DoAll(::testing::SetArgReferee<1>(fgIds), ::testing::Return(StdReturnType::OK)));
    }

    /*! \brief Associated list of AppInstIds and FuncGroupIds */
    std::vector<std::pair<AppInstId, std::vector<FuncGroupId>>> fglist;
};

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Do nothing**
///
/// @endverbatim
/// @}
TEST_F(APL_APW_FGM_UT, DoNothing)
{
    // do nothing, only startup and then shutdown
}

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from off to another state**
///
/// @endverbatim
/// @}
TEST_F(APL_APW_FGM_UT, OffToAnotherState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Step 1 - Set State

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Step 2 - Notify FGM about application instance status changes

    applicationLauncher.running(appWithId_1);
    applicationLauncher.running(appWithId_3);
    VerifyAndClearAllExpectations();

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    applicationLauncher.running(appWithId_7);
    VerifyAndClearAllExpectations();
}

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from any to off state**
///
/// @endverbatim
/// @}
TEST_F(APL_APW_FGM_UT, AnyToOffState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state
    {
        ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
        ExpectStartOfAppInstId(appWithId_1);
        ExpectStartOfAppInstId(appWithId_3);
        ExpectStartOfAppInstId(appWithId_7);
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        applicationLauncher.running(appWithId_1);
        applicationLauncher.running(appWithId_3);
        applicationLauncher.running(appWithId_7);

        VerifyAndClearAllExpectations();
    }

    // Step 1 - Set State to off
    {
        ExpectStopOfAppInstId(appWithId_1);
        ExpectStopOfAppInstId(appWithId_3);
        ExpectStopOfAppInstId(appWithId_7);
        ExpectNoFuncGroupStateChanges();
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, FuncGroupStateId::OFF, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        applicationLauncher.terminating(appWithId_1);
        applicationLauncher.terminating(appWithId_3);
        applicationLauncher.terminated(appWithId_1, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);
        applicationLauncher.terminated(appWithId_3, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();

        ExpectFuncGroupStateChanged(groupWithId_1, FuncGroupStateId::OFF);
        applicationLauncher.terminating(appWithId_7);

        // We want to verify that a function group state transition is successful, even if one of the applications crashes during termination
        applicationLauncher.terminated(appWithId_7, apl::IProcess::AppTermState::TERM_FAILURE, nullptr);
        VerifyAndClearAllExpectations();
    }
}

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from any to another state without need to change the AppInstIds**
///
/// @endverbatim
/// @}

TEST_F(APL_APW_FGM_UT, AnyToOtherStateApplicationSetDoesNotChange)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_1, appWithId_3, appWithId_7 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3, fsStatic_stateWithId_50 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state
    {
        ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
        ExpectStartOfAppInstId(appWithId_1);
        ExpectStartOfAppInstId(appWithId_3);
        ExpectStartOfAppInstId(appWithId_7);
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        applicationLauncher.running(appWithId_1);
        applicationLauncher.running(appWithId_3);
        applicationLauncher.running(appWithId_7);

        VerifyAndClearAllExpectations();
    }

    // Step 1 - Switch to another state
    {
        ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_50);
        ExpectNoCallToSCL();
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);
        VerifyAndClearAllExpectations();
    }
}

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from any to another state with need to start additional AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(APL_APW_FGM_UT, AnyToOtherStateSomeAdditionalAppStarted)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_1, appWithId_3, appWithId_7, appWithId_255 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3, fsStatic_stateWithId_50 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state
    {
        ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
        ExpectStartOfAppInstId(appWithId_1);
        ExpectStartOfAppInstId(appWithId_3);
        ExpectStartOfAppInstId(appWithId_7);
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        applicationLauncher.running(appWithId_1);
        applicationLauncher.running(appWithId_3);
        applicationLauncher.running(appWithId_7);

        VerifyAndClearAllExpectations();
    }

    // Step 1 - Switch to another state
    {
        ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_50);
        ExpectStartOfAppInstId(appWithId_255);
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        applicationLauncher.running(appWithId_255);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from InTransition to another state without need to change the AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(APL_APW_FGM_UT, SetNewStateDuringTransitionWithoutNeedToChangeAppSet)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_1, appWithId_3, appWithId_7 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3, fsStatic_stateWithId_50 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into "in transition"
    {
        ExpectStartOfAppInstId(appWithId_1);
        ExpectStartOfAppInstId(appWithId_3);
        ExpectStartOfAppInstId(appWithId_7);
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // Step 1 - Switch to another state
    {
        ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::CANCELLED;

        ExpectFuncGroupStateChanged(groupWithId_1, FuncGroupStateId::CANCELED, cause);
        ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_50);
        ExpectNoCallToSCL();
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        applicationLauncher.running(appWithId_1);
        applicationLauncher.running(appWithId_3);
        applicationLauncher.running(appWithId_7);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from InTransition to same state**
///
/// @endverbatim
/// @}
TEST_F(APL_APW_FGM_UT, SetSameStateDuringTransition)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into transition
    {
        ExpectStartOfAppInstId(appWithId_1);
        ExpectStartOfAppInstId(appWithId_3);
        ExpectStartOfAppInstId(appWithId_7);
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        applicationLauncher.running(appWithId_1);
        applicationLauncher.running(appWithId_3);

        VerifyAndClearAllExpectations();
    }

    // Step 1 - Switch to same state
    {
        ExpectNoCallToSCL();
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
        ASSERT_NE(rv, StdReturnType::OK);

        applicationLauncher.running(appWithId_7);

        VerifyAndClearAllExpectations();
    }
}

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState No transition while already in state**
///
/// @endverbatim
/// @}
TEST_F(APL_APW_FGM_UT, SetSameState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into the state
    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    applicationLauncher.running(appWithId_1);
    applicationLauncher.running(appWithId_3);
    applicationLauncher.running(appWithId_7);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to same state
    ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::ALREADY_IN_STATE;

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3, cause);
    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();
}

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Correct order of starting and stopping**
///
/// @endverbatim
/// @}
TEST_F(APL_APW_FGM_UT, AppsNotStartedBeforeAllStopped)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_1, appWithId_3, appWithId_9 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3, fsStatic_stateWithId_50 });

    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    applicationLauncher.running(appWithId_1);
    applicationLauncher.running(appWithId_3);
    applicationLauncher.running(appWithId_7);

    VerifyAndClearAllExpectations();

    // Step 1 - Change the state and expect that the apps are first stopped

    ExpectNoStartOfAppInstId();
    ExpectStopOfAppInstId(appWithId_7);
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 2 - Notify the status change and expect the start

    ExpectNoStopOfAppInstId();
    ExpectStartOfAppInstId(appWithId_9);
    ExpectNoFuncGroupStateChanges();

    applicationLauncher.terminating(appWithId_7);
    applicationLauncher.terminated(appWithId_7, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

    VerifyAndClearAllExpectations();

    // Step 3 - Finalize state change

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_50);

    applicationLauncher.running(appWithId_9);

    VerifyAndClearAllExpectations();
}

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from InTransition to another state with need to change the AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(APL_APW_FGM_UT, SetNewStateDuringTransitionWithNeedToChangeAppSet)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, { appWithId_1, appWithId_3, appWithId_9 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3, fsStatic_stateWithId_50 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into transition
    {
        ExpectStartOfAppInstId(appWithId_1);
        ExpectStartOfAppInstId(appWithId_3);
        ExpectStartOfAppInstId(appWithId_7);
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // Step 1 - Switch to another state
    {
        ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::CANCELLED;

        ExpectFuncGroupStateChanged(groupWithId_1, FuncGroupStateId::CANCELED, cause);
        ExpectStopOfAppInstId(appWithId_7);
        ExpectStartOfAppInstId(appWithId_9);
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        applicationLauncher.terminating(appWithId_7);
        applicationLauncher.terminated(appWithId_7, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);

        VerifyAndClearAllExpectations();
    }

    // Step 2 - Switch to another state
    {
        ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_50);
        ExpectNoFatalError();

        applicationLauncher.running(appWithId_1);
        applicationLauncher.running(appWithId_3);
        applicationLauncher.running(appWithId_9);

        VerifyAndClearAllExpectations();
    }
}

#if 0
// Todo: plan testing?

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Boundary test for supported appInstIds per FuncGroupState**
///
/// @endverbatim
/// @}
TEST_F(APL_APW_FGM_UT, BoundarySupportedAppInstIdsPerFuncGroupState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    uint32_t i;
    std::vector<AppInstId> appIds_valid;
    std::vector<AppInstId> appIds_invalid_noOfAppsInState;
    uint32_t noOfSupportedAppInstIdsPerFuncGroup = 100u;

    // Mock Setup
    for (i = 0u; i < noOfSupportedAppInstIdsPerFuncGroup; i++)
    {
        appIds_valid.push_back(static_cast<AppInstId>(i + 1));
    }
    appIds_invalid_noOfAppsInState = appIds_valid;
    appIds_invalid_noOfAppsInState.push_back(static_cast<AppInstId>(i + 1));

    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, appIds_valid);
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50,
            appIds_invalid_noOfAppsInState);
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1,
    { fsStatic_stateWithId_3, fsStatic_stateWithId_50, });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Step 1 - Set State

    for (i = 0u; i < noOfSupportedAppInstIdsPerFuncGroup; i++)
    {
        ExpectStartOfAppInstId(static_cast<AppInstId>(i + 1));
    }
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 2 - Notify FGM about application instance status changes
    ExpectNoFuncGroupStateChanges();

    for (i = 0u; i < noOfSupportedAppInstIdsPerFuncGroup - 1; i++)
    {
        rv = appInstanceNotificator->AppInstStatusChanged(
                static_cast<AppInstId>(i + 1), AppInstStatus::RUNNING);
        ASSERT_EQ(rv, StdReturnType::OK);
    }
    VerifyAndClearAllExpectations();

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    rv = appInstanceNotificator->AppInstStatusChanged(static_cast<AppInstId>(i + 1),
            AppInstStatus::RUNNING);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Step 3 - Change to a state with too many applications per func group
    ExpectNoFuncGroupStateChanges();
    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();
}

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Boundary test for supported appInstIds per FuncGroup**
///
/// @endverbatim
/// @}
TEST_F(APL_APW_FGM_UT, BoundarySupportedAppInstIdsPerFuncGroup)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    uint32_t i;
    std::vector<AppInstId> appIds_valid;
    std::vector<AppInstId> appIds_invalid_noOfDifferentAppsPerFuncGroup;
    uint32_t noOfSupportedAppInstIdsPerFuncGroup = 100u;

    // Mock Setup

    for (i = 0u; i < noOfSupportedAppInstIdsPerFuncGroup; i++)
    {
        appIds_valid.push_back(static_cast<AppInstId>(i + 1));
    }
    appIds_invalid_noOfDifferentAppsPerFuncGroup.push_back(
            static_cast<AppInstId>(i + 1));

    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, appIds_valid);
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50,
            appIds_invalid_noOfDifferentAppsPerFuncGroup);
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1,
    { fsStatic_stateWithId_3, fsStatic_stateWithId_50 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Step 1 - Set State

    for (i = 0u; i < noOfSupportedAppInstIdsPerFuncGroup; i++)
    {
        ExpectStartOfAppInstId(static_cast<AppInstId>(i + 1));
    }
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 2 - Notify FGM about application instance status changes
    ExpectNoFuncGroupStateChanges();

    for (i = 0u; i < noOfSupportedAppInstIdsPerFuncGroup - 1; i++)
    {
        rv = appInstanceNotificator->AppInstStatusChanged(
                static_cast<AppInstId>(i + 1), AppInstStatus::RUNNING);
        ASSERT_EQ(rv, StdReturnType::OK);
    }
    VerifyAndClearAllExpectations();

    ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
    rv = appInstanceNotificator->AppInstStatusChanged(static_cast<AppInstId>(i + 1),
            AppInstStatus::RUNNING);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Step 3 - Change to a state which introduces more different appInstIds then supported per FuncGroup
    ExpectNoFuncGroupStateChanges();
    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();
}

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Boundary test for supported FuncGroups**
///
/// @endverbatim
/// @}
TEST_F(APL_APW_FGM_UT, BoundarySupportedFuncGroups)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    uint32_t i;
    uint32_t noOfSupportedFuncGroups = 20u;

    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3,
    { appWithId_1 });

    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50,
    { appWithId_3 });

    // Mock Setup
    for (i = 0u; i < noOfSupportedFuncGroups; i++)
    {
        FunctionGroupStaticData fgStatic_groupWithId(
                static_cast<FuncGroupId>(i + 1),
                { fsStatic_stateWithId_3 });
        fgStaticDataList.push_back(fgStatic_groupWithId);
    }
    FunctionGroupStaticData fgStatic_groupWithId_TooMuch(
            static_cast<FuncGroupId>(i + 1),
            { fsStatic_stateWithId_50 });
    fgStaticDataList.push_back(fgStatic_groupWithId_TooMuch);
    SetupFgMock();

    // Step 1 - Bring maximum supported number of funcGroups into a state
    ExpectStartOfAppInstId(appWithId_1);
    ExpectFuncGroupStateChanged(static_cast<FuncGroupId>(1), stateWithId_3);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    rv =appInstanceNotificator->AppInstStatusChanged(appWithId_1,
            AppInstStatus::RUNNING);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    for (i = 1u; i < noOfSupportedFuncGroups; i++)
    {
        ExpectFuncGroupStateChanged(static_cast<FuncGroupId>(i + 1),
                stateWithId_3);
        rv = fgm.SetState(static_cast<FuncGroupId>(i + 1), stateWithId_3,
                funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);
        VerifyAndClearAllExpectations();
    }

    // Step 2 - Try to set the state of an additional funcGroup
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(static_cast<FuncGroupId>(i + 1), stateWithId_50,
            funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);
    VerifyAndClearAllExpectations();
}
#endif

/// @page APL_APW_FGM_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from off to another state fails**
///
/// @endverbatim
/// @}
TEST_F(APL_APW_FGM_UT, SetStateFailsErrorFromAPL)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Set State
    {
        ExpectStartOfAppInstId(appWithId_1);
        ExpectStartOfAppInstId(appWithId_3);
        ExpectStartOfAppInstId(appWithId_7);
        ExpectNoFuncGroupStateChanges();
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        VerifyAndClearAllExpectations();
    }

    // Step 1 - Notify FGM about application instance status changes to error
    {
        ExpectNoFuncGroupStateChanges();

        applicationLauncher.running(appWithId_1);

        VerifyAndClearAllExpectations();
    }

    {
        ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::STARTING_PROCESS_FAILED;
        ExpectFuncGroupStateChanged(groupWithId_1, FuncGroupStateId::ERROR, cause);

        applicationLauncher.terminated(appWithId_3, apl::IProcess::AppTermState::TERM_FAILURE, &siginfo);

        VerifyAndClearAllExpectations();
    }

    // Step 2 - Recover from the error state by retry
    {
        ExpectStartOfAppInstId(appWithId_3);
        ExpectNoFuncGroupStateChanges();
        ExpectNoFatalError();

        rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);

        applicationLauncher.running(appWithId_3);

        VerifyAndClearAllExpectations();

        ExpectFuncGroupStateChanged(groupWithId_1, stateWithId_3);
        applicationLauncher.running(appWithId_7);

        VerifyAndClearAllExpectations();
    }
}

}
}
