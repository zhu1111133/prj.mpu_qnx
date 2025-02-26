//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      T_FuncGroups_FGM.cpp
/// @brief     Declaration/Definition of T_FuncGroups_FGM
/// @author    baetz
//=============================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include <errno.h>
#include <limits.h>
#include <map>
#include <pthread.h>
#include <string.h>
#include <time.h>
#include <vector>

#include "log/Debug.hpp"
#include "utils/EnVariables.hpp"

#include "fgctrl/FuncGroupController.hpp"
#include "fgm/FuncGroupManager.hpp"

#include "helper/FunctionGroupStaticData.hpp"
#include "helper/FunctionStateStaticData.hpp"

#include "ExpectationsWrapper.hpp"
#include "gmock_extra_action.hpp"
#include "mocks/Mock_IAppInstanceWorker.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IFuncGroupNotificator.hpp"
#include "mocks/Mock_IFuncGroupStaticDataAccessor.hpp"
#include "mocks/Mock_IFuncGroupUniqueIdTranslator.hpp"
#include "mocks/Mock_ISpecialStateTransitionCheck.hpp"
#include "mocks/Mock_IAppInstPropertiesAccessor.hpp"

#include "MFE_Data.hpp"

namespace exm
{

namespace testing
{

/// @brief ExM(FGM) side test class to test StateClient (FGClient) and FGController/FGManager interaction in dedicated processes.
///
/// Sets up a test configuration for ExM Function Groups and waits for certain set state requests.
/// Interacts with FuncGroups_StateClientSide, which must run as a child process of the one this class is executed in.
class FuncGroups_FGMSide : public ::testing::Test
{
public:
    FuncGroups_FGMSide()
        : controller(fgm, translator, itranscheck, errorReporter, processAccessor), fgm(staticDataAccessor, appInstanceLauncher, errorReporter), appInstanceNotificator(nullptr)
    {
        // All calls to the mock shall fail if they are not configured
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));
        ON_CALL(appInstanceLauncher, StartAppInst(::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));

        ON_CALL(itranscheck, CheckTransition(::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(msm::SpecialAction::NOTHING_SPECIAL));
        group1_Name.TrySetStr(GROUP1_NAME);
        group213_Name.TrySetStr(GROUP213_NAME);
        fgstate3_Name.TrySetStr(state3_Name);
        fgstate50_Name.TrySetStr(state50_Name);
    }

    void SetUp()
    {
        int rv = SetUpPipes();
        ASSERT_GE(rv, 0);
        //Set pipes on exm side
        int fdList[2];
        fdList[0] = fds_2[0];
        fdList[1] = fds_1[1];
        int pipefd[2];
        rv = pipe(pipefd);
        ASSERT_EQ(rv, 0);
        internalPipe.read_fd = pipefd[0];
        internalPipe.write_fd = pipefd[1];
        //Initialize component under test, single client only.
        StdReturnType result = controller.StartWaitingForRequests(fdList, 1, internalPipe);
        ASSERT_EQ(result, StdReturnType::OK);

        pid_t cpid = fork();
        if (cpid == -1)
        {
            FAIL() << "Fork failed.";
            return;
        }
        if (cpid == 0)
        {
            sleep(1);
            //Child first waits for data, then reads, then writes.
            rv = execl("./gtest_StateClient", "./gtest_StateClient", nullptr);
            ASSERT_NE(rv, -1);
        }
        else
        {
            //Go on with test.
        }
    }

    /// \brief File descriptor to set up pipe for communication.
    static int fds_1[2];
    /// \brief File descriptor to set up pipe for communication.
    static int fds_2[2];

    int SetUpPipes()
    {
        //Create pipes
        int rv = -1;
        if (fds_1[0] < 0 || fds_1[1] < 0)
        {
            rv = pipe(fds_1);
            if (rv < 0)
            {
                return rv;
            }

            DEBUG_INFO_F("Created pipe: Read/Write: %d / %d", fds_1[0], fds_1[1]);
        }
        if (fds_2[0] < 0 || fds_2[1] < 0)
        {
            rv = pipe(fds_2);
            if (rv < 0)
            {
                return rv;
            }

            DEBUG_INFO_F("Created pipe: Read/Write: %d / %d", fds_2[0], fds_2[1]);
        }
        //Set env vars to read from StateClient
        //Reserve buffer for int string, unint64 is about 10^18, so 20 chars should be sufficient with margin.
        char fdBuffer[20];
        rv = sprintf(fdBuffer, "%d", fds_1[0]);
        if (rv < 0)
        {
            return rv;
        }

        //Set the env var. Overwriting old value should not be necessary.
        rv = setenv(utils::CLIENT_RECEIVE_PIPE_ENV_VAR, fdBuffer, 0);
        if (rv < 0)
        {
            return rv;
        }

        rv = sprintf(fdBuffer, "%d", fds_2[1]);
        if (rv < 0)
        {
            return rv;
        }

        //Set the env var. Overwriting old value should not be necessary.
        rv = setenv(utils::CLIENT_SEND_PIPE_ENV_VAR, fdBuffer, 0);
        return rv;
    }

