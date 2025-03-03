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
/// @file      tests/VRTE_UT/eh_eventhandler/eventhandler_UT.cpp
/// @brief     Unit tests for the STM class eh::CEventHandler
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/cm/mock_componentmanager.h"
#include "bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "bosch/vrte/stm/fgm/mock_ifunctiongroupmanager.h"
#include "bosch/vrte/stm/mock_logging.h"
#include "bosch/vrte/stm/nm/mock_inetworkmanager.h"
#include "bosch/vrte/stm/osm/mock_ioperationalstatemanager.h"
#include "bosch/vrte/stm/sh/mock_supervisionhandler.h"
#include "bosch/vrte/stm/sm/mock_istartupmanager.h"
#include <gtest/gtest.h>

// Includes defined in EH unit test
#include "bosch/vrte/stm/eh/mock_eventhandlerclient.h"
#include "bosch/vrte/stm/eh/mock_eventnames.h"
#include "bosch/vrte/stm/eh/mock_stmexternalinterfacefactory.h"
#include "utesteventhandlereventconfig.hpp"
#include "utesteventhandlerproject.hpp"
#include "utesteventhandlerpublic.hpp"

#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>

using ::testing::_;
using ::testing::AtLeast;
using ::testing::DoDefault;
using ::testing::Mock;
using ::testing::Return;
using namespace bosch::vrte::stm::cm::testing;
using namespace bosch::vrte::stm::eh::testing;
using namespace bosch::vrte::stm::fgm::testing;
using namespace bosch::vrte::stm::nm::testing;
using namespace bosch::vrte::stm::osm::testing;
using namespace bosch::vrte::stm::sm::testing;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

class CEventHandler_Test : public ::testing::Test
{
protected:
    void SetUp() override
    {
        m_processingDone     = false;
        m_eh_p               = std::make_shared<eh::CEventHandlerPublic>(m_eventNames);
        m_interfaceFactory_p = std::make_shared<CMockStmExternalInterfaceFactory>(m_eh_p.get());

        m_cm_p  = std::make_shared<CMockComponentManager>();
        m_fgm_p = std::make_shared<CMockIFunctionGroupManager>();
        m_osm_p = std::make_shared<CMockIOperationalStateManager>();
        m_sm_p  = std::make_shared<CMockIStartupManager>();
        m_nms_p = std::make_shared<CMockINetworkManager>();
        m_sh_p  = std::make_shared<CMockSupervisionHandler>();

        EXPECT_CALL(*m_sh_p, acceptEvent(_, _)).WillRepeatedly(DoDefault());
        EXPECT_CALL(*m_cm_p, acceptEvent(_, _)).WillRepeatedly(DoDefault());
        EXPECT_CALL(*m_fgm_p, acceptEvent(_, _)).WillRepeatedly(DoDefault());
        EXPECT_CALL(*m_osm_p, acceptEvent(_, _)).WillRepeatedly(DoDefault());
        EXPECT_CALL(*m_sm_p, acceptEvent(_, _)).WillRepeatedly(DoDefault());
        EXPECT_CALL(*m_nms_p, acceptEvent(_, _)).WillRepeatedly(DoDefault());
    }

    void TearDown() override
    {
        m_interfaceFactory_p->vDeleteClients();
    }

    void RegisterClientSH()
    {
        // The supervision handler (SH) should be registered at FIRST to be
        // able to notify the SH about the registration of subsequent clients.
        m_eh_p->registerClient(m_sh_p.get());
    }

    void RegisterClientAllOthers()
    {
        m_eh_p->registerClient(m_cm_p.get(), "CM", true);
        m_eh_p->registerClient(m_fgm_p.get(), "FGM", true);
        m_eh_p->registerClient(m_osm_p.get(), "OSM", true);
        m_eh_p->registerClient(m_sm_p.get(), "SM", true);
        m_eh_p->registerClient(m_nms_p.get(), "NM", true);
    }

public:
    std::shared_ptr<CMockStmExternalInterfaceFactory> m_interfaceFactory_p;
    std::shared_ptr<eh::CEventHandlerPublic>          m_eh_p;

