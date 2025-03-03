//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/eh_eventhandler_UT/eventhandler_UT.cpp
/// @brief     Unit tests for the STM class eh::CEventHandler
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/cm/mock_icomponentmanager.hpp"
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/fgm/mock_ifunctiongroupmanager.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/sh/mock_isupervisionhandler.hpp"
#include "bosch/vrte/stm/smm/mock_statemachinemanager.h"
#include <gtest/gtest.h>

// Includes defined in EH unit test
#include "bosch/vrte/stm/eh/mock_eventhandlerclient.hpp"
#include "bosch/vrte/stm/eh/mock_eventnames.hpp"
#include "bosch/vrte/stm/eh/mock_stmexternalinterfacefactory.hpp"
#include "utesteventhandlereventconfig.hpp"
#include "utesteventhandlerproject.hpp"
#include "utesteventhandlerpublic.hpp"

#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::DoDefault;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::SetArgReferee;

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::cm::testing;
using namespace bosch::vrte::stm::eh::testing;
using namespace bosch::vrte::stm::fgm::testing;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

/// @defgroup CEventHandler_Test CEventHandler unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CEventHandler_Test
///     :id: TS_UNIT_CEventHandler_Test
///     :tags: test_req_based, test_boundary
///
///     Tests methods intRegisterAtEventHandler, intRemoveClientAtEventHandler, registerClient, handleEventPublic, acceptEvent, getEventInfo, run and stop of Event Handler under different scenarios.
///
///     .. doxygengroup:: CEventHandler_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class CEventHandler_Test : public StateManagementTest
{
protected:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        m_processingDone     = false;
        m_eh_p               = std::make_shared<eh::CEventHandlerPublic>(m_eventNames);
        m_interfaceFactory_p = std::make_shared<CMockStmExternalInterfaceFactory>(m_eh_p.get());

        m_cm_p  = std::make_shared<CMockComponentManager>();
        m_fgm_p = std::make_shared<CMockIFunctionGroupManager>();
        m_smm_p = std::make_shared<smm::MockCStateMachineManager>();

        EXPECT_CALL(*sh::g_mockCISupervisionHandler, acceptEvent(_, _)).WillRepeatedly(DoDefault());
        EXPECT_CALL(*m_cm_p, acceptEvent(_, _)).WillRepeatedly(DoDefault());
        EXPECT_CALL(*m_fgm_p, acceptEvent(_, _)).WillRepeatedly(DoDefault());
        EXPECT_CALL(*m_smm_p, acceptEvent(_, _)).WillRepeatedly(DoDefault());
    }

    void TearDown() override
    {
        StateManagementTest::TearDown();
        m_interfaceFactory_p->vDeleteClients();
        StateManagementTest::TearDown();
    }

    void RegisterClientSH()
    {
        // The supervision handler (SH) should be registered at FIRST to be
        // able to notify the SH about the registration of subsequent clients.
        m_eh_p->registerClient(&m_sh);
    }

    void RegisterClientAllOthers()
    {
        m_eh_p->registerClient(m_cm_p.get(), "CM", true);
        m_eh_p->registerClient(m_fgm_p.get(), "FGM", true);
        m_eh_p->registerClient(m_smm_p.get(), "SMM", true);
    }

public:
    std::shared_ptr<CMockStmExternalInterfaceFactory> m_interfaceFactory_p;
    std::shared_ptr<eh::CEventHandlerPublic>          m_eh_p;

    std::shared_ptr<CMockComponentManager>         m_cm_p;
    std::shared_ptr<CMockIFunctionGroupManager>    m_fgm_p;
    std::shared_ptr<smm::MockCStateMachineManager> m_smm_p;
    sh::CISupervisionHandlerMockDelegatee          m_sh;
    std::mutex                                     m_mut;
    std::condition_variable                        m_condVar;
    bool                                           m_processingDone;
    static std::map<uint64_t, const std::string>   eventMap;
    static bosch::vrte::stm::eh::CEventNames       m_eventNames;
};

std::map<uint64_t, const std::string> CEventHandler_Test::eventMap;
eh::CEventNames                       CEventHandler_Test::m_eventNames(eventMap);

/// @addtogroup CEventHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: intRegisterAtEventHandler_Test**
/// 
/// Description: 
///       Test client registration.
/// Expected Result:
///       The registration of the clients will return OK if they were not registered yet
/// The registration of the clients will return NOT_OK if they were registered already.
///
/// @endverbatim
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

    EXPECT_CALL(*sh::g_mockCISupervisionHandler,
                acceptEvent(EV_EH_CLIENT_REGISTERED, bosch::vrte::stm::String("Client1")))
        .Times(1);

    m_eh_p->intRegisterAtEventHandler(*ehClient1_p, bosch::vrte::stm::String("Client1"), true);
}

