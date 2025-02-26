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
/// @file      tests/VRTE_UT/nm_networkmanager/networkmanager_UT.cpp
/// @brief     TestCase implementation of network manager class
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/mock_logging.h"
#include "bosch/vrte/stm/nm/networkmanager.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_ipluginmanager.h"
#include "gmock/gmock.h"

// nm mock class
#include "bosch/vrte/stm/nm/mock_inetworkmanager.h"

// eh mock class
#include "bosch/vrte/stm/eh/mock_eventhandler.h"

using ::testing::_;

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::testing;
using namespace bosch::vrte::stm::eh::testing;
using namespace bosch::vrte::stm::nm::testing;
using namespace bosch::vrte::stm::pluginmanager::testing;

class Mock_EH : public eh::CIEventHandler
{
public:
    MOCK_METHOD2(acceptEvent, void(const uint64_t, const std::string&));
    MOCK_METHOD3(intRegisterAtEventHandler,
                 EStdReturnType(eh::CIExternalInterface& ehClient, const std::string& f_name, bool f_isSupervised));
    MOCK_METHOD3(intRemoveClientAtEventHandler,
                 EStdReturnType(eh::CIExternalInterface& ehClient, const std::string& f_name, bool f_isSupervised));
    MOCK_METHOD3(registerClient, void(CIEventAcceptor*, const std::string& f_name, bool f_isSupervised));
    MOCK_METHOD1(registerClient, void(sh::CISupervisionHandler* f_ish));
    MOCK_METHOD2(getEventInfo, std::string(uint64_t f_event, const std::string& f_data));
};
class CNetworkManagerTest : public nm::CNetworkManager
{
public:
    CNetworkManagerTest(eh::CIEventHandler& f_eh, const std::string& f_subsystemName)
        : CNetworkManager(f_eh, f_subsystemName)
    {
    }

    virtual ~CNetworkManagerTest(){};

    void callHandleEvent(uint64_t f_event, const std::string& f_data)
    {
        handleEvent(f_event, f_data);
    }

    void callAcceptEvent(uint64_t f_event, const std::string& f_data)
    {
        acceptEvent(f_event, f_data);
    }
};

class NetworkManager_Test : public ::testing::Test
{
public:
    void SetUp() override
    {
        nms = std::make_shared<CNetworkManagerTest>(m_eh, "NM");
        nms->run();
    }

protected:
    Mock_EH                              m_eh;
    std::shared_ptr<CNetworkManagerTest> nms;
};

/// <dt>Description</dt><dd>Check the getEventInfo() will be called</dd>
/// <dt>Expected result</dt><dd>handleEvent() all possible scenarios are called</dd>
TEST_F(NetworkManager_Test, check_getEventInfo_calls)
{
    EXPECT_CALL(m_eh, getEventInfo(EV_EH_SET_FG_STATE, _)).Times(0);
    EXPECT_CALL(m_eh, getEventInfo(EV_FGM_SET_FG_STATE_SUCCESS, _)).Times(1);

    nms->callHandleEvent(EV_EH_SET_FG_STATE, "UpdateFG;On");
    nms->callHandleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "UpdateFG;On");
}

/// <dt>Description</dt><dd>Check the acceptEvent() method</dd>
/// <dt>Expected result</dt><dd>A new event will be added to m_events, thus calling getEventInfo</dd>
TEST_F(NetworkManager_Test, acceptEvent_call)
{
    EXPECT_CALL(m_eh, getEventInfo(EV_FGM_SET_FG_STATE_SUCCESS, _)).Times(1);
    nms->callAcceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, "UpdateFG;On");
}

TEST_F(NetworkManager_Test,
       handleEvent__receivedEvent_EV_SH_ALIVE_TOKEN__sendEvent_EV_SH_ALIVE_TOKEN_RESPONSE_withOwnSubsystemName)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, nms->getSubsystemName())).Times(1);

    nms->callHandleEvent(EV_SH_ALIVE_TOKEN, "");
}

TEST_F(NetworkManager_Test, getSubsystemName_nameIsEqualToTheOnePassedViaConstructor)
{
    EXPECT_STREQ("NM", nms->getSubsystemName().c_str());
}
