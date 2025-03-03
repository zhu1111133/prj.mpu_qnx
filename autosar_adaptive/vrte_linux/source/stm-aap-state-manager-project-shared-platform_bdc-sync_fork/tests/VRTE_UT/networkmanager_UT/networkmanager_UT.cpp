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
/// @file      tests/VRTE_UT/networkmanager_UT/networkmanager_UT.cpp
/// @brief     Unit test of CNetworkManagerProject
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CNetworkManagerProject class.</ts_dd>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.h"
#include "bosch/vrte/stm/ecucfg/mock_flatcfg.h"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/nm/networkmanagerproject.hpp"

using ::testing::_;
using ::testing::Return;
namespace bosch
{
namespace vrte
{
namespace stm
{
class MOCK_EVENTHANDLER : public eh::CIEventHandler
{
public:
    MOCK_METHOD2(acceptEvent, void(const uint64_t, const std::string&));
    MOCK_METHOD3(intRegisterAtEventHandler,
                 EStdReturnType(eh::CIExternalInterface& ehClient, const std::string& f_name, bool f_isSupervised));
    MOCK_METHOD3(intRemoveClientAtEventHandler,
                 EStdReturnType(eh::CIExternalInterface& ehClient, const std::string& f_name, bool f_isSupervised));
    MOCK_METHOD3(registerClient, void(bosch::vrte::stm::CIEventAcceptor*, const std::string&, bool));
    MOCK_METHOD1(registerClient, void(bosch::vrte::stm::sh::CISupervisionHandler*));
    MOCK_METHOD2(getEventInfo, std::string(uint64_t f_event, const std::string& f_data));
};
namespace nm
{
namespace testing
{

class MockCConfigManagerProject : public ecucfg::CConfigManagerProject
{
public:
    MOCK_CONST_METHOD0(getNmConfig, std::shared_ptr<ecucfg::CNMConfig>());
    MOCK_CONST_METHOD0(getFGDataInfoList, const std::vector<ecucfg::FunctionGroupInfo>());
    MOCK_METHOD0(reloadEcuCfg, bool());
    MOCK_METHOD0(loadDataFromEcuCfg, bool());
};

class HelperClass : public nm::CNetworkManagerProject
{
public:
    HelperClass(eh::CIEventHandler& f_eh, ecucfg::CConfigManagerProject& f_ecucfg, const std::string& f_subsystemName)
        : CNetworkManagerProject(f_eh, f_ecucfg, f_subsystemName)
    {
    }

    virtual ~HelperClass() {}

    void callHandleEvent(uint64_t f_event, const std::string& f_data)
    {
        handleEvent(f_event, f_data);
    }
};

class NetworkManagerProject_Test : public ::testing::Test
{
public:
    void SetUp() override
    {
        m_configStorage = std::make_shared<ecucfg::CNMConfig>();
        m_configStorage->addNetworkHandleToFunctionGroupStateMapping("NM_PN1", "UpdateFG;On");
        m_configStorage->addNetworkHandleToInstanceIdMapping("NM_PN1", 60000);
    }

protected:
    stm::MOCK_EVENTHANDLER             m_ev;
    MockCConfigManagerProject          m_ecucfg;
    std::shared_ptr<HelperClass>       nms;
    std::shared_ptr<ecucfg::CNMConfig> m_configStorage;
};

/// <dt>Description</dt><dd>Test if code runs properly for EV_EH_SET_FG_STATE value </dd>
/// <dt>Expected result</dt><dd>The event is accepted with the specified parameters</dd>
TEST_F(NetworkManagerProject_Test, CheckCaseEV_EH_SET_FG_STATE_Valid_Params)
{
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_configStorage));
    EXPECT_CALL(m_ev, getEventInfo(_, "UpdateFG;On")).Times(1);
    EXPECT_CALL(m_ev, acceptEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom")).Times(1);
    nms = std::make_shared<HelperClass>(m_ev, m_ecucfg, "NM");
    nms->callHandleEvent(EV_EH_SET_FG_STATE, "UpdateFG;On");
}

/// <dt>Description</dt><dd>Test if code stops when the parameters aren't correct </dd>
/// <dt>Expected result</dt><dd>The accept method doesn't get called</dd>
TEST_F(NetworkManagerProject_Test, CheckCaseEV_EH_SET_FG_STATE_Invalid_Params)
{
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_configStorage));
    EXPECT_CALL(m_ev, getEventInfo(EV_EH_SET_FG_STATE, "UpdateFG")).Times(1);
    EXPECT_CALL(m_ev, acceptEvent(EV_EH_SET_FG_STATE, "60000;kFullCom")).Times(0);
    nms = std::make_shared<HelperClass>(m_ev, m_ecucfg, "NM");
    nms->callHandleEvent(EV_EH_SET_FG_STATE, "UpdateFG");
}

/// <dt>Description</dt><dd>Test if code calls the acceptEvent method for EV_FGM_SET_FG_STATE_INVALID and
/// EV_FGM_SET_FG_STATE_FAIL  </dd> <dt>Expected result</dt><dd>The accept method gets called</dd>
TEST_F(NetworkManagerProject_Test, CheckCaseEV_FGM_SET_FG_STATE_INVALID_Valid_Params)
{
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_configStorage));
    EXPECT_CALL(m_ev, getEventInfo(_, "UpdateFG;On")).Times(2);
    EXPECT_CALL(m_ev, acceptEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom")).Times(2);
    nms = std::make_shared<HelperClass>(m_ev, m_ecucfg, "NM");
    nms->callHandleEvent(EV_FGM_SET_FG_STATE_INVALID, "UpdateFG;On");
    nms->callHandleEvent(EV_FGM_SET_FG_STATE_FAIL, "UpdateFG;On");
}

/// <dt>Description</dt><dd>Test if code stops when the parameters aren't correct </dd>
/// <dt>Expected result</dt><dd>The accept method doesn't get called</dd>
TEST_F(NetworkManagerProject_Test, CheckCaseEV_FGM_SET_FG_STATE_INVALID_InValid_Params)
{
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_configStorage));
    EXPECT_CALL(m_ev, getEventInfo(EV_FGM_SET_FG_STATE_INVALID, "UpdateFG")).Times(1);
    EXPECT_CALL(m_ev, acceptEvent(EV_FGM_SET_FG_STATE_INVALID, "60000;kNoCom")).Times(0);
    nms = std::make_shared<HelperClass>(m_ev, m_ecucfg, "NM");
    nms->callHandleEvent(EV_FGM_SET_FG_STATE_INVALID, "UpdateFG");
}