TEST_F(
    CEventHandler_Test,
    intRegisterAtEventHandler__withSupervisedClient1AndSHNotRegistered__DLTlogOnErrorLevelWithSpeakingMessageIsPrinted)
{
    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("Client1"));

    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Error,
                      HasSubstr("Can't forward registration of \"Client1\" to SH. Please register SH at first.")));

    m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "Client1", true);
}

TEST_F(CEventHandler_Test,
       intRegisterAtEventHandler__withNonSupervisedClient1__clientRegisteredEventForThisClientIsNotSendToSH)
{
    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("Client1"));

    EXPECT_CALL(*sh::g_mockCISupervisionHandler,
                acceptEvent(EV_EH_CLIENT_REGISTERED, bosch::vrte::stm::String("Client1")))
        .Times(0);

    m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "Client1", false);
}

/// @addtogroup CEventHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: intRemoveClientAtEventHandler_Test**
/// 
/// Description: 
///       Test client de-registration.
/// Expected Result:
///       The de-registration of the clients will return NOT_OK if they were not registered yet
/// The de-registration of the clients will return OK if they were registered already.
///
/// @endverbatim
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

    EXPECT_CALL(*sh::g_mockCISupervisionHandler,
                acceptEvent(EV_EH_CLIENT_DEREGISTERED, bosch::vrte::stm::String("Client1")))
        .Times(1);

    m_eh_p->intRemoveClientAtEventHandler(*ehClient1_p, "Client1", true);
}

TEST_F(
    CEventHandler_Test,
    intRemoveClientAtEventHandler__withSupervisedClient1AndSHNotRegistered__DLTlogOnErrorLevelWithSpeakingMessageIsPrinted)
{
    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("Client1"));

    m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "Client1", true);

    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Error,
                      HasSubstr("Can't forward deregistration of \"Client1\" to SH. Please register SH at first.")));

    m_eh_p->intRemoveClientAtEventHandler(*ehClient1_p, "Client1", true);
}

TEST_F(CEventHandler_Test,
       intRemoveClientAtEventHandler__withNonSupervisedClient1__clientRegisteredEventForThisClientNotSentToSH)
{
    CMockEventHandlerClient* ehClient1_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("Client1"));

    EXPECT_CALL(*sh::g_mockCISupervisionHandler,
                acceptEvent(EV_EH_CLIENT_DEREGISTERED, bosch::vrte::stm::String("Client1")))
        .Times(0);

    m_eh_p->intRegisterAtEventHandler(*ehClient1_p, "Client1", false);

    m_eh_p->intRemoveClientAtEventHandler(*ehClient1_p, "Client1", false);
}

TEST_F(CEventHandler_Test, registerClient__withSupervisedCM__clientRegisteredEventForCMSentToSH)
{
    RegisterClientSH();

    EXPECT_CALL(*sh::g_mockCISupervisionHandler, acceptEvent(EV_EH_CLIENT_REGISTERED, bosch::vrte::stm::String("CM")))
        .Times(1);

    m_eh_p->registerClient(m_cm_p.get(), "CM", true);
}

TEST_F(CEventHandler_Test, registerClient__withNonSupervisedCM__clientRegisteredEventForCMNotSentToSH)
{
    RegisterClientSH();

    EXPECT_CALL(*sh::g_mockCISupervisionHandler, acceptEvent(EV_EH_CLIENT_REGISTERED, bosch::vrte::stm::String("CM")))
        .Times(0);

    m_eh_p->registerClient(m_cm_p.get(), "CM", false);
}

TEST_F(CEventHandler_Test,
       registerClient__withSupervisedCMAndSHNotRegistered__DLTlogOnErrorLevelWithSpeakingMessageIsPrinted)
{
    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Error,
                      HasSubstr("Can't forward registration of \"CM\" to SH. Please register SH at first.")));

    m_eh_p->registerClient(m_cm_p.get(), "CM", true);
}

/// @addtogroup CEventHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: registerClient__unknownClient__printErrorLog**
/// 
/// Description: 
///       Try to register unknown client.
/// Expected Result:
///       Emits error log.
///
/// @endverbatim
TEST_F(CEventHandler_Test, registerClient__unknownClient__printErrorLog)
{
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Error,
                                      HasSubstr("Unknown client tried to register at the EH :\"UnknownClient\"")));

    m_eh_p->registerClient(m_cm_p.get(), "UnknownClient", false);
}

