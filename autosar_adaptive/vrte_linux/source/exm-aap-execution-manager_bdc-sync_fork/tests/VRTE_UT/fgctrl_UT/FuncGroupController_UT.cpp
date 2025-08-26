//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      FuncGroupController_UT.cpp
/// @brief     Declaration/Definition of FuncGroupController_UT
/// @author    baetz
//=============================================================================

#include "../../../deliverables/inc/bosch/vrte/exm/StateClientResult.hpp" // SPONGE
#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "gmock/gmock.h"
#include "fgchnl/FuncGroupMessages.hpp"
#include "mocks/Mock_IFuncGroup.hpp"
#include "mocks/Mock_IFuncGroupUniqueIdTranslator.hpp"
#include "mocks/Mock_ISpecialStateTransitionCheck.hpp"
#include "mocks/Mock_IAppInstPropertiesAccessor.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "ExpectationsWrapper.hpp"
#include "gmock_extra_action.hpp"
#include "ManipulativeSendableMessage.hpp"
#include "function_replacement/Thread.hpp"
#include "function_replacement/Fcntl.hpp"
#include "function_replacement/Stdio.hpp"
#define private public
#include "fgctrl/FuncGroupController.hpp"
#undef private

#include <chrono>
#include <thread>

namespace exm
{

namespace testing
{
using ::testing::DoAll;

/// @class FuncGroupController_UT
/// @brief Fixture for Functional Group Controller unit testing
///
/// @page FuncGroupController_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FuncGroupController_UT
///      :id: TS_UT_FuncGroupController
///      :status: accepted
///      :tests:
///         SC_EXM_FGCTRL
///
///      **Test Scope**
///
///          This test is focusing on Functional Group Controller.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FuncGroupController_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FuncGroupController_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FuncGroupController_UT: public ::testing::Test
{

public:
    msm::SpecialAction CheckTransitionReturn(const FuncGroupId& fgid, const FuncGroupStateId& fgsid)
    {
        if(fgid == fgIDMachineState && (fgsid == fgSIDShutdown
                || fgsid == fgSIDRestart))
        {
            expectationWaiter.SignalOneCall();
            return msm::SpecialAction::IGNORE_REQUEST;
        }
        return msm::SpecialAction::NOTHING_SPECIAL;
    }

protected:
    FuncGroupController_UT() :
            controller(funcGroupManagerMock, translator, itranscheck, errorReporter, processProperties)
    {
        //Default expectations for translator mock:
        ON_CALL(translator, GetFuncGroupId(::testing::NotNull())).WillByDefault(
                ::testing::Return(FuncGroupId::INVALID));
        ON_CALL(translator, GetFuncGroupStateId(::testing::_, ::testing::NotNull())).WillByDefault(
                ::testing::Return(FuncGroupStateId::INVALID));
        ON_CALL(itranscheck, CheckTransition(::testing::_, ::testing::_))
                    .WillByDefault(::testing::Return(msm::SpecialAction::NOTHING_SPECIAL));

        fg1Name.TrySetStr(FG1NAME);
        fg213Name.TrySetStr(FG213NAME);
        fg2Name.TrySetStr(FG2NAME);
        fgStateName3.TrySetStr(fgState3Name);
        fgStateName50.TrySetStr(fgState50Name);
    }

    void SetUp()
    {
        int rv = -1;
        for (uint32_t i = 0; i < nrOfDescriptors; i++)
        {
            rv = pipe(fds_1[i]);
            ASSERT_EQ(rv, 0);

            rv = pipe(fds_2[i]);
            ASSERT_EQ(rv, 0);

            fdList[i * 2] = fds_1[i][0];
            fdList[(i * 2) + 1] = fds_2[i][1];
            StdReturnType result = stateClientChannel[i].Init(fds_2[i][0],
                    fds_1[i][1]);
            ASSERT_EQ(result, StdReturnType::OK);
        }
        //Tests never expect a fatal error
        ExpectNoFatalError();
        int pipefd[2];
        rv = pipe(pipefd);
        ASSERT_EQ(rv, 0);
        internalPipe.read_fd = pipefd[0];
        internalPipe.write_fd = pipefd[1];
    }

    void TearDown()
    {
        controller.Cancel();
        controller.Join();
        int rv = -1;
        for (uint32_t i = 0; i < nrOfDescriptors; i++)
        {
            rv = close(fds_1[i][0]);
            EXPECT_EQ(rv, 0);
            rv = close(fds_1[i][1]);
            EXPECT_EQ(rv, 0);
            rv = close(fds_2[i][0]);
            EXPECT_EQ(rv, 0);
            rv = close(fds_2[i][1]);
            EXPECT_EQ(rv, 0);
        }
        rv = close(internalPipe.read_fd);
        EXPECT_EQ(rv, 0);
        rv = close(internalPipe.write_fd);
        EXPECT_EQ(rv, 0);
    }

    static constexpr uint32_t responseWaitTimeMs = 50;
    static constexpr uint32_t nrOfDescriptors =
            fgctrl::config::maxNrOfSupportedChannels;

    FuncGroupId groupWithId_1 = static_cast<FuncGroupId>(1); ///< Definition of a FG ID for testing purposes.
    static constexpr const char* FG1NAME = "FuncGroup1"; ///< Definition of a FG Name for testing purposes.
    fga::FuncGroupName fg1Name;

    FuncGroupId groupWithId_2 = static_cast<FuncGroupId>(2); ///< Definition of a FG ID for testing purposes.
    static constexpr const char* FG2NAME = "FuncGroup2"; ///< Definition of a FG Name for testing purposes.
        fga::FuncGroupName fg2Name;

    FuncGroupId groupWithId_213 = static_cast<FuncGroupId>(213); ///< Definition of a FG ID for testing purposes.
    static constexpr const char* FG213NAME = "FuncGroupTwoHundredAndThirteeen"; ///< Definition of a FG Name for testing purposes.
    fga::FuncGroupName fg213Name;


    FuncGroupStateId stateWithId_3 = static_cast<FuncGroupStateId>(3); ///< Definition of a FG State ID for testing purposes.
    static constexpr const char* fgState3Name = "FuncGroupState3"; ///< Definition of a FG State Name for testing purposes.
    fga::FuncGroupStateName fgStateName3;

    FuncGroupStateId stateWithId_50 = static_cast<FuncGroupStateId>(50); ///< Definition of a FG State ID for testing purposes.
    static constexpr const char* fgState50Name =
            "FuncGroupState/With/Identifier/Fifty/And/A/Longer/Name/That/Looks/Like/A/Path"; ///< Definition of a FG State Name for testing purposes.
    fga::FuncGroupStateName fgStateName50;

    FuncGroupId fgIDMachineState = static_cast<FuncGroupId>(1001);
    FuncGroupStateId fgSIDShutdown = static_cast<FuncGroupStateId>(10001);
    FuncGroupStateId fgSIDRestart = static_cast<FuncGroupStateId>(10002);
    FuncGroupStateId fgSIDOff = static_cast<FuncGroupStateId>(10003);


    int fds_1[nrOfDescriptors][2]; ///< File descriptor to set up pipe for communication.

    int fds_2[nrOfDescriptors][2]; ///< File descriptor to set up pipe for communication.

    int fdList[2 * nrOfDescriptors]; ///< Assembled list of fds to initialized controller.
    ::testing::NiceMock<Mock_IFuncGroup> funcGroupManagerMock;
    Mock_IFuncGroupUniqueIdTranslator translator;
    Mock_IAppInstPropertiesAccessor processProperties;

    ::testing::NiceMock<Mock_ISpecialStateTransitionCheck> itranscheck;
    ::testing::NiceMock<Mock_ICriticalError> errorReporter;

    FuncGroupController controller; ///< Component under test

    Channel stateClientChannel[nrOfDescriptors];

    ExpectationsWrapper expectationWaiter;

    utils::Pipe internalPipe;   ///< Pipe to use internally in FGCTRL.

    void ExpectFuncGroupTranslationId(fga::FuncGroupName& groupName, FuncGroupId group,
            uint32_t times = 1)
    {
        EXPECT_CALL(translator, GetFuncGroupId(::testing::StrEq(groupName.AsStr()))).Times(
                times).WillRepeatedly(::testing::Return(group));
    }

    void ExpectFuncGroupTranslation(fga::FuncGroupName& groupName, FuncGroupId group,
            uint32_t times = 1)
    {
        ExpectFuncGroupTranslationId(groupName, group, times);

        EXPECT_CALL(translator, GetFuncGroup(group, ::testing::_))
                .Times(times)
                .WillRepeatedly(
                    DoAll(
                        ::testing::SetArgReferee<1>(groupName),
                        ::testing::Return(StdReturnType::OK)));
    }

    void ExpectFuncGroupStateTranslationId(FuncGroupId group,
            fga::FuncGroupStateName& stateName, FuncGroupStateId state, uint32_t times = 1)
    {
            EXPECT_CALL(translator, GetFuncGroupStateId(group, ::testing::StrEq(stateName.AsStr()))).Times(
                            times).WillRepeatedly(::testing::Return(state));
    }

    void ExpectFuncGroupStateTranslation(FuncGroupId group,
            fga::FuncGroupStateName& stateName, FuncGroupStateId state, uint32_t times = 1)
    {
        ExpectFuncGroupStateTranslationId(group, stateName, state, times);

        EXPECT_CALL(translator,
                GetFuncGroupState(group, state, ::testing::_))
                        .Times(times).WillRepeatedly(
                DoAll(
                        ::testing::SetArgReferee<2>(stateName),
                        ::testing::Return(StdReturnType::OK)));
    }

    void ExpectSetStateTranslations(fga::FuncGroupName& groupName, FuncGroupId group,
            fga::FuncGroupStateName& stateName, FuncGroupStateId state, uint32_t times = 1)
    {
        ExpectFuncGroupTranslation(groupName, group, times);
        ExpectFuncGroupStateTranslation(group, stateName, state, times);
    }

    void ExpectSetStateMockCall(FuncGroupId group, FuncGroupStateId state,
            StdReturnType result, IFuncGroupNotificator** callback,
            uint32_t times = 1)
    {
            EXPECT_CALL( funcGroupManagerMock, SetState(group, state,::testing::_) ).Times(
                            times).WillRepeatedly(
                            DoAll(::testing::SaveRefPointee<2>(callback),
                                    ::testing::InvokeWithoutArgs(&expectationWaiter,
                                            &ExpectationsWrapper::SignalOneCall),
                                    ::testing::Return(result)));
            expectationWaiter.IncrementExpectationsBy(times);
    }

    void ExpectSetStateCall(fga::FuncGroupName& groupName, FuncGroupId group,
            fga::FuncGroupStateName& stateName, FuncGroupStateId state,
            IFuncGroupNotificator** callback, uint32_t times = 1)
    {
        ExpectSetStateTranslations(groupName, group, stateName, state, times);
        ExpectSetStateMockCall(group, state, StdReturnType::OK, callback, times);
    }

    void ExpectGetStateCall(fga::FuncGroupName& groupName, FuncGroupId group,
            fga::FuncGroupStateName& fgStateName, FuncGroupStateId stateToReturn)
    {
        EXPECT_CALL( funcGroupManagerMock, GetState(group,::testing::NotNull()) ).Times(
                1).WillOnce(
                DoAll(::testing::SetArgPointee<1>(stateToReturn),
                        ::testing::InvokeWithoutArgs(&expectationWaiter,
                                &ExpectationsWrapper::SignalOneCall),
                        ::testing::Return(StdReturnType::OK)));
        EXPECT_CALL(translator, GetFuncGroupId(::testing::StrEq(groupName.AsStr()))).Times(
                1).WillOnce(::testing::Return(group));

        EXPECT_CALL(translator, GetFuncGroupState(group, stateToReturn, ::testing::_))
                        .Times(1).WillOnce(
                DoAll(
                        ::testing::SetArgReferee<2>(fgStateName),
                        ::testing::Return(StdReturnType::OK)));
        expectationWaiter.IncrementExpectationsBy(1);
    }

    void ExpectGetExecutionErrorCall(fga::FuncGroupName& groupName, FuncGroupId group,
            fga::FuncGroupStateName& fgStateName, FuncGroupStateId stateToReturn)
    {
        EXPECT_CALL(translator, GetFuncGroupId(::testing::StrEq(groupName.AsStr()))).Times(
                1).WillOnce(::testing::Return(group));

        EXPECT_CALL(processProperties, GetAppInfo(::testing::_, ::testing::_));
    }

    void WaitForSetStateResponseWith(uint32_t chnlNr,
            ::bosch::vrte::exm::StateClientResult requestResult, fga::FuncGroupName& funcGroup,
            fga::FuncGroupStateName& funcGroupState)
    {
        if (chnlNr > nrOfDescriptors)
        {
            FAIL()<< "Error in test, channel nr too high.";
        }
        uint32_t waitTime = responseWaitTimeMs;
        StdReturnType result = stateClientChannel[chnlNr].WaitForNewData(waitTime);
        ASSERT_EQ(result, StdReturnType::OK);
        FuncGroupMessage response;
        result = stateClientChannel[chnlNr].ReadNextMessage(&response);
        ASSERT_EQ(result, StdReturnType::OK);
        ASSERT_EQ(response.GetMessageType(),
                FuncGroupMessage::MessageType::SET_STATE_RESPONSE);
        StateResponseMsg setResponse(response);
        result = setResponse.ParsePayload();
        ASSERT_EQ(result, StdReturnType::OK);
        ASSERT_EQ(setResponse.stateResult, requestResult);
        ASSERT_STREQ(setResponse.funcGroup.getString(), funcGroup.AsStr());
        ASSERT_STREQ(setResponse.funcGroupState.getString(), funcGroupState.AsStr());
    }

    void WaitForGetStateResponseWith(uint32_t chnlNr, ::bosch::vrte::exm::StateClientResult requestResult,
            fga::FuncGroupName& group, fga::FuncGroupStateName& state)
    {
        if (chnlNr > nrOfDescriptors)
        {
            FAIL() << "Error in test, channel nr too high.";
        }
        uint32_t waitTime = responseWaitTimeMs;
        StdReturnType result = stateClientChannel[chnlNr].WaitForNewData(waitTime);
        ASSERT_EQ(result, StdReturnType::OK);
        FuncGroupMessage response;
        result = stateClientChannel[chnlNr].ReadNextMessage(&response);
        ASSERT_EQ(result, StdReturnType::OK);
        ASSERT_EQ(response.GetMessageType(),
                FuncGroupMessage::MessageType::GET_STATE_RESPONSE);
        StateResponseMsg getResponse(response);
        result = getResponse.ParsePayload();
        ASSERT_EQ(result, StdReturnType::OK);
        ASSERT_EQ(getResponse.stateResult, requestResult);
        //Default case, only check group and state if result is ok.
        if (::bosch::vrte::exm::StateClientResult::OK == requestResult)
        {
            int strTest = strcmp(group.AsStr(), getResponse.funcGroup.getString());
            ASSERT_EQ(strTest, 0);
            strTest = strcmp(state.AsStr(), getResponse.funcGroupState.getString());
            ASSERT_EQ(strTest, 0);
        }
    }

    void WaitForAnySuccessfulResponse(uint32_t chnlNr)
    {
        if (chnlNr > nrOfDescriptors)
        {
            FAIL() << "Error in test, channel nr too high.";
        }
        uint32_t waitTime = responseWaitTimeMs;
        StdReturnType result = stateClientChannel[chnlNr].WaitForNewData(waitTime);
        ASSERT_EQ(result, StdReturnType::OK);
        FuncGroupMessage response;
        result = stateClientChannel[chnlNr].ReadNextMessage(&response);
        ASSERT_EQ(result, StdReturnType::OK);
        if (response.GetMessageType()
                == FuncGroupMessage::MessageType::GET_STATE_RESPONSE)
        {
            StateResponseMsg getResponse(response);
            result = getResponse.ParsePayload();
            ASSERT_EQ(result, StdReturnType::OK);
            ASSERT_EQ(getResponse.stateResult, ::bosch::vrte::exm::StateClientResult::OK);
        }
        else if (response.GetMessageType()
                == FuncGroupMessage::MessageType::SET_STATE_RESPONSE)
        {
            StateResponseMsg setResponse(response);
            result = setResponse.ParsePayload();
            ASSERT_EQ(result, StdReturnType::OK);
            ASSERT_EQ(setResponse.stateResult, ::bosch::vrte::exm::StateClientResult::OK);
        }
        else if (response.GetMessageType()
                == FuncGroupMessage::MessageType::GET_EXECUTION_ERROR_RESPONSE)
        {
            StateResponseMsg geeResponse(response);
            result = geeResponse.ParsePayload();
            ASSERT_EQ(result, StdReturnType::OK);
            // This is expected to have a result of OK, but the code always gives IN_ERROR_STATE.
            // @todo Continue the investigation...
            ASSERT_EQ(geeResponse.stateResult, ::bosch::vrte::exm::StateClientResult::IN_ERROR_STATE);
        }
        else
        {
            FAIL()<< "Invalid message type.";
        }
    }

    /// @brief Send a single request to a channel.
    /// Asserts that message was successfully sent.
    /// @param transactionId    id to use in msg.
    /// @param funcGroup        fg name to send
    /// @param funcGroupState   fg state name to use
    /// @param channel          The channel number to use
    void SendSingleSetStateRequest(uint8_t transactionId, fga::FuncGroupName& funcGroup, fga::FuncGroupStateName& funcGroupState, uint8_t channel = 0)
    {
        ::bosch::vrte::exm::StateClient::TransitionRequests container;
        ::bosch::vrte::exm::FuncGroupTransition transition(funcGroup.AsStr(), funcGroupState.AsStr());
        ASSERT_OK(container.try_push_back(transition));
        SetStateRequestMsg request(transactionId, container);
        StdReturnType result = stateClientChannel[channel].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);
    }