/// <dt>Description</dt><dd>Test if code calls the getEventInfo method when EV_NM_SET_NHM_STATE_SUCCESS </dd>
/// <dt>Expected result</dt><dd>The getEventInfo method doesn't get called</dd>
TEST_F(NetworkManagerProject_Test, CheckCaseEV_NM_SET_NMH_STATE_SUCCESS)
{
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_configStorage));
    EXPECT_CALL(m_ev, getEventInfo(EV_NM_SET_NMH_STATE_SUCCESS, "UpdateFG;On")).Times(1);
    nms = std::make_shared<HelperClass>(m_ev, m_ecucfg, "NM");
    nms->callHandleEvent(EV_NM_SET_NMH_STATE_SUCCESS, "UpdateFG;On");
}

/// <dt>Description</dt><dd>Test if code goes into the default code block</dd>
/// <dt>Expected result</dt><dd>The getEventInfo method doesn't get called</dd>
TEST_F(NetworkManagerProject_Test, CheckCaseDefault)
{
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_configStorage));
    EXPECT_CALL(m_ev, getEventInfo(EV_NM_SET_NMH_STATE_SUCCESS, "UpdateFG;On")).Times(0);
    nms = std::make_shared<HelperClass>(m_ev, m_ecucfg, "NM");
    nms->callHandleEvent(0, "UpdateFG;On");
}

/// <dt>Description</dt><dd>Test if code calls the getEventInfo method when EV_EH_SET_FG_STATE </dd>
/// <dt>Expected result</dt><dd>The getEventInfo and acceptEvent methods get called</dd>
TEST_F(NetworkManagerProject_Test, CheckCaseEV_NM_NOTIFY_NMH_STATE)
{
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_configStorage));
    EXPECT_CALL(m_ev, getEventInfo(EV_NM_NOTIFY_NMH_STATE, "UpdateFG;On")).Times(1);
    EXPECT_CALL(m_ev, acceptEvent(EV_EH_SET_FG_STATE, "UpdateFG;On")).Times(1);
    nms = std::make_shared<HelperClass>(m_ev, m_ecucfg, "NM");
    nms->callHandleEvent(EV_NM_NOTIFY_NMH_STATE, "UpdateFG;On");
}

/// <dt>Description</dt><dd>Test if code calls the getEventInfo method when EV_EH_SET_FG_STATE </dd>
/// <dt>Expected result</dt><dd>The acceptEvent method does not get called</dd>
TEST_F(NetworkManagerProject_Test, CheckCaseEV_NM_NOTIFY_NMH_STATE_invalid)
{
    m_configStorage->clearStorage();
    m_configStorage->addNetworkHandleToFunctionGroupStateMapping("NM_PN1", "");
    m_configStorage->addNetworkHandleToInstanceIdMapping("NM_PN1", 60000);
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_configStorage));
    EXPECT_CALL(m_ev, getEventInfo(EV_NM_NOTIFY_NMH_STATE, "")).Times(1);
    EXPECT_CALL(m_ev, acceptEvent(EV_EH_SET_FG_STATE, "")).Times(0);
    nms = std::make_shared<HelperClass>(m_ev, m_ecucfg, "NM");
    nms->callHandleEvent(EV_NM_NOTIFY_NMH_STATE, "");
}

/// <dt>Description</dt><dd>Receive SH Alive Token event from EH</dd>
/// <dt>Expected result</dt><dd>Send Alive Token Response to EH</dd>
TEST_F(NetworkManagerProject_Test, acceptEventFromEh_respondToShAliveToken)
{
    nms = std::make_shared<HelperClass>(m_ev, m_ecucfg, "NM");
    EXPECT_CALL(m_ev, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, "NM")).Times(1);
    nms->callHandleEvent(EV_SH_ALIVE_TOKEN, "");
}

}  // namespace testing
}  // namespace nm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