    std::shared_ptr<CMockComponentManager>         m_cm_p;
    std::shared_ptr<CMockIFunctionGroupManager>    m_fgm_p;
    std::shared_ptr<CMockIOperationalStateManager> m_osm_p;
    std::shared_ptr<CMockIStartupManager>          m_sm_p;
    std::shared_ptr<CMockINetworkManager>          m_nms_p;
    std::shared_ptr<CMockSupervisionHandler>       m_sh_p;
    std::mutex                                     m_mut;
    std::condition_variable                        m_condVar;
    bool                                           m_processingDone;
    CMockEventNames                                m_eventNames;
};

/// <dt>Description</dt><dd>Test client registration.</dd>
/// <dt>Expected result</dt><dd>The registration of the clients will return OK if they were not registered yet
/// The registration of the clients will return NOT_OK if they were registered already</dd>
TEST_F(CEventHandler_Test, intRegisterAtEventHandler_Test)
{
    // Create two clients to test registration
    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("ehExternalClient1"));
    CMockEventHandlerClient* ehClient2_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("ehExternalClient2"));

    // Register the clients, expect OK because the clients are not register yet
    EXPECT_EQ(m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "ehExternalClient1", true), EStdReturnType::OK);
    EXPECT_EQ(m_eh_p->intRegisterAtEventHandler(*ehClient2_p, "ehExternalClient2", true), EStdReturnType::OK);

    // Retry registration of the clients, it must fail.
    EXPECT_EQ(m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "ehExternalClient1", true), EStdReturnType::NOT_OK);
    EXPECT_EQ(m_eh_p->intRegisterAtEventHandler(*ehClient2_p, "ehExternalClient2", true), EStdReturnType::NOT_OK);
}

TEST_F(CEventHandler_Test,
       intRegisterAtEventHandler__withSupervisedClient1__clientRegisteredEventForThisClientIsSendToSH)
{
    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("Client1"));

    RegisterClientSH();

    EXPECT_CALL(*m_sh_p, acceptEvent(EV_EH_CLIENT_REGISTERED, "Client1")).Times(1);

    m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "Client1", true);
}

TEST_F(
    CEventHandler_Test,
    intRegisterAtEventHandler__withSupervisedClient1AndSHNotRegistered__DLTlogOnErrorLevelWithSpeakingMessageIsPrinted)
{
    CCaptureTraces traces;

    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("Client1"));

    m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "Client1", true);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error,
                                "Can't forward registration of \"Client1\" to SH. Please register SH at first."));
}

TEST_F(CEventHandler_Test,
       intRegisterAtEventHandler__withNonSupervisedClient1__clientRegisteredEventForThisClientIsNotSendToSH)
{
    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("Client1"));

    EXPECT_CALL(*m_sh_p, acceptEvent(EV_EH_CLIENT_REGISTERED, "Client1")).Times(0);

    m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "Client1", false);
}

/// <dt>Description</dt><dd>Test client de-registration.</dd>
/// <dt>Expected result</dt><dd>The de-registration of the clients will return NOT_OK if they were not registered yet
/// The de-registration of the clients will return OK if they were registered already</dd>
TEST_F(CEventHandler_Test, intRemoveClientAtEventHandler_Test)
{
    // Create two clients to test de-registration
    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("ehExternalClient1"));
    CMockEventHandlerClient* ehClient2_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("ehExternalClient2"));

    // Try to de-register clients before they register
    EXPECT_EQ(m_eh_p->intRemoveClientAtEventHandler(*ehClient1_p, "ehExternalClient1", true), EStdReturnType::NOT_OK);
    EXPECT_EQ(m_eh_p->intRemoveClientAtEventHandler(*ehClient2_p, "ehExternalClient2", true), EStdReturnType::NOT_OK);

    // Register the clients, expect OK because the clients are not register yet
    EXPECT_EQ(m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "ehExternalClient1", true), EStdReturnType::OK);
    EXPECT_EQ(m_eh_p->intRegisterAtEventHandler(*ehClient2_p, "ehExternalClient2", true), EStdReturnType::OK);

    // Try to de-register clients, expect OK because the clients were registered
    EXPECT_EQ(m_eh_p->intRemoveClientAtEventHandler(*ehClient1_p, "ehExternalClient1", true), EStdReturnType::OK);
    EXPECT_EQ(m_eh_p->intRemoveClientAtEventHandler(*ehClient2_p, "ehExternalClient2", true), EStdReturnType::OK);

    // Try to de-register clients again, it will be failed
    EXPECT_EQ(m_eh_p->intRemoveClientAtEventHandler(*ehClient2_p, "ehExternalClient1", true), EStdReturnType::NOT_OK);
    EXPECT_EQ(m_eh_p->intRemoveClientAtEventHandler(*ehClient1_p, "ehExternalClient2", true), EStdReturnType::NOT_OK);
}