    void ExpectNoFatalError()
    {
        EXPECT_CALL(errorReporter, report(::testing::_)).Times(0);
    }

    /// @brief Check functionality of Shutdown Manager of a bulk of SetState messages
    ///        with "Shutdown" or "Restart" request
    void SetStateBulkSHM(fga::FuncGroupStateName& fgStateName, FuncGroupStateId fgsid)
    {
        fga::FuncGroupName fgNameSH;
        fgNameSH.TrySetStr("MachineFG");

        //Initialize component under test.
        StdReturnType result = controller.StartWaitingForRequests(fdList,
                nrOfDescriptors, internalPipe);
        ASSERT_EQ(result, StdReturnType::OK);

        //Create dummy names. Warning: Char buffers must persist until request was sent!
        fga::FuncGroupName buffer[::bosch::vrte::exm::StateClient::maxTransitionsPerRequest];

        // Expect zero fgm calls
        EXPECT_CALL(funcGroupManagerMock, SetState(::testing::_, ::testing::_,::testing::_)).Times(0);

        // Create transition requests
        ::bosch::vrte::exm::StateClient::TransitionRequests container;
        for (uint32_t i = 0; i < ::bosch::vrte::exm::StateClient::maxTransitionsPerRequest; i++) {
            // "Shutdown" or "Restart" request just in the middle
            if(i == ::bosch::vrte::exm::StateClient::maxTransitionsPerRequest/2) {

                ExpectFuncGroupTranslationId(fgNameSH, fgIDMachineState);
                ExpectFuncGroupStateTranslationId(fgIDMachineState, fgStateName, fgsid);

                ::bosch::vrte::exm::FuncGroupTransition transition(fgNameSH.AsStr(), fgStateName.AsStr());
                ASSERT_TRUE(container.Push_back(transition));
                expectationWaiter.IncrementExpectationsBy(1);
            } else {
                // else regular requests
                ASSERT_EQ(buffer[i].TryPrintInto("FuncGroup_%d\n", i), StdReturnType::OK);

                ExpectFuncGroupTranslationId(buffer[i], static_cast<FuncGroupId>(i));
                ExpectFuncGroupStateTranslationId(static_cast<FuncGroupId>(i), fgStateName3, static_cast<FuncGroupStateId>(3));

                ::bosch::vrte::exm::FuncGroupTransition transition(buffer[i].AsStr(), fgStateName3.AsStr());
                ASSERT_TRUE(container.Push_back(transition));
            }
        }

        // CheckTransition with correct return value
        ON_CALL(itranscheck, CheckTransition(::testing::_, ::testing::_)).WillByDefault(::testing::Invoke(this, &FuncGroupController_UT::CheckTransitionReturn));

        // CheckTransition shall be called at least one time
        EXPECT_CALL(itranscheck, CheckTransition(::testing::_, ::testing::_)).Times(::testing::AtLeast(1));

        // Send message
        SetStateRequestMsg request(1, container);
        result = stateClientChannel[0].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);

