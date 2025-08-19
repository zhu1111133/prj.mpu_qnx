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
/// @file      tests/VRTE_UT/fgm_functiongroupmanager_UT/functiongroupmanager_UT.cpp
/// @brief     TestCase implementation of function group manager class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "gmock/gmock.h"

#define private public
#define protected public
#include "bosch/vrte/stm/fgm/functiongroupmanager.hpp"
#undef private
#undef protected

#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/fgm/mock_ifunctiongroup.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"

// includes for dummy tests (to be removed)
#include "bosch/vrte/stm/fgm/mock_functiongroup.hpp"

#include <chrono>
#include <condition_variable>
#include <mutex>

using ::testing::_;
using ::testing::InvokeWithoutArgs;
using ::testing::Ref;
using ::testing::ReturnRef;

using namespace bosch::vrte::stm;

/// @defgroup FunctionGroupManager_Test FunctionGroupManager unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: FunctionGroupManager_Test
///     :id: TS_UNIT_FunctionGroupManager_Test
///     :tags: test_equi_class
///
///     Tests acceptEvent, getFunctionGroup, getSubsystemName,isSendAliveTokenResponse and handleEvent functions of FunctionGroupManager under different scenarios.
///
/// @endverbatim
class FunctionGroupManager_Test : public StateManagementTest
{
public:
    FunctionGroupManager_Test()
        : m_fgm(m_eh, "FGM")
    {
    }

    void SetUp() override
    {
        m_fg = std::make_shared<fgm::CIFunctionGroupMockDelegate>();
        m_fgm.m_functionGroups.push_back(m_fg);
        EXPECT_CALL(*fgm::g_mockCIFunctionGroup, getName()).WillRepeatedly(ReturnRef(m_fgName));
    }

    void TearDown() override
    {
        EXPECT_CALL(*g_mockCEventLoop, stop()).Times(1);
    }

protected:
    eh::CIEventHandlerMockDelegate                    m_eh;
    fgm::CFunctionGroupManager                        m_fgm;
    String                                            m_fgName{"MachineFG"};
    std::shared_ptr<fgm::CIFunctionGroupMockDelegate> m_fg;
};

TEST_F(FunctionGroupManager_Test,
       handleEvent__receivedAliveTokenEventWithResponseFlagIsTrue_sendAliveTokenResponseEventWithOwnSubsystemName)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_fgm.getSubsystemName())).Times(1);
    m_fgm.handleEvent(EV_SH_ALIVE_TOKEN, String());
}

TEST_F(FunctionGroupManager_Test,
       handleEvent__receivedAliveTokenEventWithResponseFlagIsFalse_aliveTokenResponseEventIsNotSent)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, _)).Times(0);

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

TEST_F(FunctionGroupManager_Test, getFunctionGroupMethodTest)
{
    auto succesRet = m_fgm.getFunctionGroup("MachineFG");
    EXPECT_EQ("MachineFG", succesRet->getName());

    auto failedRet = m_fgm.getFunctionGroup("Invalid");
    EXPECT_EQ(failedRet, nullptr);
}

TEST_F(FunctionGroupManager_Test, handleEvent_defaultCase)
{
    EXPECT_CALL(*g_mockCEventLoop, start()).Times(1);
    EXPECT_CALL(*fgm::g_mockCIFunctionGroup, acceptEvent(_, _)).Times(1);

    m_fgm.run();
    m_fgm.handleEvent(EV_EH_CLIENT_DEREGISTERED, "data");
}

TEST_F(FunctionGroupManager_Test, acceptEvent)
{
    EXPECT_CALL(*g_mockCEventLoop, push(EV_EH_CLIENT_DEREGISTERED, _)).Times(1);

    m_fgm.acceptEvent(EV_EH_CLIENT_DEREGISTERED, "data");
}

// The following tests are only to show how to use the new mocks in additional use-cases. (to be removed)

TEST_F(FunctionGroupManager_Test, Dummy_class_has_functiongroup_member)
{
    // We have to subclass CFunctionGroup, because it is still abstract due to setState().
    class CFunctionGroupProject : public fgm::CFunctionGroup
    {
    public:
        CFunctionGroupProject(const String& f_name, eh::CIEventHandler& f_eh, fgm::CIFunctionGroupManager& f_fgm)
            : fgm::CFunctionGroup(f_name, f_eh, f_fgm)
        {
        }

        void setState(const String& f_state) override
        {
            static_cast<void>(f_state);
        }
        void stopEventHandling(){};
    };

    // Class under test creates CFunctionGroup objects.
    class CFunctionGroupManagerProject : public fgm::CFunctionGroupManager
    {
    public:
        CFunctionGroupManagerProject(eh::CIEventHandler& f_eh)
            : fgm::CFunctionGroupManager(f_eh, "FGM")
        {
            m_functionGroups.push_back(std::make_shared<CFunctionGroupProject>("FG1", f_eh, *this));
            m_functionGroups.push_back(std::make_shared<CFunctionGroupProject>("FG2", f_eh, *this));

            for (auto& fg : m_functionGroups)
            {
                fg->acceptEvent(42, "42");
            }
        }
    };

    EXPECT_CALL(*fgm::mockCFunctionGroupPtr, acceptEvent(42, bosch::vrte::stm::String("42"))).Times(2);

    EXPECT_CALL(*g_mockCEventLoop, stop()).Times(1);

    CFunctionGroupManagerProject fgm(m_eh);
}

void foo(std::unique_ptr<fgm::CIFunctionGroup>&& f_takeOwnership)
{
    std::unique_ptr<fgm::CIFunctionGroup> owned(std::move(f_takeOwnership));
    owned->acceptEvent(42, "42");
}

TEST_F(FunctionGroupManager_Test, Dummy_pass_unique_ptr)
{
    auto fgMock = std::make_unique<fgm::CIFunctionGroupMockDelegate>();
    EXPECT_CALL(*fgm::g_mockCIFunctionGroup, acceptEvent(42, String("42")));
    foo(std::move(fgMock));
}