TEST_F(CEventHandler_Test,
       intRemoveClientAtEventHandler__withSupervisedClient1__clientDeregisteredEventForThisClientIsSendToSH)
{
    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("Client1"));

    RegisterClientSH();

    m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "Client1", true);

    EXPECT_CALL(*m_sh_p, acceptEvent(EV_EH_CLIENT_DEREGISTERED, "Client1")).Times(1);

    m_eh_p->intRemoveClientAtEventHandler(*ehClient1_p, "Client1", true);
}

TEST_F(
    CEventHandler_Test,
    intRemoveClientAtEventHandler__withSupervisedClient1AndSHNotRegistered__DLTlogOnErrorLevelWithSpeakingMessageIsPrinted)
{
    CCaptureTraces traces;

    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("Client1"));

    m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "Client1", true);

    m_eh_p->intRemoveClientAtEventHandler(*ehClient1_p, "Client1", true);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error,
                                "Can't forward deregistration of \"Client1\" to SH. Please register SH at first."));
}

TEST_F(CEventHandler_Test,
       intRemoveClientAtEventHandler__withNonSupervisedClient1__clientRegisteredEventForThisClientNotSentToSH)
{
    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("Client1"));

    EXPECT_CALL(*m_sh_p, acceptEvent(EV_EH_CLIENT_DEREGISTERED, "Client1")).Times(0);

    m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "Client1", false);

    m_eh_p->intRemoveClientAtEventHandler(*ehClient1_p, "Client1", false);
}

TEST_F(CEventHandler_Test, registerClient__withSupervisedCM__clientRegisteredEventForCMSentToSH)
{
    RegisterClientSH();

    EXPECT_CALL(*m_sh_p, acceptEvent(EV_EH_CLIENT_REGISTERED, "CM")).Times(1);

    m_eh_p->registerClient(m_cm_p.get(), "CM", true);
}

TEST_F(CEventHandler_Test, registerClient__withNonSupervisedCM__clientRegisteredEventForCMNotSentToSH)
{
    RegisterClientSH();

    EXPECT_CALL(*m_sh_p, acceptEvent(EV_EH_CLIENT_REGISTERED, "CM")).Times(0);

    m_eh_p->registerClient(m_cm_p.get(), "CM", false);
}

TEST_F(CEventHandler_Test,
       registerClient__withSupervisedCMAndSHNotRegistered__DLTlogOnErrorLevelWithSpeakingMessageIsPrinted)
{
    CCaptureTraces traces;

    m_eh_p->registerClient(m_cm_p.get(), "CM", true);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error,
                                "Can't forward registration of \"CM\" to SH. Please register SH at first."));
}

/// <dt>Description</dt><dd>Try to register unknown client</dd>
/// <dt>Expected result</dt><dd>Emits error log</dd>
TEST_F(CEventHandler_Test, registerClient__unknownClient__printErrorLog)
{
    CCaptureTraces traces;

    m_eh_p->registerClient(m_cm_p.get(), "UnknownClient", false);

    EXPECT_TRUE(
        traces.contains(CLogger::LogLevel::Error, "Unknown client tried to register at the EH :\"UnknownClient\""));
}