    void TearDown()
    {
        wait(NULL);
        int rv = close(internalPipe.read_fd);
        EXPECT_EQ(rv, 0);
        rv = close(internalPipe.write_fd);
        EXPECT_EQ(rv, 0);

        controller.Cancel();
        controller.Join();
    }

    FuncGroupController controller; ///< Component under test
    FuncGroupManager fgm;           ///< Component under test

    ::testing::NiceMock<Mock_IFuncGroupUniqueIdTranslator> translator;
    ::testing::NiceMock<Mock_ISpecialStateTransitionCheck> itranscheck;
    Mock_ICriticalError errorReporter;
     ::testing::NiceMock<Mock_IAppInstPropertiesAccessor> processAccessor;
    ::testing::NiceMock<Mock_IFuncGroupStaticDataAccessor> staticDataAccessor;
    Mock_IAppInstanceWorker appInstanceLauncher;
    Mock_IFuncGroupNotificator funcGroupNotificator;

    /// @brief Pointer to instance of AppInstanceLauncherNotificator
    IAppInstanceWorkerNotificator* appInstanceNotificator;
    /// @brief List for Function Group Static Data setup of the MFE Mocks
    std::map<FuncGroupId, FunctionGroupStaticData> fgStaticDataList;

    ExpectationsWrapper applicationLaunchCallWaiter;

    fga::FuncGroupName group1_Name;
    fga::FuncGroupName group213_Name;
    fga::FuncGroupStateName fgstate3_Name;
    fga::FuncGroupStateName fgstate50_Name;

protected:
    utils::Pipe internalPipe; ///< Internal Pipe used within FGCTRL.

    void WaitForApplicationLaunchCalls()
    {
        applicationLaunchCallWaiter.StartWaiting(60000);
    }

    void ExpectNoFatalError()
    {
        EXPECT_CALL(errorReporter, report(::testing::_)).Times(0);
    }

    void ExpectStateTransitionFromOff(FuncGroupId group, FuncGroupStateId stateIdTo)
    {
        auto iter = fgStaticDataList.find(group);
        if (iter == fgStaticDataList.end())
        {
            FAIL() << "ExpectStateTransitionFromOff: FG not configured!";
        }
        auto stateIter = iter->second._stateConfig.find(stateIdTo);
        if (iter == fgStaticDataList.end())
        {
            FAIL() << "ExpectStateTransitionFromOff: FG State not configured!";
        }
        for (auto appId : stateIter->second._appInstIds)
        {
            ExpectStartOfAppInstId(appId);
        }
    }

    void ExpectStateTransitionToOff(FuncGroupId group, FuncGroupStateId stateIdTo)
    {
        auto iter = fgStaticDataList.find(group);
        if (iter == fgStaticDataList.end())
        {
            FAIL() << "ExpectStateTransitionFromOff: FG not configured!";
        }
        auto stateIter = iter->second._stateConfig.find(stateIdTo);
        if (iter == fgStaticDataList.end())
        {
            FAIL() << "ExpectStateTransitionFromOff: FG State not configured!";
        }
        for (auto appId : stateIter->second._appInstIds)
        {
            ExpectStopOfAppInstId(appId);
        }
    }

    /// @brief Setup Launcher mock to expect the start of an AppInstId
    ///
    /// @param[in]      appInstId       Application Instance Id
    void ExpectStartOfAppInstId(const AppInstId appInstId)
    {
        EXPECT_CALL(appInstanceLauncher, StartAppInst(appInstId, ::testing::NotNull())).Times(1).WillOnce(::testing::DoAll(::testing::SaveArg<1>(&appInstanceNotificator), ::testing::InvokeWithoutArgs(&applicationLaunchCallWaiter, &ExpectationsWrapper::SignalOneCall), ::testing::Return(StdReturnType::OK)));
        applicationLaunchCallWaiter.IncrementExpectationsBy(1);
    }