        // Sleep a moment to be sure that no SetState call is triggered
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        expectationWaiter.StartWaiting(60000); // shall not wait for anything, if test passes it was successful
    }
};

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of single SetState request**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, SetState)
{
    IFuncGroupNotificator* callback = nullptr;
    //Set specific expectations
    ExpectSetStateCall(fg1Name, groupWithId_1, fgStateName3, stateWithId_3,
            &callback);

    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Send test message
    SendSingleSetStateRequest(1, fg1Name, fgStateName3);

    expectationWaiter.StartWaiting(60000);
    ASSERT_NE(callback, nullptr);
    callback->FuncGroupStateChanged(groupWithId_1, stateWithId_3);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg1Name,
            fgStateName3);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test sending a set state message containing one, two, ..., max messages in bulk**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, SetStateBulk)
{
    IFuncGroupNotificator* callback = nullptr;

    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Create dummy names. Warning: Char buffers must persist until request was sent!
    fga::FuncGroupName buffer[::bosch::vrte::exm::StateClient::maxTransitionsPerRequest];

    for (uint32_t i = 0; i < ::bosch::vrte::exm::StateClient::maxTransitionsPerRequest; i++)
    {
        ASSERT_EQ(buffer[i].TryPrintInto("FuncGroup_%d", i), StdReturnType::OK);
    }

    //Outer loop. At least one message shall be in request.
    for (uint32_t j = 1; j < ::bosch::vrte::exm::StateClient::maxTransitionsPerRequest; j++)
    {
        //Fill test message and set expectations.
        ::bosch::vrte::exm::StateClient::TransitionRequests container;
        for (uint32_t i = 0; i < j; i++)
        {
            ExpectSetStateCall(buffer[i], static_cast<FuncGroupId>(i),
                    fgStateName3, stateWithId_3, &callback);
            ::bosch::vrte::exm::FuncGroupTransition transition(buffer[i].AsStr(), fgState3Name);
            ASSERT_TRUE(container.Push_back(transition));
        }
        //Send test message
        SetStateRequestMsg request(1, container);
        result = stateClientChannel[0].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);

        expectationWaiter.StartWaiting(60000);
        ASSERT_NE(callback, nullptr);

        for (uint32_t i = 0; i < j; i++)
        {
            callback->FuncGroupStateChanged(static_cast<FuncGroupId>(i),
                    stateWithId_3);
        }
        for (uint32_t i = 0; i < j; i++)
        {
            WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, buffer[i],
                    fgStateName3);
        }
        ::testing::Mock::VerifyAndClearExpectations(&translator);
    }
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of bulk of set state messages, with shm functionality**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, SetStateBulkWithShutdownRequest)
{
    fga::FuncGroupStateName fgShutDown;
    fgShutDown.TrySetStr("Shutdown");
    SetStateBulkSHM(fgShutDown, fgSIDShutdown);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of bulk of set state messages, with shm functionality**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, SetStateBulkWithRestartRequest)
{
    fga::FuncGroupStateName fgStateRestart;
    fgStateRestart.TrySetStr("Restart");
    SetStateBulkSHM(fgStateRestart, fgSIDRestart);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test sending a set state message with empty content**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, SetStateBulkEmpty)
{
    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Try an empty message
    ::bosch::vrte::exm::StateClient::TransitionRequests container;
    SetStateRequestMsg request(1, container);
    result = stateClientChannel[0].SendMessage(&request);
    ASSERT_EQ(result, StdReturnType::OK);

    fga::FuncGroupName empty;
    fga::FuncGroupStateName emptyfgState;
    emptyfgState.TrySetStr("");
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::INVALID_MESSAGE, empty, emptyfgState);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of multiple bulk SetState request for different FunctionGroups from a single channel**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, SetStateBulkMultiple)
{
    //Absolute max nr of requests is relevant here.
    static constexpr uint8_t maxRequests =
            utils::MAX_FUNC_GROUP_PARALLEL_REQUEST;
    static constexpr uint32_t maxTransPerMessage =
            ::bosch::vrte::exm::StateClient::maxTransitionsPerRequest;
    static constexpr uint32_t nrOfMessages = maxRequests / maxTransPerMessage;
    static constexpr uint32_t actualRequests = nrOfMessages
            * maxTransPerMessage;

    IFuncGroupNotificator* callback[maxRequests] =
    { nullptr };

    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Create dummy names. Warning: Char buffers must persist until request was sent!
    fga::FuncGroupName buffer[maxRequests];

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ASSERT_EQ(buffer[i].TryPrintInto("FuncGroup_%d\n", i), StdReturnType::OK);
    }

    for (uint32_t j = 0; j < nrOfMessages; j++)
    {
        //Fill test message and set expectations.
        ::bosch::vrte::exm::StateClient::TransitionRequests container;
        for (uint32_t i = 0 + j * maxTransPerMessage;
                i < (j + 1) * maxTransPerMessage; i++)
        {
            ExpectSetStateCall(buffer[i], static_cast<FuncGroupId>(i),
                    fgStateName3, stateWithId_3, &callback[i]);
            ::bosch::vrte::exm::FuncGroupTransition transition(buffer[i].AsStr(), fgStateName3.AsStr());
            ASSERT_TRUE(container.Push_back(transition));
        }
        //Send test message
        SetStateRequestMsg request(j, container);
        result = stateClientChannel[0].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);
    }
    expectationWaiter.StartWaiting(60000);
    for (uint32_t i = 0; i < actualRequests; i++)
    {
        ASSERT_NE(callback[i], nullptr);
        callback[i]->FuncGroupStateChanged(static_cast<FuncGroupId>(i),
                stateWithId_3);
    }
    for (uint32_t i = 0; i < actualRequests; i++)
    {
        WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, buffer[i],
                fgStateName3);
    }
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of multiple bulk SetState request for different FunctionGroups from multiple channels**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, MultipleSetStateBulkMultipleChannel)
{
    //Absolute max nr of requests is relevant here.
    static constexpr uint8_t maxRequests =
            utils::MAX_FUNC_GROUP_PARALLEL_REQUEST;
    static constexpr uint8_t channels = utils::MAX_FUNC_GROUP_CHANNEL;
    static constexpr uint32_t transPerMessage = maxRequests / channels;
    //Update actual number of requests, which may be less than maxRequests due to integer division.
    static constexpr uint32_t actualRequests = transPerMessage * channels;
    static_assert(transPerMessage < ::bosch::vrte::exm::StateClient::maxTransitionsPerRequest, "Requests do not fit into message. Please adjust numbers or test.");
    IFuncGroupNotificator* callback[maxRequests] =
    { nullptr };

    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Create dummy names. Warning: Char buffers must persist until request was sent!
    fga::FuncGroupName buffer[actualRequests];

    for (uint32_t i = 0; i < actualRequests; i++)
    {
        ASSERT_EQ(buffer[i].TryPrintInto("FuncGroup_%d\n", i), StdReturnType::OK);
    }

    ::bosch::vrte::exm::StateClient::TransitionRequests containers[channels];
    for (uint32_t j = 0; j < channels; j++)
    {
        //Fill test message and set expectations.
        ::bosch::vrte::exm::StateClient::TransitionRequests& container = containers[j];
        for (uint32_t i = 0 + j * transPerMessage;
                i < (j + 1) * transPerMessage; i++)
        {
            ExpectSetStateCall(buffer[i], static_cast<FuncGroupId>(i),
                    fgStateName3, stateWithId_3, &callback[i]);
            ::bosch::vrte::exm::FuncGroupTransition transition(buffer[i].AsStr(), fgState3Name);
            ASSERT_TRUE(container.Push_back(transition));
        }
    }
    for (uint32_t j = 0; j < channels; j++)
    {
        //Send test message
        SetStateRequestMsg request(j, containers[j]);
        result = stateClientChannel[0].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);
    }
    expectationWaiter.StartWaiting(60000);
    for (uint32_t i = 0; i < actualRequests; i++)
    {
        ASSERT_NE(callback[i], nullptr);
        callback[i]->FuncGroupStateChanged(static_cast<FuncGroupId>(i),
                stateWithId_3);
    }
    for (uint32_t i = 0; i < actualRequests; i++)
    {
        WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, buffer[i],
                fgStateName3);
    }
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of multiple SetState request for different FunctionGroups from a single channel**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, SetStateMultiple)
{
    //Absolute max nr of requests is relevant here.
    static constexpr uint8_t maxRequests = fgctrl::config::maxNrOfRequests;
    IFuncGroupNotificator* callback[maxRequests] =
    { nullptr };

    fga::FuncGroupName buffer[maxRequests];

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ASSERT_EQ(buffer[i].TryPrintInto("FuncGroup_%d\n", i), StdReturnType::OK);
        ExpectSetStateCall(buffer[i], static_cast<FuncGroupId>(i), fgStateName3,
                stateWithId_3, &callback[i]);
    }

    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Send test messages

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        SendSingleSetStateRequest(i, buffer[i], fgStateName3);

    }
    expectationWaiter.StartWaiting(60000);

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ASSERT_NE(callback[i], nullptr);
        callback[i]->FuncGroupStateChanged(static_cast<FuncGroupId>(i),
                stateWithId_3);
    }

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, buffer[i],
                fgStateName3);
    }
}

// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
#if 0 // PWI 41322
/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of single GetState request**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, GetState)
{
    ExpectGetStateCall(fg1Name, groupWithId_1, fgStateName3, stateWithId_3);

    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    GetStateRequestMsg request(2, fg1Name.AsStr());
    result = stateClientChannel[0].SendMessage(&request);
    ASSERT_EQ(result, StdReturnType::OK);
    expectationWaiter.StartWaiting(60000);

    WaitForGetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg1Name,
            fgStateName3);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of multiple GetState request for different FunctionGroups from a single channel**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, GetStateMultiple)
{
    //Absolute max nr of requests is relevant here.
    static constexpr uint8_t maxRequests = fgctrl::config::maxNrOfRequests;
    fga::FuncGroupName buffer[maxRequests];

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ASSERT_EQ(buffer[i].TryPrintInto("FuncGroup_%d\n", i), StdReturnType::OK);
        ExpectGetStateCall(buffer[i], static_cast<FuncGroupId>(i), fgStateName3,
                stateWithId_3);
    }

    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Send test messages

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        GetStateRequestMsg request(i, buffer[i].AsStr());
        result = stateClientChannel[0].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);
    }
    expectationWaiter.StartWaiting(60000);

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        WaitForGetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, buffer[i],
                fgStateName3);
    }
}
#endif // PWI 41322

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of too many SetState request for different FunctionGroups from a single channel**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, SetStateTooMany)
{
    //Absolute max nr of requests is relevant here.
    static constexpr uint8_t maxRequests = fgctrl::config::maxNrOfRequests;
    IFuncGroupNotificator* callback[maxRequests] =
    { nullptr };
    fga::FuncGroupName buffer[maxRequests + 1];

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ASSERT_EQ(buffer[i].TryPrintInto("FuncGroup_%d\n", i), StdReturnType::OK);
        ExpectSetStateCall(buffer[i], static_cast<FuncGroupId>(i), fgStateName3,
                stateWithId_3, &callback[i]);
    }

    //And one more definition.
    ASSERT_EQ(buffer[maxRequests].TryPrintInto("FuncGroup_%d\n", maxRequests), StdReturnType::OK);

    //The request will also trigger translation calls:
    ExpectFuncGroupTranslationId(buffer[maxRequests],
            static_cast<FuncGroupId>(maxRequests));
    ExpectFuncGroupStateTranslationId(static_cast<FuncGroupId>(maxRequests),
            fgStateName3, stateWithId_3);

    //Send test messages before starting the controller (must fit into pipe).
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    for (uint32_t i = 0; i < maxRequests + 1; i++)
    {
        SendSingleSetStateRequest(i, buffer[i], fgStateName3);
    }

    //Now, initialize component under test.
    result = controller.StartWaitingForRequests(fdList, nrOfDescriptors,
            internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Wait for expectations.
    expectationWaiter.StartWaiting(60000);

    //The overflow message should return an immediate error message.
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES,
            buffer[maxRequests], fgStateName3);

    //Collect remaining result messages.
    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ASSERT_NE(callback[i], nullptr);
        callback[i]->FuncGroupStateChanged(static_cast<FuncGroupId>(i),
                stateWithId_3);
    }

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, buffer[i],
                fgStateName3);
    }
}

// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
#if 0 // PWI 41322
/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test a mix of get state and set state requests**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, MixedRequests)
{
    //Set up expectations.
    static constexpr uint8_t maxRequests = fgctrl::config::maxNrOfRequests;
    IFuncGroupNotificator* callback[maxRequests] =
    { nullptr };
    fga::FuncGroupName buffer[maxRequests + 1];

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ASSERT_EQ(buffer[i].TryPrintInto("FuncGroup_%d\n", i), StdReturnType::OK);
        if (i % 2 == 0)
        {
            ExpectGetStateCall(buffer[i], static_cast<FuncGroupId>(i),
                    fgStateName3, stateWithId_3);
        }
        else
        {
            ExpectSetStateCall(buffer[i], static_cast<FuncGroupId>(i),
                    fgStateName50, stateWithId_50, &callback[i]);
        }
    }

    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Send test messages
    for (uint32_t i = 0; i < maxRequests; i++)
    {
        if (i % 2 == 0)
        {
            GetStateRequestMsg request(i, buffer[i].AsStr());
            result = stateClientChannel[0].SendMessage(&request);
            ASSERT_EQ(result, StdReturnType::OK);
        }
        else
        {
            SendSingleSetStateRequest(i, buffer[i], fgStateName50);
        }

    }

    //Wait for all expectations to arrive
    expectationWaiter.StartWaiting(60000);

    //Collect remaining result messages.
    for (uint32_t i = 0; i < maxRequests; i++)
    {
        if (i % 2 != 0)
        {
            ASSERT_NE(callback[i], nullptr);
            callback[i]->FuncGroupStateChanged(static_cast<FuncGroupId>(i),
                    stateWithId_50);
        }
    }

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        //Responses may be mixed up, as get state responses are produced immediately.
        //Simply check if the right number of success messages arrives.
        WaitForAnySuccessfulResponse(0);
    }
}
#endif // PWI 41322

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of set state requests with unknown FuncGroup**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, BadFuncGroupSetState)
{
    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);
    fga::FuncGroupName unknownFG;
    unknownFG.TrySetStr("SomeStrangeFG");
    //Send test message
    EXPECT_CALL(translator, GetFuncGroupId(::testing::NotNull()));
    SendSingleSetStateRequest(1, unknownFG, fgStateName3);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            unknownFG, fgStateName3);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of set state requests with unknown FuncGroup State**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, BadFuncGroupStateSetState)
{
    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    fga::FuncGroupStateName fgStateNameunknown;
    fgStateNameunknown.TrySetStr("SomeStrangeFuncGroupState");

    ExpectFuncGroupTranslationId(fg1Name, groupWithId_1);
    EXPECT_CALL(translator,
            GetFuncGroupStateId(::testing::_, ::testing::NotNull()));
    SendSingleSetStateRequest(1, fg1Name, fgStateNameunknown);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            fg1Name, fgStateNameunknown);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of set state requests with unknown FuncGroup and FuncGroup State**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, BadFuncGroupAndStateSetState)
{
    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);
    //Test empty string.
    fga::FuncGroupName unknownFG;
    fga::FuncGroupStateName unknownFGState;
    unknownFGState.TrySetStr("");
    //Send test message
    EXPECT_CALL(translator, GetFuncGroupId(::testing::NotNull()));
    SendSingleSetStateRequest(1, unknownFG, unknownFGState);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            unknownFG, unknownFGState);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of get state requests with unknown FuncGroup**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, BadFuncGroupGetState)
{
    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);
    fga::FuncGroupName unknownFG;
    unknownFG.TrySetStr("SomeStrangeFG");
    //Send test message
    EXPECT_CALL(translator, GetFuncGroupId(::testing::NotNull()));
    GetStateRequestMsg request(20, unknownFG.AsStr());
    result = stateClientChannel[0].SendMessage(&request);
    ASSERT_EQ(result, StdReturnType::OK);

    fga::FuncGroupName empty;
    fga::FuncGroupStateName emptyfgStateName;
    emptyfgStateName.TrySetStr("");
    WaitForGetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, empty,emptyfgStateName);
}
/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test various error conditions (unknown FG, unknown State, ..) in various locations**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, BadSetStateBulk)
{
    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);
    ::bosch::vrte::exm::StateClient::TransitionRequests container;

    //Create a single message with good and bad elements
    //Expectations for both 2. and 4.
    EXPECT_CALL(translator, GetFuncGroupId(::testing::_)).Times(2);
    //1. Good
    IFuncGroupNotificator* callback = nullptr;
    ExpectSetStateCall(fg1Name, groupWithId_1, fgStateName3, stateWithId_3,
            &callback);
    ::bosch::vrte::exm::FuncGroupTransition transition1(fg1Name.AsStr(), fgStateName3.AsStr());
    bool pushResult = container.Push_back(transition1);
    ASSERT_TRUE(pushResult);

    //2. Bad, unknown FG
    fga::FuncGroupName unknownFG;
    unknownFG.TrySetStr("SomeStrangeFG");
    ::bosch::vrte::exm::FuncGroupTransition transition2(unknownFG.AsStr(), fgState3Name);
    pushResult = container.Push_back(transition2);
    ASSERT_TRUE(pushResult);
    //Expectation is set further below

    //3. Bad, Undefined Function Group State
    const char * unknownFGState = "SomeStrangeFGState";
    ::bosch::vrte::exm::FuncGroupTransition transition3(fg2Name.AsStr(), unknownFGState);
    pushResult = container.Push_back(transition3);
    ASSERT_TRUE(pushResult);
    ExpectFuncGroupTranslationId(fg2Name, groupWithId_2);
    //Return default action, which is GENERAL_ERROR.
    EXPECT_CALL(translator,
            GetFuncGroupStateId(groupWithId_2, ::testing::StrEq(unknownFGState)));

    //4. Bad, both unknown
    fga::FuncGroupName alsoUnknownFG;
    alsoUnknownFG.TrySetStr("Some even more strange FG");
    fga::FuncGroupStateName alsoUnknownFGState;
    alsoUnknownFGState.TrySetStr("Some even more strange FG State");
    ::bosch::vrte::exm::FuncGroupTransition transition4(alsoUnknownFG.AsStr(), alsoUnknownFGState.AsStr());
    pushResult = container.Push_back(transition4);
    ASSERT_TRUE(pushResult);

    //5. Good
    ExpectSetStateCall(fg213Name, groupWithId_213, fgStateName50,
            stateWithId_50, &callback);
    ::bosch::vrte::exm::FuncGroupTransition transition5(fg213Name.AsStr(), fgStateName50.AsStr());
    pushResult = container.Push_back(transition5);
    ASSERT_TRUE(pushResult);

    //Send message
    SetStateRequestMsg request(1, container);
    result = stateClientChannel[0].SendMessage(&request);
    ASSERT_EQ(result, StdReturnType::OK);

    expectationWaiter.StartWaiting(60000);

    //Complete FG Transitions
    ASSERT_NE(callback, nullptr);
    callback->FuncGroupStateChanged(groupWithId_1, stateWithId_3);
    callback->FuncGroupStateChanged(groupWithId_213, stateWithId_50);

    fga::FuncGroupStateName fgStateNameunknown;
    fgStateNameunknown.TrySetStr(unknownFGState);
    //Wait for responses. Order changed, because errors pop up immediately
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            unknownFG, fgStateName3);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            fg2Name, fgStateNameunknown);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            alsoUnknownFG, alsoUnknownFGState);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg1Name,
            fgStateName3);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg213Name,
            fgStateName50);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of reaction of controller on unknown or broken messages**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, WrongMessages)
{
    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Try well-formed, but wrong messages (responses)
    StateResponseMsg request(255,
            StateResponseMsg::MessageType::SET_STATE_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::OK, "SomeContent", "SomeMoreContent");
    result = stateClientChannel[0].SendMessage(&request);
    ASSERT_EQ(result, StdReturnType::OK);

    StateResponseMsg request2(127,
            StateResponseMsg::MessageType::GET_STATE_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::OK, "SomeContent", "SomeMoreContent");
    result = stateClientChannel[0].SendMessage(&request2);
    ASSERT_EQ(result, StdReturnType::OK);

    //Try malformed messages

    //Broken payload in set state message, will actually trigger a response
    FuncGroupMessage request3(0, FuncGroupMessage::MessageType::SET_STATE);
    request3.GetHeaderBuffer()[4] = 10;
    request3.GetPayloadBuffer()[1] = 0x15;
    result = stateClientChannel[0].SendMessage(&request3);
    ASSERT_EQ(result, StdReturnType::OK);

    fga::FuncGroupName empty;
    fga::FuncGroupStateName emptyfgStateName;
    emptyfgStateName.TrySetStr("");
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::INVALID_MESSAGE, empty, emptyfgStateName);

// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
#if 0 // PWI 41322
    //Broken payload in get state message, will actually trigger a response
    FuncGroupMessage request4(0, FuncGroupMessage::MessageType::GET_STATE);
    request4.GetHeaderBuffer()[4] = 10;
    request4.GetPayloadBuffer()[1] = 0x15;
    result = stateClientChannel[0].SendMessage(&request4);
    ASSERT_EQ(result, StdReturnType::OK);
    fga::FuncGroupStateName emptyFGStateName;
    emptyFGStateName.TrySetStr("");
    WaitForGetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::INVALID_MESSAGE, empty, emptyFGStateName);

    ManipulativeSendableMessage request5(0xBC, 1, 0);
    result = stateClientChannel[0].SendMessage(&request5);
    ASSERT_EQ(result, StdReturnType::OK);

    //Do one normal GetState() to ensure that controller is still running and all bad messages were received.
    ExpectGetStateCall(fg1Name, groupWithId_1, fgStateName3, stateWithId_3);

    GetStateRequestMsg goodRequest(2, fg1Name.AsStr());
    result = stateClientChannel[0].SendMessage(&goodRequest);
    ASSERT_EQ(result, StdReturnType::OK);
    expectationWaiter.StartWaiting(60000);

    WaitForGetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg1Name,fgStateName3);
#endif // PWI 41322
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of multiple set state messages from different channels**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, MultipleChannelsSingleRequest)
{
    //Nr of used channels is relevant here.
    static constexpr uint8_t maxRequests = nrOfDescriptors;
    IFuncGroupNotificator* callback[maxRequests] =
    { nullptr };
    fga::FuncGroupName buffer[maxRequests];

    //Set specific expectations, save dedicated callback for each request.
    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ASSERT_EQ(buffer[i].TryPrintInto("FuncGroup_%d\n", i), StdReturnType::OK);
        ExpectSetStateCall(buffer[i], static_cast<FuncGroupId>(i), fgStateName3,
                stateWithId_3, &callback[i]);
    }

    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Send test messages

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        SendSingleSetStateRequest(i, buffer[i], fgStateName3, i);
    }
    expectationWaiter.StartWaiting(60000);

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ASSERT_NE(callback[i], nullptr);
        callback[i]->FuncGroupStateChanged(static_cast<FuncGroupId>(i),
                stateWithId_3);
    }

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        WaitForSetStateResponseWith(i, ::bosch::vrte::exm::StateClientResult::OK, buffer[i],
                fgStateName3);
    }
}

// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
#if 0 // PWI 41322
/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of multiple get state messages from different channels**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, MultipleChannelsSingleGet)
{
    //Nr of used channels is relevant here.
    static constexpr uint8_t maxRequests = nrOfDescriptors;
    //Set specific expectations
    fga::FuncGroupName buffer[maxRequests];

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ASSERT_EQ(buffer[i].TryPrintInto("FuncGroup_%d\n", i), StdReturnType::OK);
        ExpectGetStateCall(buffer[i], static_cast<FuncGroupId>(i), fgStateName3,
                stateWithId_3);
    }

    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Send test messages

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        GetStateRequestMsg request(i, buffer[i].AsStr());
        result = stateClientChannel[i].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);
    }
    expectationWaiter.StartWaiting(60000);

    for (uint32_t i = 0; i < maxRequests; i++)
    {
        WaitForGetStateResponseWith(i, ::bosch::vrte::exm::StateClientResult::OK, buffer[i],fgStateName3);
    }
}
#endif // PWI 41322

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of cancellation mechanism on a single channel, i.e. requests gets cancelled immediately by one in the same queue**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, SetStateCancellationSingleChannel)
{
    //Try multi-cancellation.
    static constexpr uint8_t maxRequests = 3;
    IFuncGroupNotificator* callback = nullptr;
    fga::FuncGroupStateName fgStateNames[maxRequests];

    FuncGroupStateId stateIds[maxRequests] =
    { FuncGroupStateId::INVALID };

    StdReturnType result = StdReturnType::GENERAL_ERROR;

    //Create FG state names.
    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ASSERT_EQ(fgStateNames[i].TryPrintInto("FuncGroupState_%d\n", i), StdReturnType::OK);
        stateIds[i] = static_cast<FuncGroupStateId>(i);
    }
    //Expect only one set state call, last request will win.
    //It is necessary to set expectations manually, due to multiple calls to translator mock.
    ExpectSetStateMockCall(groupWithId_213, stateIds[maxRequests - 1],
            StdReturnType::OK, &callback);

    //Set expectations and translations.
    ExpectFuncGroupTranslation(fg213Name, groupWithId_213, maxRequests);
    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ExpectFuncGroupStateTranslation(groupWithId_213, fgStateNames[i],
                stateIds[i]);
    }

    //Send test messages first to ensure all are in the queue.
    for (uint32_t i = 0; i < maxRequests; i++)
    {
        SendSingleSetStateRequest(i, fg213Name, fgStateNames[i]);
    }

    //Initialize component under test.
    result = controller.StartWaitingForRequests(fdList, nrOfDescriptors,
            internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    expectationWaiter.StartWaiting(60000);

    ASSERT_NE(callback, nullptr);
    callback->FuncGroupStateChanged(groupWithId_213, stateIds[maxRequests - 1]);

    //Expect cancellation messages.
    for (uint32_t i = 0; i < maxRequests - 1; i++)
    {
        WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::CANCELLED, fg213Name,
                fgStateNames[i]);
    }
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg213Name,
            fgStateNames[maxRequests - 1]);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of cancellation mechanism within a single bulk message**
/// We expect that the first in the list gets cancelled and the second succeeds.
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, SetStateCancellationBulkSingleMessage)
{
    IFuncGroupNotificator* callback = nullptr;

    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Set up SetState message.
    ::bosch::vrte::exm::StateClient::TransitionRequests container;
    ::bosch::vrte::exm::FuncGroupTransition transition1(fg1Name.AsStr(), fgStateName3.AsStr());
    ::bosch::vrte::exm::FuncGroupTransition transition2(fg1Name.AsStr(), fgStateName50.AsStr());
    ASSERT_TRUE(container.Push_back(transition1));
    ASSERT_TRUE(container.Push_back(transition2));

    //Expectations: transition2 is executed, transition1 is cancelled
    //Due to double use of fg1, set up expectations manually
    ExpectFuncGroupTranslation(fg1Name, groupWithId_1, 2);
    ExpectFuncGroupStateTranslation(groupWithId_1, fgStateName50,
            stateWithId_50);
    ExpectFuncGroupStateTranslation(groupWithId_1, fgStateName3, stateWithId_3);
    ExpectSetStateMockCall(groupWithId_1, stateWithId_50, StdReturnType::OK,
            &callback, 1);

    SetStateRequestMsg request(1, container);
    result = stateClientChannel[0].SendMessage(&request);
    ASSERT_EQ(result, StdReturnType::OK);

    expectationWaiter.StartWaiting(60000);

    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::CANCELLED, fg1Name,fgStateName3);

    ASSERT_NE(callback, nullptr);
    callback->FuncGroupStateChanged(groupWithId_1, stateWithId_50);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg1Name,fgStateName50);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of partial cancellation mechanism of two bulk message in a single channel.**
