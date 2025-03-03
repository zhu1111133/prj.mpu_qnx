//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/statemachineservice_CT/statemachineservice_CT.cpp
/// @brief     Component tests for StateMachineServiceImpl
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#include <gtest/gtest.h>

#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"

#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "helper/eh_client_receiver.hpp"

#define protected public
#include "external_interfaces/state_machine_service/state_machine_service_impl.cpp"
#include "external_interfaces/state_machine_service/state_machine_service_interface_impl.cpp"
#undef protected

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::eh;

using ::testing::AtLeast;
using ::testing::Return;

/// @brief NetworkStateProxyImpl test class
class CStateMachineServiceImpl_Test : public StateManagementTest
{
public:
    CStateMachineServiceImpl_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        m_ecucfg.reloadEcuCfg();
        m_eh      = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_ecucfg, m_eventNames, m_persistency);
        smsHelper = std::make_shared<StateMachineServiceProjectHelper>(*m_eh);
        m_eh->run();
        m_eh->runExternalInterfaces();
    }

    void TearDown() override
    {
        m_eh->stop();
        m_sms.reset();
        StateManagementTest::TearDown();
    }

protected:
    std::shared_ptr<eh::CEventHandlerProject>         m_eh;
    std::shared_ptr<StateMachineServiceImpl>          m_sms;
    ecucfg::CConfigManagerProject                     m_ecucfg;
    std::shared_ptr<StateMachineServiceProjectHelper> smsHelper;
    pluginmanager::CPluginManager                     m_plugins;
    eh::CEventNames                                   m_eventNames;
    persistency::CIPersistencyHandlerMockDelegate     m_persistency;
};

/// <dt>Description</dt><dd>Test Receive Success</dd>
/// <dt>Expected result</dt><dd>Expect SMS to send EV_EH_SET_SM_STATE event and receive Success response</dd>
TEST_F(CStateMachineServiceImpl_Test, testSMSSendEventAndReceiveSuccess)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());
    m_sms = std::make_shared<StateMachineServiceImpl>(*m_eh, m_ecucfg);

    smsHelper->registerToEh();

    EXPECT_TRUE(smsHelper->m_ehRegistration);
    smsHelper->m_requestStateExpectedResponse = 0U;
    EXPECT_EQ(m_sms->m_skeletons.size(), 0);

    smsHelper->sendStartEvent("Controller;start");
    EXPECT_TRUE(smsHelper->waitForStartStateMachine(std::chrono::milliseconds(300)));

    EXPECT_EQ(m_sms->m_skeletons.begin()->second->m_serviceInstanceId, 64555);

    auto promiseValue = m_sms->m_skeletons.begin()->second->RequestState(54321);

    EXPECT_TRUE(smsHelper->waitForCondition(std::chrono::milliseconds(300)));
    EXPECT_EQ(smsHelper->m_requested_event, EV_EH_SET_SM_STATE);
    EXPECT_STREQ(smsHelper->m_event_data.c_str(), "Controller;54321");
    EXPECT_EQ(promiseValue.get().stmerror, 0U);
    EXPECT_EQ(m_sms->m_skeletons.size(), 1);
}

/// <dt>Description</dt><dd>Test Receive Failed Invalid Value</dd>
/// <dt>Expected result</dt><dd>Expect SMS to send EV_EH_SET_SM_STATE event and receive Failed Invalid Value
/// response</dd>
TEST_F(CStateMachineServiceImpl_Test, testSMSSendEventAndReceiveFailedInvalidValue)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());
    m_sms = std::make_shared<StateMachineServiceImpl>(*m_eh, m_ecucfg);

    smsHelper->registerToEh();

    EXPECT_TRUE(smsHelper->m_ehRegistration);
    smsHelper->m_requestStateExpectedResponse = 10U;

    smsHelper->sendStartEvent("Controller;start");
    EXPECT_TRUE(smsHelper->waitForStartStateMachine(std::chrono::milliseconds(300)));

    auto promiseValue = m_sms->m_skeletons.begin()->second->RequestState(54321);

    EXPECT_TRUE(smsHelper->waitForCondition(std::chrono::milliseconds(300)));
    EXPECT_EQ(smsHelper->m_requested_event, EV_EH_SET_SM_STATE);
    EXPECT_EQ(smsHelper->m_event_data, "Controller;54321");
    EXPECT_EQ(promiseValue.get().stmerror, 10U);
}

/// <dt>Description</dt><dd>Test Receive Failed Transitiom Not Allowed</dd>
/// <dt>Expected result</dt><dd>Expect SMS to send EV_EH_SET_SM_STATE event and receive Failed Transition Not Allowed
/// response</dd>
TEST_F(CStateMachineServiceImpl_Test, testSMSSendEventAndReceiveFailedTransitionNotAllowed)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());
    m_sms = std::make_shared<StateMachineServiceImpl>(*m_eh, m_ecucfg);

    smsHelper->registerToEh();

    EXPECT_TRUE(smsHelper->m_ehRegistration);
    smsHelper->m_requestStateExpectedResponse = 11U;

    smsHelper->sendStartEvent("Controller;start");
    EXPECT_TRUE(smsHelper->waitForStartStateMachine(std::chrono::milliseconds(300)));

    auto promiseValue = m_sms->m_skeletons.begin()->second->RequestState(54321);

    EXPECT_TRUE(smsHelper->waitForCondition(std::chrono::milliseconds(300)));
    EXPECT_EQ(smsHelper->m_requested_event, EV_EH_SET_SM_STATE);
    EXPECT_EQ(smsHelper->m_event_data, "Controller;54321");
    EXPECT_EQ(promiseValue.get().stmerror, 11U);
}

