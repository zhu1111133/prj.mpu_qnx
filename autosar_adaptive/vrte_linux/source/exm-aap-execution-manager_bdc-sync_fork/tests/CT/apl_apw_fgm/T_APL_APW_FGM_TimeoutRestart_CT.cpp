//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================


/*! \file      T_APL_APW_FGM_TimeoutRestart.cpp
 *  \brief     FGM Test Cases for the restart attempts
 *  \copyright DENSO Corporation 2022
 *  \author    Streanga Sarmis-Stefan
 */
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
/*! \class    T_APL_APW_FGM_TimeoutRestarts
 *  \brief    Fixture for FGM Application Startup Timeout Reaction component testing
 */

/// @brief Fixture for FGM SetState component testing
/// 
/// @page APL_APW_FGM_CompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Fixture for FGM SetState component testing
///      :id: TS_COMPONENT_APL_APW_FGM_TimeoutRestart
///      :status: accepted
///      :tests: 
///         SC_EXM_APL,
///         SC_EXM_APW,
///         SC_EXM_FGM
/// 
///      **Test Scope**
/// 
///          This component test is focusing on Application Launcher, Application Worker and Functional Group Manager component.
///          For the purpose of testing the restart behavious.
/// 
///      **Test Design**
///         
///          The following software components are used without modifications: 
///             - Error Reporter
///             - Utilities
/// 
///      **Test cases**
/// 
///      .. doxygenpage:: APL_APW_FGM_TestCase
///         :project: exm_aap_execution_manager
/// 
/// @endverbatim
/// @}
class T_APL_APW_FGM_TimeoutRestart : public ::testing::Test
{
public:
    static constexpr uint32_t TIMEOUT_POLL = 100;

    /*! \brief FGM Set State Test Constructor
     *
     */
    T_APL_APW_FGM_TimeoutRestart()
        : staticDataAccessor(), funcGroupNotificator(), timeoutServer(TIMEOUT_POLL), applicationLauncher(appInstancePropertiesAccessor, executor, aplCriticalErrorReporter, aplAppErrorReporter, timeoutServer), appWorker(applicationLauncher, apwCriticalErrorReporter), fgm(staticDataAccessor, appWorker, fgmErrorReporter)
    {
    }

    /*! \brief FGM Set State Test Destructor
     *
     */
    virtual ~T_APL_APW_FGM_TimeoutRestart()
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
        ApplicationInfoA.numberOfRestartAttempts = 2;

        ON_CALL(appInstancePropertiesAccessor, GetAppInfo(::testing::_, ::testing::_))
            .WillByDefault(DoAll(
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
    void ExpectStartOfAppInstId(const AppInstId& appInstId, int numberOfTimes)
    {
        EXPECT_CALL(executor, spawn(appInstId, ::testing::_))
            .Times(numberOfTimes)
            .WillRepeatedly(DoAll(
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
    void ExpectStopOfAppInstId(const AppInstId& appInstId, int numberOfTimes)
    {
        EXPECT_CALL(executor, terminate(appInstId, ::testing::Eq(true)))
            .Times(numberOfTimes)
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
    void SetupFgMock(int numberOfRestartAttempts)
    {
        uint32_t i;

        // All calls to the mock shall fail if they are not configured
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));
        ON_CALL(staticDataAccessor, GetNumberOfRestartAttempts(::testing::_, ::testing::_))
            .WillByDefault(::testing::DoAll(
                ::testing::SetArgReferee<1>(numberOfRestartAttempts),
                ::testing::Return(StdReturnType::OK)));

        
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

    // ::testing::NiceMock<Mock_IAppInstanceLauncherNotificator> appInstanceNotificator;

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
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(group, FuncGroupStateId::OFF, ::testing::_, ::testing::NotNull(), ::testing::_)).WillByDefault(DoAll(::testing::SetArgPointee<3>(0), ::testing::Return(StdReturnType::OK)));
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
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(group, state, ::testing::NotNull(), ::testing::NotNull(), ::testing::Ge(noOfActiveAppInstIds))).WillByDefault(DoAll(::testing::SetArrayArgument<2>(activeAppInstIds, activeAppInstIds + noOfActiveAppInstIds), ::testing::SetArgPointee<3>(noOfActiveAppInstIds), ::testing::Return(StdReturnType::OK)));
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

/// @page APL_APW_FGM_TestCase
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for restart based on timeout**
///                                                                                                           
/// @endverbatim
/// @}
TEST_F(T_APL_APW_FGM_TimeoutRestart, TimeoutRestartRespond)
{
    utils::ApplicationInfo applicationInfo;
    applicationInfo.isOneShot = false;
    applicationInfo.isReporting = true;
    applicationInfo.start_timeout = 0;
    applicationInfo.stop_timeout = 10000;
    applicationInfo.numberOfRestartAttempts = 3;

    ON_CALL(appInstancePropertiesAccessor, GetAppInfo(::testing::_, ::testing::_))
        .WillByDefault(DoAll(
            ::testing::SetArgReferee<1>(applicationInfo),
            ::testing::Return(StdReturnType::OK)));


    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1 });

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
    fgStaticDataList.push_back(fgStatic_groupWithId_1);

    ExpectStartOfAppInstId(appWithId_1, 3);
    ExpectStopOfAppInstId(appWithId_1, 2);

    SetupFgMock(3);

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);
    
    for(int i = 0; i < 2; ++i){
        sleep(5);
        applicationLauncher.terminating(appWithId_1);
        applicationLauncher.terminated(appWithId_1, apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);
    }
}

}
}