    /// @brief Setup Launcher mock to expect the stop of an AppInstId
    ///
    /// @param[in]      appInstId       Application Instance Id
    void ExpectStopOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(appInstanceLauncher, StopAppInst(appInstId, ::testing::NotNull())).Times(1).WillOnce(::testing::DoAll(::testing::SaveArg<1>(&appInstanceNotificator), ::testing::InvokeWithoutArgs(&applicationLaunchCallWaiter, &ExpectationsWrapper::SignalOneCall), ::testing::Return(StdReturnType::OK)));
        applicationLaunchCallWaiter.IncrementExpectationsBy(1);
    }

    /// @brief Setup MFE mock using the fgStaticDataList
    void SetupFGDataInMFE()
    {
        for (auto& fgStaticData : fgStaticDataList)
        {
            SetupFunctionGroupOffState(fgStaticData.first);

            for (auto iterator : fgStaticData.second._stateConfig)
            {
                FunctionStateStaticData& data = fgStaticDataList.at(
                                                                    fgStaticData.first)
                                                    ._stateConfig.at(iterator.first);
                SetupListOfAppIds(fgStaticData.first, iterator.first, data.GetAppInstIds(), data.GetNumberOfAppInstIds());
            }

            fgStaticData.second.FillupAppToGroupList(fglist);
        }

        for (auto& listEntry : fglist)
        {
            SetupListOfFuncGroupIds(listEntry.first, listEntry.second);
        }
    }

