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
/// @file      tests/VRTE_CT/network_state_CT/networkstate_CT.cpp
/// @brief     Component tests for NetworkStateProxyImpl
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

#define protected public
#include "external_interfaces/network_state/network_state_impl.hpp"
#undef protected

#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"

#include "ara/core/promise.hpp"
#include "bosch/vrte/stm/ecucfg/nmconfig.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "mockcommonextif.hpp"

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::eh;

using ::testing::_;
using ::testing::AtLeast;
using ::testing::HasSubstr;
using ::testing::Return;

namespace ara
{
namespace nm
{
namespace proxy
{
std::vector<NetworkStateProxy::HandleType>                  NetworkStateProxy::m_instances;
std::shared_ptr<NetworkStateProxy>                          NetworkStateProxy::m_proxyInstance      = nullptr;
ara::com::FindServiceHandler<NetworkStateProxy::HandleType> NetworkStateProxy::m_findServiceHandler = nullptr;
}  // namespace proxy
}  // namespace nm
}  // namespace ara

/// @brief NetworkStateProxyImpl test class
class CNetworkStateProxyImpl_Test : public StateManagementTest
{
public:
    CNetworkStateProxyImpl_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(::testing::AnyNumber());
        m_commonExtIf = std::make_shared<MockCommonExternalInterface>();
        m_plugins.loadPluginStatic(m_commonExtIf);
        m_ecucfg.reloadEcuCfg();
        m_eh = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_ecucfg, m_eventNames, m_persistency);
        ara::nm::proxy::NetworkStateProxy::m_proxyInstance = std::make_shared<ara::nm::proxy::NetworkStateProxy>();
        m_eh->run();
        m_eh->runExternalInterfaces();

        m_commonExtIf->registerAtEH(m_eh, "COMMON_EXT_IF", false);
    }

    void SetExpectationOnStartFindService()
    {

        ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{0};
        EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance), MockStartFindService())
            .Times(1)
            .WillOnce(Return(startFindServiceResult));
    }

    void TearDown() override
    {
        m_eh->stop();
        ara::nm::proxy::NetworkStateProxy::m_proxyInstance = nullptr;
        m_serviceInstances.clear();
        m_commonExtIf.reset();
    }

protected:
    std::shared_ptr<eh::CEventHandlerProject>                  m_eh;
    std::shared_ptr<NetworkStateProxyImpl>                     m_nm_proxy;
    ecucfg::CConfigManagerProject                              m_ecucfg;
    pluginmanager::CPluginManager                              m_plugins;
    eh::CEventNames                                            m_eventNames;
    persistency::CIPersistencyHandlerMockDelegate              m_persistency;
    std::vector<ara::nm::proxy::NetworkStateProxy::HandleType> m_serviceInstances;
    std::shared_ptr<MockCommonExternalInterface>               m_commonExtIf;
};

/// <dt>Description</dt><dd>Broadcast events to EH</dd>
/// <dt>Expected result</dt><dd>Expect networkstate plugin to receive proper events and broadcast
/// EV_NM_SET_NMH_STATE_SUCCESS on valid entries</dd>
TEST_F(CNetworkStateProxyImpl_Test, NetworkStateProxy_Bradcasting_events_to_EH)
{
    SetExpectationOnStartFindService();

    // Setting up a promise so the future mock returns the result given to netStateStatusPromies
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_value(NetworkStateType{NetworkStateType::kFullCom});
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    // Initializing the NetworkStateProxyImpl and having the MockStartFindService method return the expected result via
    // SetExpectationOnStartFindService
    m_nm_proxy = std::make_shared<NetworkStateProxyImpl>(*m_eh, m_ecucfg);
    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);

    const String event = "60000;kFullCom";
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, event);
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this, &event] { m_eh->acceptEvent(EV_NM_SET_NMH_STATE, event); },
                                               std::chrono::milliseconds(300)));
}

/// <dt>Description</dt><dd>Broadcast invalid events to EH</dd>
/// <dt>Expected result</dt><dd>Expect networkstate plugin to receive proper events and broadcast
/// EV_NM_SET_NMH_STATE_FAILED on timeout reached</dd>
TEST_F(CNetworkStateProxyImpl_Test, NetworkStateProxy_Bradcasting_events_to_EH_Failed)
{
    SetExpectationOnStartFindService();
    m_nm_proxy = std::make_shared<NetworkStateProxyImpl>(*m_eh, m_ecucfg);

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);

    const String event = "60000;kFullCom";
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_FAILED, event);
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this, &event] { m_eh->acceptEvent(EV_NM_SET_NMH_STATE, event); },
                                               std::chrono::milliseconds(2600)));
}
/// <dt>Description</dt><dd>Broadcast events to EH</dd>
/// <dt>Expected result</dt><dd>Expect multi network will be handle parallel</dd>
TEST_F(CNetworkStateProxyImpl_Test, NetworkStateProxy_Handle_multinetwork_parallel_in_success_cases)
{
    SetExpectationOnStartFindService();

    // Setting up a promise so the future mock returns the result given to netStateStatusPromies
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_value(NetworkStateType{NetworkStateType::kFullCom});
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    // Initializing the NetworkStateProxyImpl and having the MockStartFindService method return the expected result via
    // SetExpectationOnStartFindService
    m_nm_proxy = std::make_shared<NetworkStateProxyImpl>(*m_eh, m_ecucfg);
    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("50000")));
    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("30000")));
    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);

    const String event1 = "60000;kFullCom";
    const String event2 = "50000;kFullCom";
    const String event3 = "30000;kFullCom";
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, event1);
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, event2);
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, event3);
    EXPECT_TRUE(m_commonExtIf->waitForResponse(
        [&] {
            m_nm_proxy->acceptEventFromEh(EV_NM_SET_NMH_STATE, event1);
            m_nm_proxy->acceptEventFromEh(EV_NM_SET_NMH_STATE, event2);
            m_nm_proxy->acceptEventFromEh(EV_NM_SET_NMH_STATE, event3);
        },
        std::chrono::milliseconds(2600)));
}

