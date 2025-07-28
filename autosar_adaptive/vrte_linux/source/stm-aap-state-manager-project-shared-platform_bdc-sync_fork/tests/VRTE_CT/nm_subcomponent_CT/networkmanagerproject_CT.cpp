//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/nm_subcomponent_CT/networkmanagerproject_CT.cpp
/// @brief     Component tests for STM class nm::CNetworkManagerProject
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>
#include <thread>

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

#ifdef ARA_VERSION_20_11
#include "bosch/vrte/ecucfg/EcuCfgClientInclude.h"
#include "bosch/vrte/ecucfg/EcuCfgClientIncludePlus.h"
#else  // for AR21-11
// FlatCfg header - always needed
#include "flatcfg/flatcfg.h"
// One or more headers for the configuration
#include "stm_flatcfg_generated.h"
#endif

#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"

#define protected public
#include "bosch/vrte/stm/nm/networkmanagerproject.hpp"
#undef protected
#include "bosch/vrte/stm/ecucfg/nmconfig.hpp"
#include "helper/eh_client_receiver.hpp"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::nm;

/// @brief CNetworkManagerProject Test class
class CNetworkManagerProject_Test : public ::testing::Test
{
public:
    CNetworkManagerProject_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        m_ecucfg.reloadEcuCfg();
        m_eh          = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_ecucfg, m_eventNames, m_persistency);
        nm            = std::make_shared<CNetworkManagerProject>(*m_eh, m_ecucfg, "NM");
        nmProxyHelper = std::make_shared<NetworkStateProxyImplHelper>(*m_eh);
        m_eh->registerClient(nm.get(), nm->getSubsystemName(), false);
        m_eh->run();
        m_eh->runExternalInterfaces();
        nm->run();
    }

    void TearDown() override
    {
        m_eh->stop();
    }

protected:
    std::shared_ptr<eh::CEventHandlerProject>      m_eh;
    std::shared_ptr<CNetworkManagerProject>        nm;
    std::shared_ptr<NetworkStateProxyImplHelper>   nmProxyHelper;
    ecucfg::CConfigManagerProject                  m_ecucfg;
    pluginmanager::CPluginManager                  m_plugins;
    eh::CEventNames                                m_eventNames;
    persistency::testing::CMockIPersistencyHandler m_persistency;
};

/// <dt>Description</dt><dd>Flatcfg parsing at startup</dd>
/// <dt>Expected result</dt><dd>ARXML configuration is parsed and we have one mapping saved inside CNMConfig, each
/// container</dd>
TEST_F(CNetworkManagerProject_Test, NetworkManagerProject_StartupFlatCfgParsing)
{
    int32_t     expectedInstanceId    = 60000;
    std::string expectedNmHandle      = "NM_NetworkHandle_PN1";
    std::string expectedFgGroup       = "PlatformFG";
    std::string expectedNmStatus      = "kFullCom";
    std::string functionGroupToSearch = expectedFgGroup + ";On";

    EXPECT_EQ(nm->m_configStorage->getNetworkHandleByFunctionGroup(expectedFgGroup), expectedNmHandle);
    EXPECT_EQ(nm->m_configStorage->getInstanceIdByNetworkHandle(expectedNmHandle), expectedInstanceId);
    EXPECT_EQ(nm->m_configStorage->getNetworkStatusFromFunctionGroup(functionGroupToSearch, expectedNmHandle),
              expectedNmStatus);

    EXPECT_EQ(nm->m_configStorage->getNetworkHandleToFunctionGroupStateMappings().size(), 1);
    EXPECT_EQ(nm->m_configStorage->getNetworkHandleToInstanceIdMappings().size(), 1);

    nm->m_configStorage->clearStorage();

    EXPECT_EQ(nm->m_configStorage->getNetworkHandleToFunctionGroupStateMappings().size(), 0);
    EXPECT_EQ(nm->m_configStorage->getNetworkHandleToInstanceIdMappings().size(), 0);
}

/// <dt>Description</dt><dd>Broadcast events to EH</dd>
/// <dt>Expected result</dt><dd>Expect NM subcomponent to receive proper events and broadcast EV_NM_SET_NMH_STATE</dd>
TEST_F(CNetworkManagerProject_Test, NetworkManagerProject_Bradcasting_events_to_EH)
{
    nmProxyHelper->registerToEh();

    nm->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    // Check that proxy helper has successfuly registered to EH
    EXPECT_TRUE(nmProxyHelper->m_ehRegistration);
    // No event should be broadcasted because we don't have a configuration mapped to DefaultFG function group
    EXPECT_EQ(nmProxyHelper->m_requested_event, 0);
    EXPECT_EQ(nmProxyHelper->m_event_data, "");

    std::string event = "PlatformFG;On";
    nm->acceptEvent(EV_EH_SET_FG_STATE, event);
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    // An event should be broadcasted because we have a configuration mapped to PlatformFG function group
    EXPECT_EQ(nmProxyHelper->m_requested_event, EV_NM_SET_NMH_STATE);
    EXPECT_EQ(nmProxyHelper->m_event_data, "60000;kFullCom");
}

/// <dt>Description</dt><dd>Broadcast invalid events to EH</dd>
/// <dt>Expected result</dt><dd>Expect NM subcomponent to receive the invalid event and properly rollback the NM
/// state/dd>
TEST_F(CNetworkManagerProject_Test, NetworkManagerProject_Bradcasting_invalid_event_to_EH)
{
    nmProxyHelper->registerToEh();
    nmProxyHelper->m_sendInvalidEvent = true;
    std::string event                 = "PlatformFG;On";
    nm->acceptEvent(EV_EH_SET_FG_STATE, event);
    // Delay that allows NM subcomponent to receive the successfull event
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    EXPECT_EQ(nmProxyHelper->m_requested_event, EV_NM_SET_NMH_STATE);
    EXPECT_EQ(nmProxyHelper->m_event_data, "60000;kFullCom");

    // Delay, because after approximately 300ms an invalid event will be sent by the helper class
    // This event shoul be handled by NM subcomponent and revert the previous set that was done to NM
    std::this_thread::sleep_for(std::chrono::milliseconds(400));

    EXPECT_EQ(nmProxyHelper->m_requested_event, EV_NM_SET_NMH_STATE);
    EXPECT_EQ(nmProxyHelper->m_event_data, "60000;kNoCom");
}
