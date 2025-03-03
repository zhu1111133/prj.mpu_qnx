//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/triggerinoutwrapper_UT/triggerinoutwrapper_UT.cpp
/// @brief     triggerinoutwrapper_UT Unit Tests
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH

#include <gtest/gtest.h>

#include "ara/core/core_error_domain.h"

#include "ara/sm/mock/mock_ctriggerinout.h"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"

#define private public
#include "triggerinoutwrapper.hpp"
#undef private

#include <condition_variable>
#include <mutex>
#include <thread>

using ::testing::_;
using ::testing::DoAll;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
using ::testing::SaveArg;
using ::testing::SetArgReferee;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// Notes on testing all used CTriggerInOutWrapper template parameters in order to
/// fulfill safety requirements:
///     The first parameter is used with two different classes in the code:
///       1. TriggerInOut_StateMachineStateSkeleton
///       2. TriggerInOut_StateDefaultFGSkeleton
///     It's impractical for us to test the CTriggerInOutWrapper class without
///     the CMockTriggerInOut class. Since it has the same interface as the two used
///     classes we only use our mock.
///
///     The second and third template parameters are only ever beeing used with
///     ara::sm::FunctionGroupStateResultType and ara::sm::FunctionGroupStateType
///     which are the same types we use for our UT.

using CTriggerInOutWrapperTest_t = CTriggerInOutWrapper<ara::sm::mock::skeleton::CMockTriggerInOut,
                                                        ara::sm::FunctionGroupStateResultType,
                                                        ara::sm::FunctionGroupStateType>;
// Instantiation of template class with ara::com skeleton mock class
template class CTriggerInOutWrapper<ara::sm::mock::skeleton::CMockTriggerInOut,
                                    ara::sm::FunctionGroupStateResultType,
                                    ara::sm::FunctionGroupStateType>;
namespace testing
{

// Test class
class CTriggerInOutWrapperTest : public ::testing::Test
{
public:
protected:
    void SetUp() override
    {
        ara::com::InstanceIdentifier identifier("1");
        auto skeletonInstance = std::make_unique<ara::sm::mock::skeleton::CMockTriggerInOut>(identifier);
        m_skeletonInstance    = skeletonInstance.get();
        ara::core::Result<void> result;

        EXPECT_CALL(m_eh, intRegisterAtEventHandler).Times(1);
        EXPECT_CALL(m_eh, intRemoveClientAtEventHandler).Times(1);

        EXPECT_CALL(m_skeletonInstance->Notifier, Update(_)).Times(1);
        EXPECT_CALL(m_skeletonInstance->Trigger, Update(_)).Times(1);
        EXPECT_CALL(m_skeletonInstance->Notifier, RegisterGetHandler(_))
            .WillOnce(::testing::DoAll(::testing::SaveArg<0>(&m_registeredGetHandler), Return(result)));
        EXPECT_CALL(m_skeletonInstance->Trigger, RegisterSetHandler(_))
            .WillOnce(::testing::DoAll(::testing::SaveArg<0>(&m_registeredSetHandler), Return(result)));
        EXPECT_CALL(*m_skeletonInstance, OfferService()).Times(1);
        EXPECT_CALL((m_configManager), getStmConfigParameter(_, _, _, _)).Times(1).WillOnce(Return(true));

        m_triggerInOut = std::make_shared<CTriggerInOutWrapperTest_t>(
            m_eh, m_configManager, "Test_FG", std::move(skeletonInstance), "PLUGIN_TRIGGER_INOUT_WRAPPER");

        std::vector<uint64_t> fgmEvents;
        fgmEvents.push_back(EV_FGM_SET_FG_STATE_SUCCESS);
        fgmEvents.push_back(EV_FGM_SET_FG_STATE_FAIL);
        fgmEvents.push_back(EV_FGM_SET_FG_STATE_INVALID);
        m_triggerInOut->configureSupportedEvents(std::move(fgmEvents));

        ecucfg::FunctionGroupInfo dataFGInfo{"Test_FG", "On", {{"On"}, {"Off"}}, {}, true};
        m_triggerInOut->configureFGDataInfo(dataFGInfo);
    }

    virtual void TearDown(void)
    {
        m_triggerInOut = nullptr;
    }