/// <dt>Description</dt><dd>Broadcast multi events</dd>
/// <dt>Expected result</dt><dd>Expect multi network will be handle parallel</dd>
TEST_F(CNetworkStateProxyImpl_Test, NetworkStateProxy_Handle_multinetwork_parallel_in_failed_cases)
{
    SetExpectationOnStartFindService();
    m_nm_proxy = std::make_shared<NetworkStateProxyImpl>(*m_eh, m_ecucfg);

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("50000")));
    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("40000")));
    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);

    const String event1 = "60000;kFullCom";
    const String event2 = "50000;kFullCom";
    const String event3 = "40000;kFullCom";
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_FAILED, event1);
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_FAILED, event2);
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_FAILED, event3);
    EXPECT_TRUE(m_commonExtIf->waitForResponse(
        [&] {
            m_nm_proxy->acceptEventFromEh(EV_NM_SET_NMH_STATE, event1);
            m_nm_proxy->acceptEventFromEh(EV_NM_SET_NMH_STATE, event2);
            m_nm_proxy->acceptEventFromEh(EV_NM_SET_NMH_STATE, event3);
        },
        std::chrono::milliseconds(2600)));
}

/// <dt>Description</dt><dd>Retry find NM service for 3 instanceID. One succeeds on first retry, one succeeds on second
/// retry and one reach max retry</dd>
/// <dt>Expected result</dt><dd>Log show that InstanceID 60000 succeeds on first retry, 50000 succeeds on second retry
/// and 40000 reachs maximum rerty</dd>
TEST_F(CNetworkStateProxyImpl_Test, NetworkStateProxy_RetryFindNMService)
{
    SetExpectationOnStartFindService();
    
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_value(NetworkStateType{NetworkStateType::kFullCom});
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));

    m_nm_proxy = std::make_shared<NetworkStateProxyImpl>(*m_eh, m_ecucfg);

    const String validEvent1 = "60000;kFullCom";
    const String validEvent2 = "50000;kFullCom";
    const String validEvent3 = "40000;kFullCom";
    const String invalidData = "invalid_data";

    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Debug, HasSubstr("60000;kFullCom")))
        .Times(AtLeast(1));
    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Debug, HasSubstr("50000;kFullCom")))
        .Times(AtLeast(1));
    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Debug, HasSubstr("40000;kFullCom")))
        .Times(AtLeast(1));

    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Error, HasSubstr("Invalid data:")))
        .Times(AtLeast(1));

    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Warn, HasSubstr("Retry finding NM Service for instance ID: 50000 (1)")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Warn,
                      HasSubstr("Service interface from NM for instance ID: 50000 is not yet available")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Warn, HasSubstr("Retry finding NM Service for instance ID: 60000 (1)")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Warn,
                      HasSubstr("Service interface from NM for instance ID: 60000 is not yet available")))
        .Times(1);

    // Expect 60000 succeeds on first retry
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, validEvent1);
    EXPECT_TRUE(m_commonExtIf->waitForResponse(
        [&] {
            m_nm_proxy->acceptEventFromEh(EV_NM_SET_NMH_STATE, validEvent1);
            m_nm_proxy->acceptEventFromEh(EV_NM_SET_NMH_STATE, validEvent2);
            m_nm_proxy->acceptEventFromEh(EV_NM_SET_NMH_STATE, invalidData);  // Triggering invalid data case
            m_serviceInstances.push_back(
                ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
            ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
        },
        std::chrono::milliseconds(600)));

    // Add NM service for 50000
    // Send event state change for 40000 while retrying find NM service for 50000
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, validEvent2);
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, validEvent3);
    EXPECT_FALSE(m_commonExtIf->waitForResponse(
        [&] {
            m_nm_proxy->acceptEventFromEh(EV_NM_SET_NMH_STATE, validEvent3);
            m_serviceInstances.push_back(
                ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("50000")));
            ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
        },
        std::chrono::milliseconds(2600)));

    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Warn,
                                      HasSubstr("NM Service for instance ID: 60000 reached maximum times retry")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Warn, HasSubstr("Retry finding NM Service for instance ID: 60000 (2)")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Warn,
                                      HasSubstr("NM Service for instance ID: 50000 reached maximum times retry")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Warn, HasSubstr("Retry finding NM Service for instance ID: 50000 (2)")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Warn,
                                      HasSubstr("NM Service for instance ID: 40000 reached maximum times retry")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Warn, HasSubstr("Retry finding NM Service for instance ID: 40000 (2)")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Warn, HasSubstr("Retry finding NM Service for instance ID: 40000 (2)")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Warn, HasSubstr("Retry finding NM Service for instance ID: 40000 (1)")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger,
                trace(_, CLogger::LogLevel::Warn,
                      HasSubstr("Service interface from NM for instance ID: 40000 is not yet available")))
        .Times(1);
}