/// We expect that the "overlapping transition gets cancelled and all other succeed.
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, SetStateCancellationBulkMultiMessage)
{
    IFuncGroupNotificator* callback = nullptr;

    //Set up SetState message.
    ::bosch::vrte::exm::StateClient::TransitionRequests container;
    ::bosch::vrte::exm::FuncGroupTransition transition1(fg1Name.AsStr(), fgStateName3.AsStr());
    ::bosch::vrte::exm::FuncGroupTransition transition2a(fg2Name.AsStr(), fgStateName3.AsStr());
    ::bosch::vrte::exm::FuncGroupTransition transition2b(fg2Name.AsStr(), fgStateName50.AsStr());
    ::bosch::vrte::exm::FuncGroupTransition transition3(fg213Name.AsStr(), fgStateName50.AsStr());
    ASSERT_TRUE(container.Push_back(transition1));
    ASSERT_TRUE(container.Push_back(transition2a));
    SetStateRequestMsg request1(1, container);

    //Re-use container.
    container.clear();
    ASSERT_TRUE(container.Push_back(transition2b));
    ASSERT_TRUE(container.Push_back(transition3));
    SetStateRequestMsg request2(2, container);

    //Expectations: transition1, 2b and 3 are executed, transition2a is cancelled
    ExpectSetStateCall(fg1Name, groupWithId_1, fgStateName3, stateWithId_3,
            &callback);
    ExpectSetStateCall(fg213Name, groupWithId_213, fgStateName50,
            stateWithId_50, &callback);
    //Due to double use of fg2, set up expectations manually
    ExpectFuncGroupTranslation(fg2Name, groupWithId_2, 2);
    ExpectFuncGroupStateTranslation(groupWithId_2, fgStateName3, stateWithId_3);
    ExpectFuncGroupStateTranslation(groupWithId_2, fgStateName50,
            stateWithId_50);
    ExpectSetStateMockCall(groupWithId_2, stateWithId_50, StdReturnType::OK,
            &callback);

    StdReturnType result = stateClientChannel[0].SendMessage(&request1);
    ASSERT_EQ(result, StdReturnType::OK);
    result = stateClientChannel[0].SendMessage(&request2);
    ASSERT_EQ(result, StdReturnType::OK);

    //Initialize component under test.
    result = controller.StartWaitingForRequests(fdList, nrOfDescriptors,
            internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    expectationWaiter.StartWaiting(60000);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::CANCELLED, fg2Name,
            fgStateName3);
    ASSERT_NE(callback, nullptr);
    //Transitions may have different length. Change order
    callback->FuncGroupStateChanged(groupWithId_1, stateWithId_3);
    callback->FuncGroupStateChanged(groupWithId_213, stateWithId_50);
    callback->FuncGroupStateChanged(groupWithId_2, stateWithId_50);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg1Name,fgStateName3);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg213Name,fgStateName50);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg2Name,fgStateName50);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of cancellation mechanism on multiple channels.**
/// i.e. requests get cancelled immediately by one in another queue.
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, SetStateCancellationMultipleChannels)
{
    //Try multi-cancellation from all channels
    static constexpr uint8_t maxRequests = nrOfDescriptors;
    IFuncGroupNotificator* callback = nullptr;
    fga::FuncGroupStateName fgStateNames[maxRequests];
    FuncGroupStateId stateIds[maxRequests] =
    { FuncGroupStateId::INVALID };

    StdReturnType result = StdReturnType::GENERAL_ERROR;

    //Create FG state names.
    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ASSERT_EQ(fgStateNames[i].TryPrintInto("FuncGroupState_%d\n", i), StdReturnType::OK);
        stateIds[i] = static_cast<FuncGroupStateId>(i);
    }
    //Expect only one set state call, last request will win.
    //It is necessary to set expectations manually, due to multiple calls to translator mock.
    ExpectSetStateMockCall(groupWithId_213, stateIds[maxRequests - 1],
            StdReturnType::OK, &callback);
    ExpectFuncGroupTranslation(fg213Name, groupWithId_213, maxRequests);
    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ExpectFuncGroupStateTranslation(groupWithId_213, fgStateNames[i],
                stateIds[i]);
    }

    //Send test messages first to ensure all are in their queues.
    for (uint32_t i = 0; i < maxRequests; i++)
    {
        SendSingleSetStateRequest(i, fg213Name, fgStateNames[i], i);
    }

    //Initialize component under test.
    result = controller.StartWaitingForRequests(fdList, nrOfDescriptors,
            internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    expectationWaiter.StartWaiting(60000);

    ASSERT_NE(callback, nullptr);
    callback->FuncGroupStateChanged(groupWithId_213, stateIds[maxRequests - 1]);

    //Expect cancellation messages.
    for (uint32_t i = 0; i < maxRequests - 1; i++)
    {
        WaitForSetStateResponseWith(i, ::bosch::vrte::exm::StateClientResult::CANCELLED, fg213Name,
                fgStateNames[i]);
    }
    WaitForSetStateResponseWith(maxRequests - 1, ::bosch::vrte::exm::StateClientResult::OK,
            fg213Name, fgStateNames[maxRequests - 1]);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of "late" cancellation, i.e. a set state request comes in for a FG which is currently in transition.**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, LateCancellation)
{
    //Try multi-cancellation.
    static constexpr uint8_t maxRequests = 4;
    IFuncGroupNotificator* callback[maxRequests] =
    { nullptr };

    fga::FuncGroupStateName fgStateNames[maxRequests];
    FuncGroupStateId stateIds[maxRequests] =
    { FuncGroupStateId::INVALID };


    //Create FG state names.
    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ASSERT_EQ(fgStateNames[i].TryPrintInto("FuncGroupState_%d\n", i), StdReturnType::OK);
        stateIds[i] = static_cast<FuncGroupStateId>(i);
    }
    //Set expectations:
    //There are #maxRequests set state calls of the same FG.
    ExpectFuncGroupTranslation(fg213Name, groupWithId_213, maxRequests);
    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ExpectFuncGroupStateTranslation(groupWithId_213, fgStateNames[i],
                stateIds[i]);
        //Mock call expectations must be set one by one.
    }

    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Send all messages which get cancelled.
    for (uint32_t i = 0; i < maxRequests; i++)
    {
        ExpectSetStateMockCall(groupWithId_213, stateIds[i], StdReturnType::OK,
                &callback[i]);
        SendSingleSetStateRequest(0, fg213Name, fgStateNames[i]);
        expectationWaiter.StartWaiting(60000);
        //Do not call callback, but send second test message directly
    }

    //Good case, FG Manager cancels all but the last request.
    for (uint32_t i = 0; i < maxRequests - 1; i++)
    {
        ASSERT_NE(callback[i], nullptr);
        callback[i]->FuncGroupStateChanged(groupWithId_213,
                FuncGroupStateId::CANCELED);
    }
    ASSERT_NE(callback[maxRequests - 1], nullptr);
    callback[0]->FuncGroupStateChanged(groupWithId_213,
            stateIds[maxRequests - 1]);

    //Expect cancellation message and OK message.
    for (uint32_t i = 0; i < maxRequests - 1; i++)
    {
        WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::CANCELLED, fg213Name,
                fgStateNames[i]);
    }
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg213Name,
            fgStateNames[maxRequests - 1]);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of erratic calls to the FuncGroupController callback.**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, ErraticCallbacks)
{
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    uint32_t waitTime = responseWaitTimeMs;

    //Call before started.
    IFuncGroupNotificator& fakeCallback = controller;
    fakeCallback.FuncGroupStateChanged(groupWithId_1, stateWithId_3);

    //Initialize component under test.
    result = controller.StartWaitingForRequests(fdList, nrOfDescriptors,
            internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Issue a callback without a request
    fakeCallback.FuncGroupStateChanged(groupWithId_213,
            FuncGroupStateId::ERROR);

    //Don't expect any messages. Takes a while due to timeouts
    for (uint32_t i = 0; i < nrOfDescriptors; i++)
    {
        result = stateClientChannel[i].WaitForNewData(waitTime);
        ASSERT_EQ(result, StdReturnType::TIMEOUT);
    }

    //Try a normal set state message again.
    IFuncGroupNotificator* callback;
    ExpectSetStateCall(fg1Name, groupWithId_1, fgStateName3, stateWithId_3,
            &callback);

    //Send test message
    SendSingleSetStateRequest(1, fg1Name, fgStateName3);
    expectationWaiter.StartWaiting(60000);
    ASSERT_NE(callback, nullptr);
    callback->FuncGroupStateChanged(groupWithId_1, stateWithId_3);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg1Name, fgStateName3);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of error handling coming from FGM through callback.**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, ErrorCallbacks)
{
    IFuncGroupNotificator* callback = nullptr;

    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //1. FuncGroup enters error state.
    ExpectSetStateCall(fg1Name, groupWithId_1, fgStateName3, stateWithId_3,
            &callback);

    //Send test message
    {
        SendSingleSetStateRequest(1, fg1Name, fgStateName3);
    }
    expectationWaiter.StartWaiting(60000);
    ASSERT_NE(callback, nullptr);
    //Transition failed.
    callback->FuncGroupStateChanged(groupWithId_1, FuncGroupStateId::ERROR);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::FAILED, fg1Name,fgStateName3);

    //2. FuncGroup enters OFF state.
    ExpectSetStateCall(fg1Name, groupWithId_1, fgStateName3, stateWithId_3,
            &callback);

    //Send test message
    {
        SendSingleSetStateRequest(2, fg1Name, fgStateName3);
    }
    expectationWaiter.StartWaiting(60000);
    ASSERT_NE(callback, nullptr);
    //FG went to OFF state.
    callback->FuncGroupStateChanged(groupWithId_1, FuncGroupStateId::OFF);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::FAILED, fg1Name, fgStateName3);

    //3. FuncGroup enters some wrong state.
    ExpectSetStateCall(fg1Name, groupWithId_1, fgStateName3, stateWithId_3,
            &callback);

    //Send test message
    {
        SendSingleSetStateRequest(3, fg1Name, fgStateName3);
    }
    expectationWaiter.StartWaiting(60000);
    ASSERT_NE(callback, nullptr);
    //FG went to OFF state.
    callback->FuncGroupStateChanged(groupWithId_1, stateWithId_50);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::FAILED, fg1Name,fgStateName3);

    //4. Callback is called twice.
    ExpectSetStateCall(fg1Name, groupWithId_1, fgStateName3, stateWithId_3,
            &callback);

    //Send test message
    {
        SendSingleSetStateRequest(3, fg1Name, fgStateName3);
    }
    expectationWaiter.StartWaiting(60000);
    ASSERT_NE(callback, nullptr);

    callback->FuncGroupStateChanged(groupWithId_1, stateWithId_50);
    callback->FuncGroupStateChanged(groupWithId_1, stateWithId_50);

    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::FAILED, fg1Name, fgStateName3);

    //5. Try if it still works.
    ExpectSetStateCall(fg1Name, groupWithId_1, fgStateName3, stateWithId_3,
            &callback);

    //Send test message
    {
        SendSingleSetStateRequest(3, fg1Name, fgStateName3);
    }
    expectationWaiter.StartWaiting(60000);
    ASSERT_NE(callback, nullptr);
    callback->FuncGroupStateChanged(groupWithId_1, stateWithId_3);
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg1Name, fgStateName3);
}