/// <dt>Description</dt><dd>Test Receive Failed Recovery Ongoing</dd>
/// <dt>Expected result</dt><dd>Expect SMS to send EV_EH_SET_SM_STATE event and receive Failed Recovery Ongoing
/// response</dd>
TEST_F(CStateMachineServiceImpl_Test, testSMSSendEventAndReceiveFailedRecoveryOngoing)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());
    m_sms = std::make_shared<StateMachineServiceImpl>(*m_eh, m_ecucfg);

    smsHelper->registerToEh();

    EXPECT_TRUE(smsHelper->m_ehRegistration);
    smsHelper->m_requestStateExpectedResponse = 12U;

    smsHelper->sendStartEvent("Controller;start");
    EXPECT_TRUE(smsHelper->waitForStartStateMachine(std::chrono::milliseconds(300)));

    auto promiseValue = m_sms->m_skeletons.begin()->second->RequestState(54321);

    EXPECT_TRUE(smsHelper->waitForCondition(std::chrono::milliseconds(300)));
    EXPECT_EQ(smsHelper->m_requested_event, EV_EH_SET_SM_STATE);
    EXPECT_EQ(smsHelper->m_event_data, "Controller;54321");
    EXPECT_EQ(promiseValue.get().stmerror, 12U);
}

/// <dt>Description</dt><dd>Test Receive Failed Transition Failed</dd>
/// <dt>Expected result</dt><dd>Expect SMS to send EV_EH_SET_SM_STATE event and receive Failed Transition Failed
/// response</dd>
TEST_F(CStateMachineServiceImpl_Test, testSMSSendEventAndReceiveFailedTransitionFailed)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());
    m_sms = std::make_shared<StateMachineServiceImpl>(*m_eh, m_ecucfg);

    smsHelper->registerToEh();

    EXPECT_TRUE(smsHelper->m_ehRegistration);
    smsHelper->m_requestStateExpectedResponse = 13U;

    smsHelper->sendStartEvent("Controller;start");
    EXPECT_TRUE(smsHelper->waitForStartStateMachine(std::chrono::milliseconds(300)));

    auto promiseValue = m_sms->m_skeletons.begin()->second->RequestState(54321);

    EXPECT_TRUE(smsHelper->waitForCondition(std::chrono::milliseconds(300)));
    EXPECT_EQ(smsHelper->m_requested_event, EV_EH_SET_SM_STATE);
    EXPECT_EQ(smsHelper->m_event_data, "Controller;54321");
    EXPECT_EQ(promiseValue.get().stmerror, 13U);
}

/// <dt>Description</dt><dd>Test Receive Failed Canceled</dd>
/// <dt>Expected result</dt><dd>Expect SMS to send EV_EH_SET_SM_STATE event and receive Failed Canceled response</dd>
TEST_F(CStateMachineServiceImpl_Test, testSMSSendEventAndReceiveFailedCanceled)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());
    m_sms = std::make_shared<StateMachineServiceImpl>(*m_eh, m_ecucfg);

    smsHelper->registerToEh();

    EXPECT_TRUE(smsHelper->m_ehRegistration);
    smsHelper->m_requestStateExpectedResponse = 14U;

    smsHelper->sendStartEvent("Controller;start");
    EXPECT_TRUE(smsHelper->waitForStartStateMachine(std::chrono::milliseconds(300)));

    auto promiseValue = m_sms->m_skeletons.begin()->second->RequestState(54321);

    EXPECT_TRUE(smsHelper->waitForCondition(std::chrono::milliseconds(300)));
    EXPECT_EQ(smsHelper->m_requested_event, EV_EH_SET_SM_STATE);
    EXPECT_EQ(smsHelper->m_event_data, "Controller;54321");
    EXPECT_EQ(promiseValue.get().stmerror, 14U);
}

/// <dt>Description</dt><dd>Test Receive Stop State Machine</dd>
/// <dt>Expected result</dt><dd>Expect SMS to send EV_EH_SET_SM_STATE event and receive Stop SM response</dd>
TEST_F(CStateMachineServiceImpl_Test, testSMSSendEventAndReceiveStopSM)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());
    m_sms = std::make_shared<StateMachineServiceImpl>(*m_eh, m_ecucfg);

    smsHelper->registerToEh();

    EXPECT_TRUE(smsHelper->m_ehRegistration);
    smsHelper->m_requestStateExpectedResponse = 1;

    smsHelper->sendStartEvent("Agent_01;start");
    EXPECT_TRUE(smsHelper->waitForStartStateMachine(std::chrono::milliseconds(300)));

    m_sms->m_skeletons.begin()->second->RequestState(54321);

    EXPECT_TRUE(smsHelper->waitForCondition(std::chrono::milliseconds(300)));
    EXPECT_EQ(smsHelper->m_requested_event, EV_EH_SET_SM_STATE);
    EXPECT_EQ(smsHelper->m_event_data, "Agent_01;54321");
    EXPECT_TRUE(smsHelper->waitForStopStateMachine(std::chrono::milliseconds(300)));
    EXPECT_EQ(m_sms->m_skeletons.size(), 0);
}
