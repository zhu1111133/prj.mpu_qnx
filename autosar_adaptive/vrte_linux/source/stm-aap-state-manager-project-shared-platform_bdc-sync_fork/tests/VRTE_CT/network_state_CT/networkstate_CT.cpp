//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/network_state_CT/networkstate_CT.cpp
/// @brief     Component tests for NetworkStateProxyImpl
/// @copyright Robert Bosch GmbH 2018-2021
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
#include "helper/eh_client_receiver.hpp"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::eh;

using ::testing::AtLeast;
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
class CNetworkStateProxyImpl_Test : public ::testing::Test
{
public:
    CNetworkStateProxyImpl_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        m_ecucfg.reloadEcuCfg();
        m_eh = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_ecucfg, m_eventNames, m_persistency);
        ara::nm::proxy::NetworkStateProxy::m_proxyInstance = std::make_shared<ara::nm::proxy::NetworkStateProxy>();
        nmProjectHelper                                    = std::make_shared<NetworkManagerProjectHelper>(*m_eh);
        m_eh->run();
        m_eh->runExternalInterfaces();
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
    }

protected:
    std::shared_ptr<eh::CEventHandlerProject>      m_eh;
    std::shared_ptr<NetworkStateProxyImpl>         m_nm_proxy;
    ecucfg::CConfigManagerProject                  m_ecucfg;
    std::shared_ptr<NetworkManagerProjectHelper>   nmProjectHelper;
    pluginmanager::CPluginManager                  m_plugins;
    eh::CEventNames                                m_eventNames;
    persistency::testing::CMockIPersistencyHandler m_persistency;
};

/// <dt>Description</dt><dd>Broadcast events to EH</dd>
/// <dt>Expected result</dt><dd>Expect networkstate plugin to receive proper events and broadcast
/// EV_NM_SET_NMH_STATE_SUCCESS on valid entries</dd>
TEST_F(CNetworkStateProxyImpl_Test, NetworkStateProxy_Bradcasting_events_to_EH)
{
    SetExpectationOnStartFindService();

    // Setting up a promise so the future mock returns the result given to netStateStatusPromies
    ara::core::Promise<ara::nm::NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_value(ara::nm::NetworkStateType{ara::nm::NetworkStateType::kFullCom});
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    // Initializing the NetworkStateProxyImpl and having the MockStartFindService method return the expected result via
    // SetExpectationOnStartFindService
    m_nm_proxy = std::make_shared<NetworkStateProxyImpl>(*m_eh, m_ecucfg);
    ara::com::InstanceIdentifier inst("60000");
    m_nm_proxy->m_proxies.insert({inst, ara::nm::proxy::NetworkStateProxy::m_proxyInstance});

    nmProjectHelper->registerToEh();

    m_nm_proxy->acceptEventFromEh(0, "60000;kFullCom");
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    // Check that proxy helper has successfuly registered to EH
    EXPECT_TRUE(nmProjectHelper->m_ehRegistration);
    EXPECT_EQ(nmProjectHelper->m_requested_event, 0);
    EXPECT_EQ(nmProjectHelper->m_event_data, "");

    std::string event = "60000;kFullCom";
    m_nm_proxy->acceptEventFromEh(EV_NM_SET_NMH_STATE, event);
    EXPECT_TRUE(nmProjectHelper->waitForCondition(std::chrono::milliseconds(300)));
    EXPECT_EQ(nmProjectHelper->m_requested_event, EV_NM_SET_NMH_STATE_SUCCESS);
    EXPECT_EQ(nmProjectHelper->m_event_data, "60000;kFullCom");
}

/// <dt>Description</dt><dd>Broadcast invalid events to EH</dd>
/// <dt>Expected result</dt><dd>Expect networkstate plugin to receive proper events and broadcast
/// EV_NM_SET_NMH_STATE_FAILED on timeout reached</dd>
TEST_F(CNetworkStateProxyImpl_Test, NetworkStateProxy_Bradcasting_events_to_EH_Failed)
{
    SetExpectationOnStartFindService();
    m_nm_proxy = std::make_shared<NetworkStateProxyImpl>(*m_eh, m_ecucfg);
    ara::com::InstanceIdentifier inst("60000");
    m_nm_proxy->m_proxies.insert({inst, ara::nm::proxy::NetworkStateProxy::m_proxyInstance});

    nmProjectHelper->registerToEh();
    std::string event = "60000;kFullCom";

    m_nm_proxy->acceptEventFromEh(EV_NM_SET_NMH_STATE, event);
    // TimeoutRequest is 2500 so we're waiting a bit more so the timeout was reached and after that we're checking the
    // values
    EXPECT_TRUE(nmProjectHelper->waitForCondition(std::chrono::milliseconds(2600)));

    EXPECT_EQ(nmProjectHelper->m_requested_event, EV_NM_SET_NMH_STATE_FAILED);
    EXPECT_EQ(nmProjectHelper->m_event_data, "60000;kFullCom");
}
