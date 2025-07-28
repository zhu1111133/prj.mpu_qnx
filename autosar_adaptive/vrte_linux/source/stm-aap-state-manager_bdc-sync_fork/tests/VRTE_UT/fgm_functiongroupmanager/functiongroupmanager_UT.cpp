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
/// @file      tests/VRTE_UT/fgm_functiongroupmanager/functiongroupmanager_UT.cpp
/// @brief     TestCase implementation of function group manager class
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#include "gmock/gmock.h"

#define private public
#define protected public
#include "bosch/vrte/stm/fgm/functiongroupmanager.hpp"
#undef private
#undef protected

#include "bosch/vrte/stm/eh/mock_eventhandler.h"
#include "bosch/vrte/stm/fgm/mock_ifunctiongroup.hpp"

// includes for dummy tests (to be removed)
#include "bosch/vrte/stm/fgm/mock_functiongroup.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_ipluginmanager.h"

#include <chrono>
#include <condition_variable>
#include <mutex>

using ::testing::_;
using ::testing::InvokeWithoutArgs;
using ::testing::Ref;
using ::testing::ReturnRef;

using namespace bosch::vrte::stm;

class FunctionGroupManager_Test : public StateManagementTest
{
public:
    FunctionGroupManager_Test()
        : m_fgm(m_eh, "FGM")
    {
    }

    void SetUp() override
    {
        m_fgm.m_functionGroups.push_back(std::make_shared<fgm::CIFunctionGroupMockDelegate>());
        EXPECT_CALL(*fgm::g_mockCIFunctionGroup, getName()).WillRepeatedly(ReturnRef(m_fgName));
    }

protected:
    eh::testing::CMockEventHandler m_eh;
    fgm::CFunctionGroupManager     m_fgm;
    std::string                    m_fgName{"MachineFG"};
};

/// <dt>Description</dt><dd>Test the funcion group manager handles event EV_EH_SET_FG_STATE</dd>
/// <dt>Expected result</dt><dd>Find out function group and call acceptEvent successfully.</dd>
TEST_F(FunctionGroupManager_Test, handleEvent_setFunctiongroupState)
{
    EXPECT_CALL(*fgm::g_mockCIFunctionGroup, acceptEvent(EV_EH_SET_FG_STATE, "Startup")).Times(1);
    m_fgm.handleEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({m_fgName}, "Startup"));
}

/// <dt>Description</dt><dd>Test the funcion group manager cannot parse event data </dd>
/// <dt>Expected result</dt><dd>Cannot find function group and call acceptEvent.</dd>
TEST_F(FunctionGroupManager_Test, handleEvent_setFunctiongroupState_notParseData)
{
    EXPECT_CALL(*fgm::g_mockCIFunctionGroup, acceptEvent(EV_EH_SET_FG_STATE, "Startup")).Times(0);
    m_fgm.handleEvent(EV_EH_SET_FG_STATE, "MachineFG::Startup");
}

/// <dt>Description</dt><dd>Test the funcion group manager cannot find event data </dd>
/// <dt>Expected result</dt><dd>Cannot found function group and call acceptEvent.</dd>
TEST_F(FunctionGroupManager_Test, handleEvent_setFunctiongroupState_notFoundFunctionGroup)
{
    EXPECT_CALL(*fgm::g_mockCIFunctionGroup, acceptEvent(EV_EH_SET_FG_STATE, "Startup")).Times(0);
    m_fgm.handleEvent(EV_EH_SET_FG_STATE, "MachineFG123;Startup");
}

/// <dt>Description</dt><dd>Test the funcion group manager handle normal events </dd>
/// <dt>Expected result</dt><dd>Find out function group and call acceptEvent successfully.</dd>
TEST_F(FunctionGroupManager_Test, handleEvent_normalEvents)
{
    EXPECT_CALL(*fgm::g_mockCIFunctionGroup, acceptEvent(0xAABBCCDD, "FG_01;State_A")).Times(1);
    m_fgm.handleEvent(0xAABBCCDD, "FG_01;State_A");
}

TEST_F(FunctionGroupManager_Test,
       handleEvent__receivedAliveTokenEventWithResponseFlagIsTrue_sendAliveTokenResponseEventWithOwnSubsystemName)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_fgm.getSubsystemName())).Times(1);
    m_fgm.handleEvent(EV_SH_ALIVE_TOKEN, std::string());
}

TEST_F(FunctionGroupManager_Test,
       handleEvent__receivedAliveTokenEventWithResponseFlagIsFalse_aliveTokenResponseEventIsNotSent)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, _)).Times(0);

    m_fgm.stopSendingAliveTokenResponse();

    m_fgm.handleEvent(EV_SH_ALIVE_TOKEN, "");
}

TEST_F(FunctionGroupManager_Test, getSubsystemName_nameIsEqualToTheOnePassedViaConstructor)
{
    EXPECT_STREQ("FGM", m_fgm.getSubsystemName().c_str());
}