/// <dt>Description</dt><dd>Broadcast the events to STM components, no other clients were registered at STM</dd>
/// <dt>Expected result</dt><dd>acceptEventFromEh() of the clients will not be called</dd>
TEST_F(CEventHandler_Test, broadcastIncomingEventWithNoRegClients_Test)
{
    // Create the client for the test
    CMockEventHandlerClient* ehClient_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("ehExternalClient1"));

    RegisterClientSH();
    RegisterClientAllOthers();

    EXPECT_CALL(*m_sh_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_cm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_fgm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_osm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_sm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_nms_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);

    EXPECT_CALL(*ehClient_p, acceptEventFromEh(EH_TEST_EH_CONTEXT, _)).Times(0);

    // Broadcast the event to all STM components
    m_eh_p->handleEventPublic(EH_TEST_EH_CONTEXT);
}

/// <dt>Description</dt>
/// <dd>Broadcast events to STM components and EH clients. EH clients get the event only if they were registered at
/// EH.</dd>
/// <dt>Expected result</dt>
/// <dd>acceptEventFromEh() of the clients will be called</dd>
TEST_F(CEventHandler_Test, broadcastIncomingEventWithRegClients_Test)
{
    // Create two clients for the test
    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("ehExternalClient1"));
    CMockEventHandlerClient* ehClient2_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("ehExternalClient2"));

    RegisterClientSH();
    RegisterClientAllOthers();

    // STM components shall get the event 3 times
    EXPECT_CALL(*m_cm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(3);
    EXPECT_CALL(*m_fgm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(3);
    EXPECT_CALL(*m_osm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(3);
    EXPECT_CALL(*m_sm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(3);
    EXPECT_CALL(*m_nms_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(3);
    EXPECT_CALL(*m_sh_p, acceptEvent(EV_EH_CLIENT_REGISTERED, _)).Times(2);
    EXPECT_CALL(*m_sh_p, acceptEvent(EV_EH_CLIENT_DEREGISTERED, _)).Times(2);
    EXPECT_CALL(*m_sh_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(3);

    // Clients shall get the event if they were registered
    EXPECT_CALL(*ehClient1_p, acceptEventFromEh(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*ehClient2_p, acceptEventFromEh(EH_TEST_EH_CONTEXT, _)).Times(1);
    //-----------------------------------------------------------------------------------------------------------------
    //
    //                  START TEST PROCESS
    //
    //-----------------------------------------------------------------------------------------------------------------

    // Send an event to EH and expect broadcast
    m_eh_p->handleEventPublic(EH_TEST_EH_CONTEXT);

    // Now register the clients
    auto result1 = m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "ehExternalClient1", true);
    auto result2 = m_eh_p->intRegisterAtEventHandler(*ehClient2_p, "ehExternalClient2", true);

    EXPECT_EQ(result1, EStdReturnType::OK);
    EXPECT_EQ(result2, EStdReturnType::OK);

    // Send an event to EH and expect broadcast
    m_eh_p->handleEventPublic(EH_TEST_EH_CONTEXT);

    result1 = m_eh_p->intRemoveClientAtEventHandler(*ehClient1_p, "ehExternalClient1", true);
    result2 = m_eh_p->intRemoveClientAtEventHandler(*ehClient2_p, "ehExternalClient2", true);

    EXPECT_EQ(result1, EStdReturnType::OK);
    EXPECT_EQ(result2, EStdReturnType::OK);

    // Send an event to EH and expect broadcast
    m_eh_p->handleEventPublic(EH_TEST_EH_CONTEXT);
}

/// <dt>Description</dt><dd>Broadcast the events to STM components. Invalid event is discarded</dd>
/// <dt>Expected result</dt><dd>Only valid events are forwarded and invalid events are discarded</dd>
TEST_F(CEventHandler_Test, broadcastIncomingEvent_invalidEventDiscarded)
{
    // Create the client for the test
    CMockEventHandlerClient* ehClient_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("ehExternalClient1"));

    RegisterClientSH();
    RegisterClientAllOthers();

    EXPECT_CALL(*m_cm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_fgm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_osm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_sm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1).WillOnce(::testing::InvokeWithoutArgs([this]() {
        std::unique_lock<std::mutex> lock(m_mut);
        m_processingDone = true;
        m_condVar.notify_all();
    }));
    EXPECT_CALL(*m_nms_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_sh_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);

    EXPECT_CALL(*ehClient_p, acceptEventFromEh(EH_TEST_EH_CONTEXT, _)).Times(0);

    m_eh_p->run();
    // Wait until main thread in EH runs
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    // Broadcast the event to all STM components
    m_eh_p->acceptEvent(EH_INTERNAL_INVALID, "");  // This event is invalid and is not forwarded.
    m_eh_p->acceptEvent(EH_TEST_EH_CONTEXT, "");

    {
        std::unique_lock<std::mutex> lock(m_mut);
        EXPECT_TRUE(m_condVar.wait_for(lock, std::chrono::seconds(5), [this]() { return this->m_processingDone; }));
    }
}
/// <dt>Description</dt><dd>All subcomponents are registered before EH thread is started</dd>
/// <dt>Expected result</dt><dd>Run returns true </dd>
TEST_F(CEventHandler_Test, run_returnsTrue)
{
    RegisterClientSH();
    RegisterClientAllOthers();

    EXPECT_TRUE(m_eh_p->run());  // All the subcomponents are registered in SetUp()
}

/// <dt>Description</dt><dd>One or more subcomponents are not registered before EH thread is started</dd>
/// <dt>Expected result</dt><dd>Run returns false </dd>
TEST(CEventHandlerRunTest, run_returnsFalse)
{
    CMockEventNames f_eventNames;

    // Create the client for the test
    auto m_eh_p = std::make_shared<eh::CEventHandlerPublic>(f_eventNames);
    EXPECT_FALSE(m_eh_p->run());
}

/// <dt>Description</dt><dd>Broadcast events with payload to STM components and EH clients. </dd>
/// <dt>Expected result</dt> <dd>acceptEventFromEh() of the clients called with data </dd>
TEST_F(CEventHandler_Test, eventsWithPayload)
{
    // Create two clients for the test
    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("ehExternalClient1"));
    CMockEventHandlerClient* ehClient2_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("ehExternalClient2"));

    RegisterClientSH();
    RegisterClientAllOthers();

    // STM components shall get the event 3 times
    EXPECT_CALL(*m_cm_p, acceptEvent(EH_TEST_EH_CONTEXT, "test")).Times(3);
    EXPECT_CALL(*m_fgm_p, acceptEvent(EH_TEST_EH_CONTEXT, "test")).Times(3);
    EXPECT_CALL(*m_osm_p, acceptEvent(EH_TEST_EH_CONTEXT, "test")).Times(3);
    EXPECT_CALL(*m_sm_p, acceptEvent(EH_TEST_EH_CONTEXT, "test")).Times(3);
    EXPECT_CALL(*m_nms_p, acceptEvent(EH_TEST_EH_CONTEXT, "test")).Times(3);
    EXPECT_CALL(*m_sh_p, acceptEvent(EV_EH_CLIENT_REGISTERED, _)).Times(2);
    EXPECT_CALL(*m_sh_p, acceptEvent(EV_EH_CLIENT_DEREGISTERED, _)).Times(2);
    EXPECT_CALL(*m_sh_p, acceptEvent(EH_TEST_EH_CONTEXT, "test")).Times(3);

    // Clients shall get the event if they were registered
    EXPECT_CALL(*ehClient1_p, acceptEventFromEh(EH_TEST_EH_CONTEXT, "test")).Times(1);
    EXPECT_CALL(*ehClient2_p, acceptEventFromEh(EH_TEST_EH_CONTEXT, "test")).Times(1);
    //-----------------------------------------------------------------------------------------------------------------
    //
    //                  START TEST PROCESS
    //
    //-----------------------------------------------------------------------------------------------------------------

    // Send an event to EH and expect broadcast
    m_eh_p->handleEventPublic(EH_TEST_EH_CONTEXT, "test");

    // Now register the clients
    auto result1 = m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "ehExternalClient1", true);
    auto result2 = m_eh_p->intRegisterAtEventHandler(*ehClient2_p, "ehExternalClient2", true);

    EXPECT_EQ(result1, EStdReturnType::OK);
    EXPECT_EQ(result2, EStdReturnType::OK);

    // Send an event to EH and expect broadcast
    m_eh_p->handleEventPublic(EH_TEST_EH_CONTEXT, "test");

    result1 = m_eh_p->intRemoveClientAtEventHandler(*ehClient1_p, "ehExternalClient1", true);
    result2 = m_eh_p->intRemoveClientAtEventHandler(*ehClient2_p, "ehExternalClient2", true);

    EXPECT_EQ(result1, EStdReturnType::OK);
    EXPECT_EQ(result2, EStdReturnType::OK);

    // Send an event to EH and expect broadcast
    m_eh_p->handleEventPublic(EH_TEST_EH_CONTEXT, "test");
}

/// <dt>Description</dt><dd>At call of getEventInfo() without payload</dd>
/// <dt>Expected result</dt><dd>Return event name without payload</dd>
TEST_F(CEventHandler_Test, getEventInfo_withoutPayload)
{
    uint64_t f_event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));

    EXPECT_STREQ("<1|EH|0x1|0x7FFF|0xDEADBEEF1>", m_eh_p->getEventInfo(f_event).c_str());
}