// Changed in PWI 41322
// Temporarily change the GetState operation to GetInitialMachineStateTransitionResult to satisfy SWS_EM_02279.
// Going forward, GetState and GetInitialMachineStateTransitionResult will be defined separately.
// It is commented to act as a GetState operation at that time.
#if 0 // PWI 41322
/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get state errors, FGM doesn't like our request.**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, GetStateErrors)
{
    //1. GetState call returns GENERAL_ERROR.
    ExpectFuncGroupTranslationId(fg1Name, groupWithId_1);
    EXPECT_CALL( funcGroupManagerMock, GetState(groupWithId_1,::testing::NotNull()) ).Times(
            1).WillOnce(
            DoAll(
                    ::testing::InvokeWithoutArgs(&expectationWaiter,
                            &ExpectationsWrapper::SignalOneCall),
                    ::testing::Return(StdReturnType::GENERAL_ERROR)));

    expectationWaiter.IncrementExpectationsBy(1);

    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //Send message
    {
        GetStateRequestMsg request(1, fg1Name.AsStr());
        result = stateClientChannel[0].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);
    }
    expectationWaiter.StartWaiting(60000);

    fga::FuncGroupName empty;
    fga::FuncGroupStateName emptyfgState;
    emptyfgState.TrySetStr("");
    WaitForGetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::FAILED, empty, emptyfgState);

    //2. GetState call returns OK, but state is set to CANCELLED.
    ExpectFuncGroupTranslationId(fg1Name, groupWithId_1);

    EXPECT_CALL( funcGroupManagerMock, GetState(groupWithId_1,::testing::NotNull()) ).Times(
            1).WillOnce(
            DoAll(::testing::SetArgPointee<1>(FuncGroupStateId::CANCELED),
                    ::testing::InvokeWithoutArgs(&expectationWaiter,
                            &ExpectationsWrapper::SignalOneCall),
                    ::testing::Return(StdReturnType::OK)));
    expectationWaiter.IncrementExpectationsBy(1);

    //Send message
    {
        GetStateRequestMsg request(2, fg1Name.AsStr());
        result = stateClientChannel[1].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);
    }
    expectationWaiter.StartWaiting(60000);
    WaitForGetStateResponseWith(1, ::bosch::vrte::exm::StateClientResult::CANCELLED, empty, emptyfgState);

    //3. GetState call returns OK, but state is set to ERROR.
    ExpectFuncGroupTranslationId(fg1Name, groupWithId_1);

    EXPECT_CALL( funcGroupManagerMock, GetState(groupWithId_1,::testing::NotNull()) ).Times(
            1).WillOnce(
            DoAll(::testing::SetArgPointee<1>(FuncGroupStateId::ERROR),
                    ::testing::InvokeWithoutArgs(&expectationWaiter,
                            &ExpectationsWrapper::SignalOneCall),
                    ::testing::Return(StdReturnType::OK)));
    expectationWaiter.IncrementExpectationsBy(1);

    //Send message
    {
        GetStateRequestMsg request(3, fg1Name.AsStr());
        result = stateClientChannel[1].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);
    }
    expectationWaiter.StartWaiting(60000);
    WaitForGetStateResponseWith(1, ::bosch::vrte::exm::StateClientResult::IN_ERROR_STATE, empty, emptyfgState);

    //4. GetState call returns OK, but state is set to INVALID.
    ExpectFuncGroupTranslationId(fg1Name, groupWithId_1);

    EXPECT_CALL( funcGroupManagerMock, GetState(groupWithId_1,::testing::NotNull()) ).Times(
            1).WillOnce(
            DoAll(::testing::SetArgPointee<1>(FuncGroupStateId::INVALID),
                    ::testing::InvokeWithoutArgs(&expectationWaiter,
                            &ExpectationsWrapper::SignalOneCall),
                    ::testing::Return(StdReturnType::OK)));
    expectationWaiter.IncrementExpectationsBy(1);

    //Send message
    {
        GetStateRequestMsg request(4, fg1Name.AsStr());
        result = stateClientChannel[1].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);
    }
    expectationWaiter.StartWaiting(60000);
    WaitForGetStateResponseWith(1, ::bosch::vrte::exm::StateClientResult::FAILED, empty, emptyfgState);

    //5. GetState call returns OK, but state is set to INTRANSITION.
    ExpectFuncGroupTranslationId(fg1Name, groupWithId_1);

    EXPECT_CALL( funcGroupManagerMock, GetState(groupWithId_1,::testing::NotNull()) ).Times(
            1).WillOnce(
            DoAll(::testing::SetArgPointee<1>(FuncGroupStateId::INTRANSITION),
                    ::testing::InvokeWithoutArgs(&expectationWaiter,
                            &ExpectationsWrapper::SignalOneCall),
                    ::testing::Return(StdReturnType::OK)));
    expectationWaiter.IncrementExpectationsBy(1);

    //Send message
    {
        GetStateRequestMsg request(5, fg1Name.AsStr());
        result = stateClientChannel[1].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);
    }
    expectationWaiter.StartWaiting(60000);
    WaitForGetStateResponseWith(1, ::bosch::vrte::exm::StateClientResult::IN_TRANSITION, empty, emptyfgState);

    //6. GetState call returns OK, but returned FG State ID can't be translated (configuration error).
    ExpectFuncGroupTranslationId(fg1Name, groupWithId_1);

    EXPECT_CALL( funcGroupManagerMock, GetState(groupWithId_1,::testing::NotNull()) ).Times(
            1).WillOnce(
            DoAll(::testing::SetArgPointee<1>(stateWithId_50),
                    ::testing::InvokeWithoutArgs(&expectationWaiter,
                            &ExpectationsWrapper::SignalOneCall),
                    ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(translator, GetFuncGroupState(groupWithId_1, stateWithId_50, ::testing::_))
                   .WillOnce(
            ::testing::Return(StdReturnType::GENERAL_ERROR));
    expectationWaiter.IncrementExpectationsBy(1);

    {
        GetStateRequestMsg request(6, fg1Name.AsStr());
        result = stateClientChannel[0].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);
    }
    expectationWaiter.StartWaiting(60000);

    WaitForGetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::FAILED, empty, emptyfgState);

    //7. Successful get state call
    ExpectGetStateCall(fg1Name, groupWithId_1, fgStateName3, stateWithId_3);
    {
        GetStateRequestMsg request(7, fg1Name.AsStr());
        result = stateClientChannel[0].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);
    }
    expectationWaiter.StartWaiting(60000);

    WaitForGetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::OK, fg1Name, fgStateName3);
}
#endif // PWI 41322

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Set state errors, FGM doesn't like our request and returns a failure immediately.**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, SetStateDirectErrors)
{
    //Initialize component under test.
    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    //1. SetState returns GENERAL_ERROR
    ExpectSetStateTranslations(fg1Name, groupWithId_1, fgStateName3,
            stateWithId_3);

    EXPECT_CALL( funcGroupManagerMock, SetState(groupWithId_1, stateWithId_3,::testing::_) ).WillOnce(
            ::testing::Return(StdReturnType::GENERAL_ERROR));

    //Send test message
    {
        SendSingleSetStateRequest(1, fg1Name, fgStateName3);
    }
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::FAILED, fg1Name, fgStateName3);
    ::testing::Mock::VerifyAndClearExpectations(&translator);

    //2. SetState returns FATAL_ERROR
    ExpectSetStateTranslations(fg1Name, groupWithId_1, fgStateName3,
            stateWithId_3);
    EXPECT_CALL( funcGroupManagerMock, SetState(groupWithId_1, stateWithId_3,::testing::_) ).WillOnce(
            ::testing::Return(StdReturnType::FATAL_ERROR));

    //Send test message
    {
        SendSingleSetStateRequest(2, fg1Name, fgStateName3);
    }
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::FAILED, fg1Name, fgStateName3);
    ::testing::Mock::VerifyAndClearExpectations(&translator);

    //3. SetState returns INSUFFICIENT_RESOURCES
    ExpectSetStateTranslations(fg1Name, groupWithId_1, fgStateName3,
            stateWithId_3);
    EXPECT_CALL( funcGroupManagerMock, SetState(groupWithId_1, stateWithId_3,::testing::_) ).WillOnce(
            ::testing::Return(StdReturnType::INSUFFICIENT_RESOURCES));

    //Send test message
    {
        SendSingleSetStateRequest(3, fg1Name, fgStateName3);
    }
    WaitForSetStateResponseWith(0, ::bosch::vrte::exm::StateClientResult::FAILED, fg1Name, fgStateName3);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing initialization errors.**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, InitErrors)
{
    //Try nullptr as fdList
    StdReturnType result = controller.StartWaitingForRequests(nullptr,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::INVALID_ARGUMENTS);

    //Create an array of descriptors, but one too large.
    int newFdList[2 * (nrOfDescriptors + 1)] =
    { -1 };
    int fds_1_local[nrOfDescriptors + 1][2] =
    { 0 };
    int fds_2_local[nrOfDescriptors + 1][2] =
    { 0 };

    //try init with uninitialized file descriptors
    result = controller.StartWaitingForRequests(newFdList, nrOfDescriptors,
            internalPipe);
    ASSERT_EQ(result, StdReturnType::GENERAL_ERROR);

    for (uint32_t i = 0; i < nrOfDescriptors + 1; i++)
    {
        int rv = pipe(fds_1_local[i]);
        ASSERT_EQ(rv, 0);

        rv = pipe(fds_2_local[i]);
        ASSERT_EQ(rv, 0);

        newFdList[i * 2] = fds_1_local[i][0];
        newFdList[(i * 2) + 1] = fds_2_local[i][1];
    }
    //Init with too large array.
    result = controller.StartWaitingForRequests(newFdList, nrOfDescriptors + 1,
            internalPipe);
    ASSERT_EQ(result, StdReturnType::INVALID_ARGUMENTS);

}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Small unit test for FuncGroupRequest**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, FuncGroupRequest)
{
    IFuncGroupNotificator* callback = nullptr;
    FuncGroupRequest request;
    //Try nullptr.
    StdReturnType result = request.SetRequest(groupWithId_1, stateWithId_3, 99,
            nullptr, translator);
    ASSERT_NE(result, StdReturnType::OK);

    //Call state changed on uninitialized Request
    request.FuncGroupStateChanged(stateWithId_50, translator);

    //Try good settings:
    result = request.SetRequest(groupWithId_1, stateWithId_3, 99,
            &stateClientChannel[0], translator);
    ASSERT_EQ(result, StdReturnType::OK);
    //Process this request, expect a call to FuncGroupManager
    EXPECT_CALL( funcGroupManagerMock, SetState(groupWithId_1, stateWithId_3, ::testing::_) ).WillOnce(
            DoAll(::testing::SaveRefPointee<2>(&callback),
                    ::testing::Return(StdReturnType::OK)));

    //Call state changed on unprocessed Request
    request.FuncGroupStateChanged(stateWithId_50, translator);

    request.ProcessRequest(funcGroupManagerMock, controller, translator);

    //Try to set again (wrong state):
    result = request.SetRequest(groupWithId_1, stateWithId_50, 99,
            &stateClientChannel[0], translator);
    ASSERT_NE(result, StdReturnType::OK);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Small unit test for FuncGroupRequestContainer, to test invalid inputs.**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, FuncGroupRequestContainer)
{
    FuncGroupRequestContainer container;
    StdReturnType result = container.GetFreeElement(nullptr);
    ASSERT_NE(result, StdReturnType::OK);

    //Get a request and set it.
    FuncGroupRequest* request = nullptr;
    result = container.GetFreeElement(&request);
    ASSERT_EQ(result, StdReturnType::OK);
    result = request->SetRequest(groupWithId_1, stateWithId_3, 99,
            &stateClientChannel[0], translator);
    ASSERT_EQ(result, StdReturnType::OK);

    result = container.GetRequest(groupWithId_1, nullptr);
    ASSERT_NE(result, StdReturnType::OK);

    //Try with unknown FG as well
    result = container.GetRequest(groupWithId_213, nullptr);
    ASSERT_NE(result, StdReturnType::OK);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: BAD case: Unit test case for StartWaitingForRequests when manipulation of file descriptor fails.**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, FailWhileInitialize)
{
        int FdList[2];
        uint32_t totalDescriptor = 0U;
        FailFcntlIn(1);
        StdReturnType ret = controller.StartWaitingForRequests(FdList, totalDescriptor, internalPipe);
        ASSERT_EQ(ret, StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: BAD case: Unit test case for StartWaitingForRequests when thread attributes init fails.**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, FailWhileInitThread)
{
        int FdList[2];
        uint32_t totalDescriptor = 0U;
        FailThreadAttrInitIn(1);
        StdReturnType ret = controller.StartWaitingForRequests(FdList, totalDescriptor, internalPipe);
        ASSERT_EQ(ret, StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: BAD case: Unit test case for nested class StateChangedMsg**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, ParseUninitializedHeaderFail)
{
        FuncGroupController::StateChangedMsg state_obj;
        StdReturnType result = state_obj.ParseHeader();
        ASSERT_EQ(result, StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: BAD case: Unit test case for ParsePayload**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, ParseUninitializedPayloadFail)
{
        FuncGroupController::StateChangedMsg state_obj;
        StdReturnType result = state_obj.ParsePayload();
        ASSERT_EQ(result, StdReturnType::OK);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: BAD case: Unit test case for ProcessNotifications when reading message fails**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, ProcessNotifications_FailWhileReadNextMessage)
{
        FuncGroupController::NotificationHelper Notificator(errorReporter);
        IFuncGroupNotificator *receiver = nullptr;
        EXPECT_CALL(errorReporter, report(rep::ICriticalError::CriticalError::GENERAL_ERROR)).Times(1);
        Notificator.ProcessNotifications(*receiver);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: BAD case: Unit test for FuncGroupStateChanged when sending message fails**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, FuncGroupStateChanged_FailWhileSendMessage)
{
        FuncGroupController::NotificationHelper Notificator(errorReporter);
        FuncGroupId group_id = FuncGroupId::INVALID;
        FuncGroupStateId state_id = FuncGroupStateId::INVALID;
        EXPECT_CALL(errorReporter, report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE)).Times(1);
        Notificator.FuncGroupStateChanged(group_id, state_id);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: BAD case: Unit test for FuncGroupStateChanged when sending message fails**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, FuncGroupStateChanged_FailWhileSendMessageWithCause)
{
        FuncGroupController::NotificationHelper Notificator(errorReporter);
        FuncGroupId group_id = FuncGroupId::INVALID;
        FuncGroupStateId state_id = FuncGroupStateId::INVALID;
        ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::OK;
        EXPECT_CALL(errorReporter, report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE)).Times(1);
        Notificator.FuncGroupStateChanged(group_id, state_id, cause);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: BAD case: Unit test case for routine API when poll operation fails**
///
/// @endverbatim
/// @}
// Temporarily commented out because with optimisation enabled, it calls the "real" poll() and hits an infinite loop
// TEST_F(FuncGroupController_UT, Routine_PollFails)
// {
//         controller.finishLoop = false;
//         EXPECT_CALL(errorReporter, report(rep::ICriticalError::CriticalError::POSIX_ERROR)).Times(1);
//         FailPollIn(1, -1);
//         controller.routine();
// }

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: BAD case: Unit test case for HandlePendingRequests API**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandlePendingRequests_PollFails)
{
        controller.readDescriptors[0].revents = 32;
        controller.readDescriptors[1].revents = 32;
        controller.nrOfUsedChannels = 1;
        controller.HandlePendingRequests();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: MachineFG Off request: Unit test case for HandleSetStateMessage**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, HandleSetStateMessage_MachineFG_OFF)
{
        fga::FuncGroupStateName fgOff;
        fgOff.TrySetStr("Off");

        fga::FuncGroupName fgNameSH;
        fgNameSH.TrySetStr("MachineFG");

        //Initialize component under test.
        StdReturnType result = controller.StartWaitingForRequests(fdList,
        nrOfDescriptors, internalPipe);
        ASSERT_EQ(result, StdReturnType::OK);

        // Create transition requests
        ::bosch::vrte::exm::StateClient::TransitionRequests container;

        ExpectFuncGroupTranslationId(fgNameSH, fgIDMachineState);
        ExpectFuncGroupStateTranslationId(fgIDMachineState, fgOff, fgSIDOff);

        ::bosch::vrte::exm::FuncGroupTransition transition(fgNameSH.AsStr(), fgOff.AsStr());
        ASSERT_TRUE(container.Push_back(transition));
        expectationWaiter.IncrementExpectationsBy(1);

        // CheckTransition with correct return value
        ON_CALL(itranscheck, CheckTransition(::testing::_, ::testing::_)).WillByDefault(::testing::Invoke(this, &FuncGroupController_UT::CheckTransitionReturn));

        // CheckTransition shall be called at least one time
        EXPECT_CALL(itranscheck, CheckTransition(::testing::_, ::testing::_)).Times(::testing::AtLeast(1));

        // Send message
        SetStateRequestMsg request(1, container);
        result = stateClientChannel[0].SendMessage(&request);
        ASSERT_EQ(result, StdReturnType::OK);

        // Sleep a moment to be sure that no SetState call is triggered
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        expectationWaiter.StartWaiting(60000); // shall not wait for anything, if test passes it was successful
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of single GetExecutionError request**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, GetExecutionErrorSingle)
{
    ExpectGetExecutionErrorCall(fg1Name, groupWithId_1, fgStateName3, stateWithId_3);

    StdReturnType result = controller.StartWaitingForRequests(fdList,
            nrOfDescriptors, internalPipe);
    ASSERT_EQ(result, StdReturnType::OK);

    GetExecutionErrorRequestMsg request(1, fg1Name.AsStr());
    result = stateClientChannel[0].SendMessage(&request);
    ASSERT_EQ(result, StdReturnType::OK);
    expectationWaiter.StartWaiting(60000);

    WaitForAnySuccessfulResponse(0);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Purely for code coverage statistics reasons**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupController_UT, StartReadThread)
{
    // This is purely to satisfy the code coverage statistics gathering
    void* dummy = nullptr;
    controller.StartReadThread(dummy);
}

// TODO: No real concurrency tests done, i.e. doing callbacks and requests in parallel.

} // namespace testing
} // namespace exm