/// @addtogroup CEventHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: broadcastIncomingEventWithNoRegClients_Test**
/// 
/// Description: 
///       Broadcast the events to STM components, no other clients were registered at STM.
/// Expected Result:
///       acceptEventFromEh() of the clients will not be called.
///
/// @endverbatim
TEST_F(CEventHandler_Test, broadcastIncomingEventWithNoRegClients_Test)
{
    // Create the client for the test
    CMockEventHandlerClient* ehClient_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("ehExternalClient1"));

    RegisterClientSH();
    RegisterClientAllOthers();

    EXPECT_CALL(*sh::g_mockCISupervisionHandler, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_cm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_fgm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_smm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);

    EXPECT_CALL(*ehClient_p, acceptEventFromEh(EH_TEST_EH_CONTEXT, _)).Times(0);

    // Broadcast the event to all STM components
    m_eh_p->handleEventPublic(EH_TEST_EH_CONTEXT);
}

/// @addtogroup CEventHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: broadcastIncomingEventWithRegClients_Test**
/// 
/// Description: 
///       Broadcast events to STM components and EH clients. EH clients get the event only if they were registered at
/// EH.
/// Expected Result:
///       acceptEventFromEh() of the clients will be called.
///
/// @endverbatim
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
    EXPECT_CALL(*m_smm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(3);
    EXPECT_CALL(*sh::g_mockCISupervisionHandler, acceptEvent(EV_EH_CLIENT_REGISTERED, _)).Times(2);
    EXPECT_CALL(*sh::g_mockCISupervisionHandler, acceptEvent(EV_EH_CLIENT_DEREGISTERED, _)).Times(2);
    EXPECT_CALL(*sh::g_mockCISupervisionHandler, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(3);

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

/// @addtogroup CEventHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: broadcastIncomingEvent_invalidEventDiscarded**
/// 
/// Description: 
///       Broadcast the events to STM components. Invalid event is discarded.
/// Expected Result:
///       Only valid events are forwarded and invalid events are discarded.
///
/// @endverbatim
TEST_F(CEventHandler_Test, broadcastIncomingEvent_invalidEventDiscarded)
{
    // Create the client for the test
    CMockEventHandlerClient* ehClient_p =
        dynamic_cast<CMockEventHandlerClient*>(m_interfaceFactory_p->getClient("ehExternalClient1"));

    RegisterClientSH();
    RegisterClientAllOthers();

    EXPECT_CALL(*m_cm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_fgm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);
    EXPECT_CALL(*m_smm_p, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1).WillOnce(::testing::InvokeWithoutArgs([this]() {
        std::unique_lock<std::mutex> lock(m_mut);
        m_processingDone = true;
        m_condVar.notify_all();
    }));
    EXPECT_CALL(*sh::g_mockCISupervisionHandler, acceptEvent(EH_TEST_EH_CONTEXT, _)).Times(1);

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
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
}

/// @addtogroup CEventHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: run_returnsTrue**
/// 
/// Description: 
///       All subcomponents are registered before EH thread is started.
/// Expected Result:
///       Run returns true.
///
/// @endverbatim
TEST_F(CEventHandler_Test, run_returnsTrue)
{
    RegisterClientSH();
    RegisterClientAllOthers();

    EXPECT_TRUE(m_eh_p->run());  // All the subcomponents are registered in SetUp()
}

/// @addtogroup CEventHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: run_returnsFalse**
/// 
/// Description: 
///       One or more subcomponents are not registered before EH thread is started.
/// Expected Result:
///       Run returns false.
///
/// @endverbatim
TEST_F(CEventHandler_Test, run_returnsFalse)
{
    std::map<uint64_t, const std::string> eventMap;
    eh::CEventNames                       eventNames(eventMap);
    // Create the client for the test
    auto eh_p = std::make_shared<eh::CEventHandlerPublic>(eventNames);
    EXPECT_FALSE(eh_p->run());
}

/// @addtogroup CEventHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: eventsWithPayload**
/// 
/// Description: 
///       Broadcast events with payload to STM components and EH clients.
/// Expected Result:
///       acceptEventFromEh() of the clients called with data.
///
/// @endverbatim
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
    EXPECT_CALL(*m_cm_p, acceptEvent(EH_TEST_EH_CONTEXT, bosch::vrte::stm::String("test"))).Times(3);
    EXPECT_CALL(*m_fgm_p, acceptEvent(EH_TEST_EH_CONTEXT, bosch::vrte::stm::String("test"))).Times(3);
    EXPECT_CALL(*m_smm_p, acceptEvent(EH_TEST_EH_CONTEXT, bosch::vrte::stm::String("test"))).Times(3);
    EXPECT_CALL(*sh::g_mockCISupervisionHandler, acceptEvent(EV_EH_CLIENT_REGISTERED, _)).Times(2);
    EXPECT_CALL(*sh::g_mockCISupervisionHandler, acceptEvent(EV_EH_CLIENT_DEREGISTERED, _)).Times(2);
    EXPECT_CALL(*sh::g_mockCISupervisionHandler, acceptEvent(EH_TEST_EH_CONTEXT, bosch::vrte::stm::String("test")))
        .Times(3);

    // Clients shall get the event if they were registered
    EXPECT_CALL(*ehClient1_p, acceptEventFromEh(EH_TEST_EH_CONTEXT, bosch::vrte::stm::String("test"))).Times(1);
    EXPECT_CALL(*ehClient2_p, acceptEventFromEh(EH_TEST_EH_CONTEXT, bosch::vrte::stm::String("test"))).Times(1);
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

/// @addtogroup CEventHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: getEventInfo_withoutPayload**
/// 
/// Description: 
///       At call of getEventInfo() without payload.
/// Expected Result:
///       Return event name without payload.
///
/// @endverbatim
TEST_F(CEventHandler_Test, getEventInfo_withoutPayload)
{
    uint64_t f_event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));
    EXPECT_CALL(*eh::mockMockCEventNamesPtr, get(f_event, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(String("1|EH|0x1|0x7FFF|0xDEADBEEF1")), Return(true)));

    EXPECT_STREQ("<1|EH|0x1|0x7FFF|0xDEADBEEF1>", m_eh_p->getEventInfo(f_event).c_str());
}