/// <dt>Description</dt><dd>At call of getEventInfo() with payload</dd>
/// <dt>Expected result</dt><dd>Return event name with payload</dd>
TEST_F(CEventHandler_Test, getEventInfo_withPayload)
{
    uint64_t f_event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));

    EXPECT_STREQ("<1|EH|0x1|0x7FFF|0xDEADBEEF1><Payload>", m_eh_p->getEventInfo(f_event, "Payload").c_str());
}

/// <dt>Description</dt><dd>Stop EH and observe events are no more dispatched</dd>
/// <dt>Expected result</dt><dd>Input events are not forwarded</dd>
TEST_F(CEventHandler_Test, stop_noEventsAreForwarded)
{
    // Create the client for the test
    CMockEventHandlerClient* ehClient_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("ehExternalClient1"));

    RegisterClientSH();
    RegisterClientAllOthers();

    // expect no event forwarding
    EXPECT_CALL(*m_cm_p, acceptEvent(_, _)).Times(0);
    EXPECT_CALL(*m_fgm_p, acceptEvent(_, _)).Times(0);
    EXPECT_CALL(*m_osm_p, acceptEvent(_, _)).Times(0);
    EXPECT_CALL(*m_sm_p, acceptEvent(_, _)).Times(0);
    EXPECT_CALL(*m_nms_p, acceptEvent(_, _)).Times(0);
    EXPECT_CALL(*m_sh_p, acceptEvent(_, _)).Times(0);

    EXPECT_CALL(*ehClient_p, acceptEventFromEh(_, _)).Times(0);

    m_eh_p->run();
    m_eh_p->stop();

    // Try to broadcast the event to all STM components
    m_eh_p->acceptEvent(EH_TEST_EH_CONTEXT, "");
}