    testing::CMockEventHandler                  m_eh;
    std::shared_ptr<CTriggerInOutWrapperTest_t> m_triggerInOut;
    ecucfg::testing::CMockConfigManager         m_configManager;

    // We have to store a raw pointer, because the unique ptr is moved to CMockTriggerInOut
    ara::sm::mock::skeleton::CMockTriggerInOut* m_skeletonInstance = nullptr;

    std::function<ara::core::Future<ara::sm::FunctionGroupStateResultType>()> m_registeredGetHandler;
    std::function<ara::core::Future<ara::sm::FunctionGroupStateType>(const ara::sm::FunctionGroupStateType&)>
        m_registeredSetHandler;
};

// Define the match operator to compare the Notifier result structures
MATCHER_P(EqNotifyRes, other, "Equality matcher for notifyresult struct")
{
    return ((arg.FGError == other.FGError) && (arg.FGStateinResult == other.FGStateinResult));
}

/// <dt>Description</dt><dd>Test correct behaviour on alive token event.</dd>
/// <dt>Expected result</dt><dd>Expectation: EV_SH_ALIVE_TOKEN_RESPONSE sent to EH.</dd>
TEST_F(CTriggerInOutWrapperTest, aliveSupervision_responseTokenSent)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, std::string("PLUGIN_TRIGGER_INOUT_WRAPPER"))).Times(1);
    m_triggerInOut->handleEvent(EV_SH_ALIVE_TOKEN, std::string());
}