/// @addtogroup CEventHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: getEventInfo_withPayload**
/// 
/// Description: 
///       At call of getEventInfo() with payload.
/// Expected Result:
///       Return event name with payload.
///
/// @endverbatim
TEST_F(CEventHandler_Test, getEventInfo_withPayload)
{
    uint64_t f_event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));
    EXPECT_CALL(*eh::mockMockCEventNamesPtr, get(f_event, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(String("1|EH|0x1|0x7FFF|0xDEADBEEF1")), Return(true)));
    EXPECT_STREQ("<1|EH|0x1|0x7FFF|0xDEADBEEF1><Payload>", m_eh_p->getEventInfo(f_event, "Payload").c_str());
}

/// @addtogroup CEventHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: stop_noEventsAreForwarded**
/// 
/// Description: 
///       Stop EH and observe events are no more dispatched.
/// Expected Result:
///       Input events are not forwarded.
///
/// @endverbatim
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
    EXPECT_CALL(*m_smm_p, acceptEvent(_, _)).Times(0);
    EXPECT_CALL(*sh::g_mockCISupervisionHandler, acceptEvent(_, _)).Times(0);

    EXPECT_CALL(*ehClient_p, acceptEventFromEh(_, _)).Times(0);

    m_eh_p->run();
    m_eh_p->stop();

    // Try to broadcast the event to all STM components
    m_eh_p->acceptEvent(EH_TEST_EH_CONTEXT, "");
}

TEST_F(CEventHandler_Test, handleEvent__withLoggingOn__DLTlogOnInfoLevelWithSpeakingMessageIsPrinted)
{
    uint64_t f_event =
        (EV_VERSION | EV_EH | EV_MASK_LOGGING | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));

    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Info, HasSubstr("Broadcasting ")));

    m_eh_p->handleEventPublic(f_event);
}

TEST_F(CEventHandler_Test, handleEvent__withLoggingOff__DLTlogOnInfoLevelWithSpeakingMessageIsNotPrinted)
{
    uint64_t f_event =
        (EV_VERSION | EV_EH | 0x0 | (0x7FFFUL << EV_OFFS_STATEMACHINE) | (0xDEADBEEF1UL << EV_OFFS_DATA));

    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Info, HasSubstr("Broadcasting "))).Times(0);

    m_eh_p->handleEventPublic(f_event);
}

TEST_F(CEventHandler_Test, handleEvent__received_EV_SH_ALIVE_TOKEN_RESPONSE)
{
    uint64_t f_event = EV_SH_ALIVE_TOKEN_RESPONSE;

    RegisterClientSH();
    RegisterClientAllOthers();

    EXPECT_CALL(*sh::g_mockCISupervisionHandler, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, _)).Times(1);

    m_eh_p->handleEventPublic(f_event);

    EXPECT_CALL(*eh::mockMockCEventNamesPtr, get(f_event, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(String("EV_SH_ALIVE_TOKEN_RESPONSE")), Return(true)));
    EXPECT_STREQ("<EV_SH_ALIVE_TOKEN_RESPONSE>", m_eh_p->getEventInfo(f_event, "").c_str());
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