TEST_F(CEventHandler_Test, handleEvent__withLoggingOn__DLTlogOnInfoLevelWithSpeakingMessageIsPrinted)
{
    CCaptureTraces traces;

    uint64_t f_event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));

    m_eh_p->handleEventPublic(f_event);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "Broadcasting "));
}

TEST_F(CEventHandler_Test, handleEvent__withLoggingOff__DLTlogOnInfoLevelWithSpeakingMessageIsNotPrinted)
{
    CCaptureTraces traces;

    uint64_t f_event =
        (EV_VERSION | EV_EH | 0x0 | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));

    m_eh_p->handleEventPublic(f_event);

    EXPECT_FALSE(traces.contains(CLogger::LogLevel::Info, "Broadcasting "));
}

TEST_F(CEventHandler_Test, handleEvent__received_EV_SH_ALIVE_TOKEN_RESPONSE)
{
    CCaptureTraces traces;
    uint64_t       f_event = EV_SH_ALIVE_TOKEN_RESPONSE;

    RegisterClientSH();
    RegisterClientAllOthers();

    EXPECT_CALL(*m_sh_p, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, _)).Times(1);

    m_eh_p->handleEventPublic(f_event);

    EXPECT_STREQ("<EV_SH_ALIVE_TOKEN_RESPONSE>", m_eh_p->getEventInfo(f_event, "").c_str());
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