/// <dt>Description</dt><dd>Test for sending trigger to set state "On" by using data field</dd>
/// <dt>Expected result</dt><dd>Expectation: Correct event is triggered for setting the "On" state.</dd>
TEST_F(CTriggerInOutWrapperTest, setStateOn_sendOnEventUsingDataFieldToEventHandler)
{
    // Event to set state "On" should be triggered
    EXPECT_CALL(m_eh,
                acceptEvent(EV_EH_SET_FG_STATE, std::string("Test_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);

    const ara::sm::FunctionGroupStateType state{"On"};
    auto                                  setStateFuture = m_triggerInOut->handleSet(state);
    ASSERT_EQ(state, setStateFuture.get());
}

/// <dt>Description</dt><dd>Test for sending a status change notification from FGM using field data</dd>
/// <dt>Expected result</dt><dd>Expectation: ARA com client is notified of the successful state change.</dd>
TEST_F(CTriggerInOutWrapperTest, stateSetUsingDataFieldSuccessfully_sendNotification)
{
    // Status change result
    ara::sm::FunctionGroupStateResultType result;
    result.FGError         = ara::sm::FunctionGroupStateErrorSet::kSuccess;
    result.FGStateinResult = {"On"};
    EXPECT_CALL(m_skeletonInstance->Notifier, Update(EqNotifyRes(result))).Times(1);

    EXPECT_CALL(m_eh,
                acceptEvent(EV_EH_SET_FG_STATE, std::string("Test_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);

    const ara::sm::FunctionGroupStateType state{"On"};
    m_triggerInOut->handleSet(state);
    m_triggerInOut->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                                std::string("Test_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On");
}

/// <dt>Description</dt><dd>Test for sending a status change notification from FGM using field data and get failed
/// result</dd> <dt>Expected result</dt><dd>Expectation: ARA com client is notified of the failed state change.</dd>
TEST_F(CTriggerInOutWrapperTest, stateSetFailedUsingDataField_sendNotification)
{
    // Status change result
    ara::sm::FunctionGroupStateResultType result;
    result.FGError         = ara::sm::FunctionGroupStateErrorSet::kFailed;
    result.FGStateinResult = {"On"};
    EXPECT_CALL(m_skeletonInstance->Notifier, Update(EqNotifyRes(result))).Times(1);

    EXPECT_CALL(m_eh,
                acceptEvent(EV_EH_SET_FG_STATE, std::string("Test_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);

    const ara::sm::FunctionGroupStateType state{"On"};
    m_triggerInOut->handleSet(state);
    m_triggerInOut->handleEvent(EV_FGM_SET_FG_STATE_FAIL,
                                std::string("Test_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On");
}

/// <dt>Description</dt><dd>Test for getter function of the Notifier field.</dd>
/// <dt>Expected result</dt><dd>This test sets up the default state and then requests to Get the current state using the
/// Get() of Notifier field.</dd>
TEST_F(CTriggerInOutWrapperTest, getCurrentState_sendsCurrentStateInfo)
{
    auto stateResultFuture = m_triggerInOut->handleGet();
    auto stateResult       = stateResultFuture.get();

    EXPECT_EQ(stateResult.FGError, ara::sm::FunctionGroupStateErrorSet::kSuccess);
    EXPECT_EQ(stateResult.FGStateinResult, ara::sm::FunctionGroupStateType("Off"));

    m_triggerInOut->setDefaultFunctionGroupState("Foo");

    stateResultFuture = m_triggerInOut->handleGet();
    stateResult       = stateResultFuture.get();

    EXPECT_EQ(stateResult.FGError, ara::sm::FunctionGroupStateErrorSet::kSuccess);
    EXPECT_EQ(stateResult.FGStateinResult, ara::sm::FunctionGroupStateType("Foo"));
}

/// <dt>Description</dt><dd>Test for sending trigger to an invalid state.</dd>
/// <dt>Expected result</dt><dd>Expectation: No event is triggered and error is notified</dd>
TEST_F(CTriggerInOutWrapperTest, setInvalidState_checkInvalidStateFromFGInfo_noEventIsTriggered)
{
    // Status change result
    ara::sm::FunctionGroupStateResultType result;
    result.FGError         = ara::sm::FunctionGroupStateErrorSet::kInvalid;
    result.FGStateinResult = {"Standby"};
    EXPECT_CALL(m_skeletonInstance->Notifier, Update(EqNotifyRes(result))).Times(1);

    // "On" state is not configured. No event will be triggered and result is sent with error code = kInvalid
    const ara::sm::FunctionGroupStateType state{"Standby"};

    auto setStateFuture = m_triggerInOut->handleSet(state);
    auto stateRet       = setStateFuture.get();

    ASSERT_EQ(state, stateRet);
}

/// <dt>Description</dt><dd>Test for sending trigger to set to current state.</dd>
/// <dt>Expected result</dt><dd>Expectation: No event is triggered and success notification sent</dd>
TEST_F(CTriggerInOutWrapperTest, setSameState_NoEventTriggered)
{
    // Status change result
    ara::sm::FunctionGroupStateResultType result;
    result.FGError         = ara::sm::FunctionGroupStateErrorSet::kSuccess;
    result.FGStateinResult = {"Off"};
    EXPECT_CALL(m_skeletonInstance->Notifier, Update(EqNotifyRes(result))).Times(1);

    EXPECT_CALL(m_eh,
                acceptEvent(EV_EH_SET_FG_STATE, std::string("Test_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Off"))
        .Times(0);

    // Current state is "Off". No event is triggered and a success notification is sent
    const ara::sm::FunctionGroupStateType state{"Off"};

    auto setStateFuture = m_triggerInOut->handleSet(state);
    auto stateRet       = setStateFuture.get();

    ASSERT_EQ(state, stateRet);
}

/// <dt>Description</dt><dd>Test for sending trigger to set state "On" but no response from FGM.</dd>
/// <dt>Expected result</dt><dd>Expectation: A notification of transition failed is sent after timeout.</dd>
TEST_F(CTriggerInOutWrapperTest, triggerSetStateOn_responseSendAfterTimeout)
{
    // Status change result
    ara::sm::FunctionGroupStateResultType result;
    result.FGError         = ara::sm::FunctionGroupStateErrorSet::kFailed;  // A failed notification is expected
    result.FGStateinResult = "On";

    std::condition_variable condition;
    std::mutex              mutex;
    bool                    updateReceived{false};
    ara::core::Result<void> updateResult;

    EXPECT_CALL(m_skeletonInstance->Notifier, Update(EqNotifyRes(result)))
        .WillOnce(::testing::DoAll(InvokeWithoutArgs([&]() {
                                       std::unique_lock<std::mutex> lock(mutex);
                                       updateReceived = true;
                                       lock.unlock();
                                       condition.notify_all();
                                   }),
                                   Return(updateResult)));

    // Reduce timeout duration in order to speed up the test.
    m_triggerInOut->setResponseTimeoutDuration(std::chrono::milliseconds(50));

    // Event to set state "On" should be triggered
    EXPECT_CALL(m_eh,
                acceptEvent(EV_EH_SET_FG_STATE, std::string("Test_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);

    const ara::sm::FunctionGroupStateType state{"On"};

    auto setStateFuture = m_triggerInOut->handleSet(state);
    auto stateRet       = setStateFuture.get();

    std::unique_lock<std::mutex> lock(mutex);
    condition.wait_for(lock, std::chrono::seconds(5), [&]() { return updateReceived; });

    ASSERT_EQ(state, stateRet);
}

/// <dt>Description</dt><dd>Test for triggering a miscellaneous event.</dd>
/// <dt>Expected result</dt><dd>Expectation: Event is translated and forwarded as per configuration.</dd>
TEST_F(CTriggerInOutWrapperTest, miscEventConfigured_eventForwardedToEh)
{
    std::map<uint64_t, uint64_t> miscEventsMap = {{0x104FFFF0000100EF, 0x104FFFF0000100FF}};
    m_triggerInOut->configureMiscEvents(std::move(miscEventsMap));

    // Event mapped as per misc event config is expected
    EXPECT_CALL(m_eh, acceptEvent(0x104FFFF0000100FF, _)).Times(1);

    m_triggerInOut->handleEvent(0x104FFFF0000100EF, "");
}

/// <dt>Description</dt><dd>Test for triggering an unsupported event.</dd>
/// <dt>Expected result</dt><dd>Expectation: Event is not translated and forwarded.</dd>
TEST_F(CTriggerInOutWrapperTest, unsupportedEventReceived_eventNotForwardedToEh)
{
    // no configuration -> no event forwarding
    EXPECT_CALL(m_eh, acceptEvent(_, _)).Times(0);
    m_triggerInOut->handleEvent(0x104FFFF0000100EF, "");
}

/// <dt>Description</dt><dd>Test for triggering a miscellaneous event from acceptEventFromEh().</dd>
/// <dt>Expected result</dt><dd>Expectation: Event is translated and forwarded as per configuration.</dd>
TEST_F(CTriggerInOutWrapperTest, acceptEventFromEh_eventForwardedToEh)
{
    std::map<uint64_t, uint64_t> miscEventsMap = {{0x104FFFF0000100EF, 0x104FFFF0000100FF}};
    m_triggerInOut->configureMiscEvents(std::move(miscEventsMap));

    // Event mapped as per misc event config is expected
    EXPECT_CALL(m_eh, acceptEvent(0x104FFFF0000100FF, _)).Times(1);

    m_triggerInOut->acceptEventFromEh(0x104FFFF0000100EF, "");
}

/// <dt>Description</dt><dd>Test the case event handler registration is not successful.</dd>
/// <dt>Expected result</dt><dd>Observe trace about the error.</dd>
TEST(CTriggerInOutWrapperTest_Bare, initialize_eventHandlerRegistrationFails_expectATrace)
{
    ara::com::InstanceIdentifier identifier("1");
    auto skeletonInstance = std::make_unique<ara::sm::mock::skeleton::CMockTriggerInOut>(identifier);

    EXPECT_CALL(skeletonInstance->Notifier, Update(_)).Times(1);
    EXPECT_CALL(skeletonInstance->Trigger, Update(_)).Times(1);
    EXPECT_CALL(skeletonInstance->Notifier, RegisterGetHandler(_)).Times(1);
    EXPECT_CALL(skeletonInstance->Trigger, RegisterSetHandler(_)).Times(1);
    EXPECT_CALL(*skeletonInstance, OfferService()).Times(1);

    // registration fails
    testing::CMockEventHandler          eh;
    ecucfg::testing::CMockConfigManager configManager;
    EXPECT_CALL(eh, intRegisterAtEventHandler).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(eh, intRemoveClientAtEventHandler).Times(1);
    EXPECT_CALL((configManager), getStmConfigParameter(_, _, _, _)).Times(1).WillOnce(Return(true));

    stm::testing::CCaptureTraces traces;

    // Create test object
    CTriggerInOutWrapperTest_t triggerInOut(eh, configManager, "Test_FG", std::move(skeletonInstance),
                                            "PLUGIN_TRIGGER_INOUT_WRAPPER");

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug, "Failed to register interface at EH"));
}

/// <dt>Description</dt><dd>Test the case event handler registration is not successful.</dd>
/// <dt>Expected result</dt><dd>Observe trace about the error.</dd>
TEST(CTriggerInOutWrapperTest_Bare, initialize_OfferServiceFails_expectATrace)
{
    ara::com::InstanceIdentifier identifier("1");
    auto skeletonInstance = std::make_unique<ara::sm::mock::skeleton::CMockTriggerInOut>(identifier);

    EXPECT_CALL(skeletonInstance->Notifier, Update(_)).Times(1);
    EXPECT_CALL(skeletonInstance->Trigger, Update(_)).Times(1);
    EXPECT_CALL(skeletonInstance->Notifier, RegisterGetHandler(_)).Times(1);
    EXPECT_CALL(skeletonInstance->Trigger, RegisterSetHandler(_)).Times(1);

    // OfferService fails.
    ara::core::Result<void> expectedResultError(ara::core::CoreErrc::kInvalidArgument);
    EXPECT_CALL(*skeletonInstance, OfferService()).WillOnce(Return(expectedResultError));

    testing::CMockEventHandler          eh;
    ecucfg::testing::CMockConfigManager configManager;
    EXPECT_CALL(eh, intRegisterAtEventHandler).Times(1);
    EXPECT_CALL(eh, intRemoveClientAtEventHandler).Times(1);
    EXPECT_CALL((configManager), getStmConfigParameter(_, _, _, _)).Times(1).WillOnce(Return(false));

    stm::testing::CCaptureTraces traces;

    // Create test object
    CTriggerInOutWrapperTest_t triggerInOut(eh, configManager, "Test_FG", std::move(skeletonInstance),
                                            "PLUGIN_TRIGGER_INOUT_WRAPPER");

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "OfferService failed"));
}
/// <dt>Description</dt><dd>Test response timeout duration is retrived from config succesfully</dd>
/// <dt>Expected result</dt><dd>Observe trace about the error.</dd>
TEST(CTriggerInOutWrapperTest_Bare, initialize_eventHandlerRegistrationFails_expectATrace___)
{
    ara::com::InstanceIdentifier identifier("1");
    auto skeletonInstance = std::make_unique<ara::sm::mock::skeleton::CMockTriggerInOut>(identifier);

    EXPECT_CALL(skeletonInstance->Notifier, Update(_)).Times(1);
    EXPECT_CALL(skeletonInstance->Trigger, Update(_)).Times(1);
    EXPECT_CALL(skeletonInstance->Notifier, RegisterGetHandler(_)).Times(1);
    EXPECT_CALL(skeletonInstance->Trigger, RegisterSetHandler(_)).Times(1);
    EXPECT_CALL(*skeletonInstance, OfferService()).Times(1);

    // registration fails
    testing::CMockEventHandler          eh;
    ecucfg::testing::CMockConfigManager configManager;
    EXPECT_CALL(eh, intRegisterAtEventHandler).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(eh, intRemoveClientAtEventHandler).Times(1);
    EXPECT_CALL((configManager), getStmConfigParameter(_, ecucfg::FGM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME, _, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<0>("1234"), Return(true)));

    CTriggerInOutWrapperTest_t triggerInOut(eh, configManager, "Test_FG", std::move(skeletonInstance),
                                            "PLUGIN_TRIGGER_INOUT_WRAPPER");

    EXPECT_EQ(triggerInOut.m_responseTimeoutDuration, static_cast<std::chrono::milliseconds>(1234000U));
}

/// <dt>Description</dt><dd>Test constructor result when having error in notify update and resiger handler</dd>
/// passed.</dd> <dt>Expected result</dt><dd>Service is offer</dd>
TEST(CTriggerInOutWrapperTest_Bare, constructor_withNotifyAndRegisterHandlerError)
{
    ara::com::InstanceIdentifier identifier("1");
    auto skeletonInstance = std::make_unique<ara::sm::mock::skeleton::CMockTriggerInOut>(identifier);

    EXPECT_CALL(skeletonInstance->Notifier, Update(_))
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    EXPECT_CALL(skeletonInstance->Trigger, Update(_))
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    EXPECT_CALL(skeletonInstance->Notifier, RegisterGetHandler(_))
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    EXPECT_CALL(skeletonInstance->Trigger, RegisterSetHandler(_))
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    EXPECT_CALL(*skeletonInstance, OfferService()).Times(1);

    // registration fails
    testing::CMockEventHandler          eh;
    ecucfg::testing::CMockConfigManager configManager;
    EXPECT_CALL(eh, intRegisterAtEventHandler).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(eh, intRemoveClientAtEventHandler).Times(1);
    EXPECT_CALL((configManager), getStmConfigParameter(_, ecucfg::FGM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME, _, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<0>("1234"), Return(true)));

    CTriggerInOutWrapperTest_t triggerInOut(eh, configManager, "Test_FG", std::move(skeletonInstance),
                                            "PLUGIN_TRIGGER_INOUT_WRAPPER");

    EXPECT_EQ(triggerInOut.m_responseTimeoutDuration, static_cast<std::chrono::milliseconds>(1234000U));
}

/// <dt>Description</dt><dd>Test requesting two consecutive state update without any respone</dd>
/// <dt>Expected result</dt><dd>Expectation: Only first request triggers an event.</dd>
TEST_F(CTriggerInOutWrapperTest, setStateWhenAnotherRequestIsActive_noEventTriggered)
{
    {
        // Event to set state "On" should be triggered
        EXPECT_CALL(m_eh,
                    acceptEvent(EV_EH_SET_FG_STATE, std::string("Test_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
            .Times(1);

        const ara::sm::FunctionGroupStateType state{"On"};
        auto                                  setStateFuture = m_triggerInOut->handleSet(state);  // create a request
        auto                                  stateRet       = setStateFuture.get();

        ASSERT_EQ(state, stateRet);
    }

    {
        // Since another request is active, no event is fired
        EXPECT_CALL(m_eh, acceptEvent(_, _)).Times(0);

        const ara::sm::FunctionGroupStateType state{"Off"};

        stm::testing::CCaptureTraces traces;

        auto setStateFuture = m_triggerInOut->handleSet(state);  // another request is active

        EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug, "Previous request already in progress"));

        auto stateRet = setStateFuture.get();

        ASSERT_EQ(state, stateRet);
    }
}

/// <dt>Description</dt><dd>Test registered get handler function</dd>
/// <dt>Expected result</dt><dd>State is read successfully</dd>
TEST_F(CTriggerInOutWrapperTest, callRegisteredGetHandlerFunction_readStateSuccessfully)
{
    EXPECT_NE(m_registeredGetHandler, nullptr);
    if (m_registeredGetHandler)
    {
        auto stateResultFuture = m_registeredGetHandler();
        auto stateResult       = stateResultFuture.get();
        EXPECT_EQ(stateResult.FGError, ara::sm::FunctionGroupStateErrorSet::kSuccess);
        EXPECT_EQ(stateResult.FGStateinResult, ara::sm::FunctionGroupStateType("Off"));
    }
}

/// <dt>Description</dt><dd>Test registered set handler function</dd>
/// <dt>Expected result</dt><dd>State is set successfully</dd>
TEST_F(CTriggerInOutWrapperTest, callRegisteredSetHandlerFunction_stateIsSetSuccessfully)
{
    // Event to set state "On" should be triggered
    EXPECT_CALL(m_eh,
                acceptEvent(EV_EH_SET_FG_STATE, std::string("Test_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);

    EXPECT_NE(m_registeredSetHandler, nullptr);
    if (m_registeredSetHandler)
    {
        const ara::sm::FunctionGroupStateType state{"On"};
        auto                                  setStateFuture = m_registeredSetHandler(state);  // create a request
        auto                                  stateRet       = setStateFuture.get();

        ASSERT_EQ(state, stateRet);
    }
}

/// <dt>Description</dt><dd>Test configureEventToErrorCode() by overriding initial mapping and then sending a known
/// event</dd> <dt>Expected result</dt><dd>Expectation: ARA com client is notified according to new event error code
/// mapping.</dd>
TEST_F(CTriggerInOutWrapperTest, configureEventToErrorCode_changeMapping_notifyWithNewMapping)
{
    const uint64_t event             = EV_FGM_SET_FG_STATE_SUCCESS;
    const auto     expectedErrorCode = ara::sm::FunctionGroupStateErrorSet::kDelay;

    // Status change result
    ara::sm::FunctionGroupStateResultType result;
    result.FGError         = expectedErrorCode;  // new error code
    result.FGStateinResult = {"On"};
    EXPECT_CALL(m_skeletonInstance->Notifier, Update(EqNotifyRes(result))).Times(1);

    // change mapping
    m_triggerInOut->configureEventToErrorCode(eventToErrorCode_t{{event, expectedErrorCode}});

    EXPECT_CALL(m_eh,
                acceptEvent(EV_EH_SET_FG_STATE, std::string("Test_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);

    m_triggerInOut->handleSet(ara::sm::FunctionGroupStateType("On"));
    m_triggerInOut->handleEvent(event, std::string("Test_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On");
}

/// <dt>Description</dt><dd>Test notifyResult() when input data is empty.</dd>
/// <dt>Expected result</dt><dd>Result is not notified</dd>
TEST_F(CTriggerInOutWrapperTest, emptyData_noNotification)
{
    stm::testing::CCaptureTraces traces;

    m_triggerInOut->notifyResult(EV_FGM_SET_FG_STATE_SUCCESS, "");

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug, "is skipped because data field of event is empty"));
}

/// <dt>Description</dt><dd>Test notifyResult() when input data format is wrong.</dd>
/// <dt>Expected result</dt><dd>Result is not notified</dd>
TEST_F(CTriggerInOutWrapperTest, wrongDataFormat_noNotification)
{
    stm::testing::CCaptureTraces traces;

    m_triggerInOut->notifyResult(EV_FGM_SET_FG_STATE_SUCCESS, "wrongDataFormat");

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Could not parse data"));
}

/// <dt>Description</dt><dd>Test notifyResult() when input data contains wrong FG name.</dd>
/// <dt>Expected result</dt><dd>Result is not notified</dd>
TEST_F(CTriggerInOutWrapperTest, fgNameMismatch_noNotification)
{
    stm::testing::CCaptureTraces traces;

    m_triggerInOut->notifyResult(EV_FGM_SET_FG_STATE_SUCCESS,
                                 std::string("Wrong_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On");

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug, "is skipped"));
}

/// <dt>Description</dt><dd>Test notifyResult() when unknown event is passed.</dd>
/// <dt>Expected result</dt><dd>Result is not notified</dd>
TEST_F(CTriggerInOutWrapperTest, unknownEvent_noNotification)
{
    stm::testing::CCaptureTraces traces;

    uint64_t event = 0x104FFFF0000100EF;
    m_triggerInOut->notifyResult(event, std::string("Test_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On");

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug, "cannot map event to error code"));
}

/// <dt>Description</dt><dd>Test notifyResult() and configureEventToErrorCode() when unknown event is passed.</dd>
/// <dt>Expected result</dt><dd>Result is not notified</dd>
TEST_F(CTriggerInOutWrapperTest, configureEventToErrorCode_removeKnownEvent_sendRemovedEvent_noNotification)
{
    stm::testing::CCaptureTraces traces;
    const uint64_t               event = EV_FGM_SET_FG_STATE_SUCCESS;
    auto mapFGMSetEventToErrorCode     = g_mapFGMSetEventToErrorCode;  // copy global map which is initially being used

    EXPECT_EQ(mapFGMSetEventToErrorCode.count(event), 1U);
    mapFGMSetEventToErrorCode.erase(event);  // remove an event from it
    EXPECT_EQ(mapFGMSetEventToErrorCode.count(event), 0U);

    m_triggerInOut->configureEventToErrorCode(std::move(mapFGMSetEventToErrorCode));  // configure with new map

    m_triggerInOut->notifyResult(event, std::string("Test_FG") + FUNCTION_GROUP_STATE_ADD_DELIMITER +
                                            "On");  // removed event is unkown now

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug, "cannot map event to error code"));
}

/// <dt>Description</dt><dd>Test notifyResult() and configureEventToErrorCode() when the wrong amount of FGs are
/// passed.</dd> <dt>Expected result</dt><dd>Result is not notified</dd>
TEST_F(CTriggerInOutWrapperTest, sendWrongFGCount_noNotificationAndErrorTrace)
{
    stm::testing::CCaptureTraces traces;

    // no FG given
    m_triggerInOut->notifyResult(EV_FGM_SET_FG_STATE_SUCCESS,
                                 std::string("") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On");

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Expected one FG. Received 0"));

    // too many FGs given
    m_triggerInOut->notifyResult(EV_FGM_SET_FG_STATE_SUCCESS, std::string("FG1") + FUNCTION_GROUP_LIST_DELIMITER +
                                                                  "FG2" + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On");

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Expected one FG. Received 2"));
}

}  // namespace testing
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