TEST_F(FunctionGroupManager_Test, stopSendingAliveTokenResponse__aliveTokenResponseFlagChangesFromTrueToFalse)
{
    EXPECT_TRUE(m_fgm.m_sendAliveTokenResponse);

    m_fgm.stopSendingAliveTokenResponse();

    EXPECT_FALSE(m_fgm.m_sendAliveTokenResponse);
}

TEST_F(FunctionGroupManager_Test, isSendAliveTokenResponse__withRelatedMemberVariableIsTrue__returnTrue)
{
    m_fgm.m_sendAliveTokenResponse = true;

    EXPECT_TRUE(m_fgm.isSendAliveTokenResponse());
}

TEST_F(FunctionGroupManager_Test, isSendAliveTokenResponse__withRelatedMemberVariableIsTrue__returnFalse)
{
    m_fgm.m_sendAliveTokenResponse = false;

    EXPECT_FALSE(m_fgm.isSendAliveTokenResponse());
}

TEST_F(FunctionGroupManager_Test, acceptEvent_eventloopActive_eventForwardedToFunctionGroup)
{
    std::mutex              mutex;
    std::condition_variable condition;
    bool                    eventReceived{false};

    EXPECT_CALL(*fgm::g_mockCIFunctionGroup, acceptEvent(EV_EH_SET_FG_STATE, "Startup"))
        .WillOnce(InvokeWithoutArgs([&]() {
            std::unique_lock<std::mutex> lock(mutex);
            eventReceived = true;
            condition.notify_all();
        }));

    m_fgm.run();

    std::unique_lock<std::mutex> lock(mutex);
    m_fgm.acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({m_fgName}, "Startup"));
    EXPECT_TRUE(condition.wait_for(lock, std::chrono::seconds(5), [&eventReceived]() { return eventReceived; }));
}

// The following tests are only to show how to use the new mocks in additional use-cases. (to be removed)

TEST_F(FunctionGroupManager_Test, Dummy_class_has_functiongroup_member)
{
    // We have to subclass CFunctionGroup, because it is still abstract due to setState().
    class CFunctionGroupProject : public fgm::CFunctionGroup
    {
    public:
        CFunctionGroupProject(const std::string&              f_name,
                              const std::string&              f_pluginName,
                              eh::CIEventHandler&             f_eh,
                              pluginmanager::CIPluginManager& f_pluginManager,
                              fgm::CIFunctionGroupManager&    f_fgm)
            : fgm::CFunctionGroup(f_name, f_pluginName, f_eh, f_pluginManager, f_fgm)
        {
        }

        void setState(const std::string& f_state) override
        {
            static_cast<void>(f_state);
        }
    };

    // Class under test creates CFunctionGroup objects.
    class CFunctionGroupManagerProject : public fgm::CFunctionGroupManager
    {
    public:
        CFunctionGroupManagerProject(eh::CIEventHandler& f_eh, pluginmanager::CIPluginManager& f_pluginManager)
            : fgm::CFunctionGroupManager(f_eh, "FGM")
        {
            m_functionGroups.push_back(
                std::make_shared<CFunctionGroupProject>("FG1", "FG1", f_eh, f_pluginManager, *this));
            m_functionGroups.push_back(
                std::make_shared<CFunctionGroupProject>("FG2", "FG2", f_eh, f_pluginManager, *this));

            for (auto& fg : m_functionGroups)
            {
                fg->acceptEvent(42, "42");
            }
        }
    };

    pluginmanager::testing::CMockIPluginManager pluginManager;

    EXPECT_CALL(*fgm::g_mockCFunctionGroup, mockConstructor("FG1", "FG1", Ref(m_eh), Ref(pluginManager), ::testing::_));
    EXPECT_CALL(*fgm::g_mockCFunctionGroup, mockConstructor("FG2", "FG2", Ref(m_eh), Ref(pluginManager), ::testing::_));
    EXPECT_CALL(*fgm::g_mockCFunctionGroup, mockDestructor()).Times(2);
    EXPECT_CALL(*fgm::g_mockCFunctionGroup, acceptEvent(42, "42")).Times(2);

    CFunctionGroupManagerProject fgm(m_eh, pluginManager);
}

void foo(std::unique_ptr<fgm::CIFunctionGroup>&& f_takeOwnership)
{
    std::unique_ptr<fgm::CIFunctionGroup> owned(std::move(f_takeOwnership));
    owned->acceptEvent(42, "42");
}

TEST_F(FunctionGroupManager_Test, Dummy_pass_unique_ptr)
{
    EXPECT_CALL(*fgm::g_mockCIFunctionGroup, acceptEvent(42, "42"));
    foo(std::make_unique<fgm::CIFunctionGroupMockDelegate>());
}