    void BringGroupFromStateToOff(FuncGroupId group, FuncGroupStateId stateIdFrom)
    {
        ExpectStateTransitionToOff(group, stateIdFrom);

        // Step 2 - Notify FGM about application instance status changes
        WaitForApplicationLaunchCalls();
        ASSERT_NE(appInstanceNotificator, nullptr);

        auto fgIt = fgStaticDataList.find(group);
        ASSERT_NE(fgIt, fgStaticDataList.end());
        auto fgStateIt = fgIt->second._stateConfig.find(stateIdFrom);
        ASSERT_NE(fgStateIt, fgIt->second._stateConfig.end());
        //Get applications to launch. Existence of data checked with previous calls.
        FunctionStateStaticData& data = fgStaticDataList.at(group)._stateConfig.at(stateIdFrom);
        for (auto appId : data._appInstIds)
        {
            appInstanceNotificator->AppInstStatusChanged(appId, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
        }
    }

    void BringGroupFromOffToState(FuncGroupId group, FuncGroupStateId stateIdTo)
    {

        ExpectStateTransitionFromOff(group, stateIdTo);

        // Step 2 - Notify FGM about application instance status changes
        WaitForApplicationLaunchCalls();
        ASSERT_NE(appInstanceNotificator, nullptr);
        //Get applications to launch. .at() will throw an exception if group or state does not exist.
        FunctionStateStaticData& data = fgStaticDataList.at(group)._stateConfig.at(stateIdTo);
        for (auto appId : data._appInstIds)
        {
            appInstanceNotificator->AppInstStatusChanged(appId, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
        }
    }

    void SetUpDefaultTranslatorMock()
    {
        //Set up translation for OFF state.
        static const char* offName = "Off";
        fga::FuncGroupStateName stateNameOff;
        stateNameOff.TrySetStr(offName);

        ON_CALL(translator, GetFuncGroup(group1_Id, ::testing::_))
            .WillByDefault(
                ::testing::DoAll(
                    ::testing::SetArgReferee<1>(group1_Name),
                    ::testing::Return(StdReturnType::OK)));

        ON_CALL(translator, GetFuncGroup(group213_Id, ::testing::_))
            .WillByDefault(
                ::testing::DoAll(
                    ::testing::SetArgReferee<1>(group213_Name),
                    ::testing::Return(StdReturnType::OK)));

        ON_CALL(translator, GetFuncGroupState(::testing::_, FuncGroupStateId::OFF, ::testing::_))
            .WillByDefault(
                ::testing::DoAll(
                    ::testing::SetArgReferee<2>(stateNameOff),
                    ::testing::Return(StdReturnType::OK)));
        ON_CALL(translator, GetFuncGroupStateId(::testing::_, ::testing::StrEq(stateNameOff.AsStr()))).WillByDefault(::testing::Return(FuncGroupStateId::OFF));

        ON_CALL(translator, GetFuncGroupId(::testing::StrEq(group1_Name.AsStr()))).WillByDefault(::testing::Return(group1_Id));
        ON_CALL(translator, GetFuncGroupId(::testing::StrEq(group213_Name.AsStr()))).WillByDefault(::testing::Return(group213_Id));
        ON_CALL(translator, GetFuncGroupStateId(::testing::_, ::testing::StrEq(fgstate3_Name.AsStr()))).WillByDefault(::testing::Return(state3_Id));
        ON_CALL(translator, GetFuncGroupStateId(group1_Id, ::testing::StrEq(fgstate50_Name.AsStr()))).WillByDefault(::testing::Return(state50_Id));

        ON_CALL(translator, GetFuncGroupState(::testing::_, state3_Id, ::testing::_))
            .WillByDefault(
                ::testing::DoAll(
                    ::testing::SetArgReferee<2>(fgstate3_Name),
                    ::testing::Return(StdReturnType::OK)));

        ON_CALL(translator, GetFuncGroupState(group1_Id, state50_Id, ::testing::_))
            .WillByDefault(
                ::testing::DoAll(
                    ::testing::SetArgReferee<2>(fgstate50_Name),
                    ::testing::Return(StdReturnType::OK)));
    }

    void DoDefaultMFESetup()
    {
        // Mock Setup
        {
            FunctionStateStaticData fsStatic_stateWithId_3(
                { appWithId_1, appWithId_3, appWithId_7 });
            FunctionStateStaticData fsStatic_stateWithId_50(
                { appWithId_1, appWithId_7, appWithId_9 });
            FunctionGroupStaticData fgStatic_groupWithId_1(group1_Id, { { state3_Id, fsStatic_stateWithId_3 }, { state50_Id, fsStatic_stateWithId_50 } });
            fgStaticDataList.insert(
                { group1_Id, fgStatic_groupWithId_1 });
        }
        {
            FunctionStateStaticData fsStatic_stateWithId_3(
                { appWithId_1, appWithId_255 });
            FunctionGroupStaticData fgStatic_groupWithId_213(group213_Id, { { state3_Id, fsStatic_stateWithId_3 } });
            fgStaticDataList.insert(
                { group213_Id, fgStatic_groupWithId_213 });
        }

        SetupFGDataInMFE();
        SetUpDefaultTranslatorMock();
    }

private:
    /// @brief Setup of the FunctionGroupState OFF
    /// @param[in]      group           Id of the FuncGroup
    void SetupFunctionGroupOffState(const FuncGroupId& group)
    {
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(group, FuncGroupStateId::OFF, ::testing::_, ::testing::NotNull(), ::testing::_)).WillByDefault(::testing::DoAll(::testing::SetArgPointee<3>(0), ::testing::Return(StdReturnType::OK)));
    }

    /// @brief Setup the AppInstIds of a particular FuncGroupState
    ///
    /// @param[in]     group                   Id of the FuncGroup
    /// @param[in]     state                   Id of the FuncGroupState
    /// @param[in]     activeAppInstIds        Pointer to a list of AppInstIds
    /// @param[in]     noOfActiveAppInstIds    Number of AppInstIds in activeAppInstIds
    ///
    /// @return void
    ///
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
        ON_CALL(staticDataAccessor, GetListOfFuncGroupIdsByAppId(appInstId, ::testing::_)).WillByDefault(::testing::DoAll(::testing::SetArgReferee<1>(fgIds), ::testing::Return(StdReturnType::OK)));
    }

    /// @brief Associated list of AppInstIds and FuncGroupIds
    std::vector<std::pair<AppInstId, std::vector<FuncGroupId>>> fglist;
};

int FuncGroups_FGMSide::fds_1[2] = { -1 };
int FuncGroups_FGMSide::fds_2[2] = { -1 };

/// @page State_Client_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic synchronized tests. ExM side is responding to tests defined in FuncGroups_StateClientSide.**
///                                                                                                           
/// @endverbatim
/// @}
/// \test Basic synchronized tests. ExM side is responding to tests defined in FuncGroups_StateClientSide.
TEST_F(FuncGroups_FGMSide, SetStateBasic)
{
    ExpectNoFatalError();
    // Mock Setup
    DoDefaultMFESetup();

    BringGroupFromOffToState(group1_Id, state3_Id); // for TEST_F(FuncGroups_StateClientSide, SetStateBasic)

    BringGroupFromStateToOff(group1_Id, state3_Id); // for TEST_F(FuncGroups_StateClientSide, SetStateBasicOff)

    BringGroupFromOffToState(group1_Id, state3_Id); // for TEST_F(FuncGroups_StateClientSide, SetStateBulkRequest)
}

} // namespace testing

} // namespace exm
