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
/// @file      tests/VRTE_UT/common_nmconfig_UT/nmconfig_UT.cpp
/// @brief     Unit test of CNMConfig
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CNMConfig class.</ts_dd>

#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"

#define private public
#define protected public
#include "bosch/vrte/stm/ecucfg/nmconfig.cpp"
#undef private
#undef protected

#include <gtest/gtest.h>

namespace stm    = bosch::vrte::stm;
namespace ecucfg = stm::ecucfg;

using ::testing::_;
using ::testing::AnyNumber;

class CNMConfig_Test : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*stm::g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        m_cfg = std::make_shared<ecucfg::CNMConfig>();
    }
    void TearDown()
    {
        m_cfg.reset();
        StateManagementTest::TearDown();
    }

protected:
    std::shared_ptr<ecucfg::CNMConfig> m_cfg;
};

/// <dt>Description</dt><dd>Test if code adds a new element in the NetworkHandleToFunctionGroupStateMapping</dd>
/// <dt>Expected result</dt><dd>A new element is added</dd>
TEST_F(CNMConfig_Test, CheckAddNetworkHandleToStateMachineMapping)
{
    m_cfg->addNetworkHandleToStateMachineMapping("Handle1", "A");
    EXPECT_EQ(m_cfg->m_NetworkHandleToStateMachinesMappings.size(), 1);
}

/// <dt>Description</dt><dd>Test if code adds a new element in the NetworkHandleToInstanceIdMapping(</dd>
/// <dt>Expected result</dt><dd>A new element is added</dd>
TEST_F(CNMConfig_Test, CheckAddNetworkHandleToInstanceIdMapping)
{
    m_cfg->addNetworkHandleToInstanceIdMapping("Handle1", 0);
    EXPECT_EQ(m_cfg->getNetworkHandleToInstanceIdMappings().size(), 1);
}

/// <dt>Description</dt><dd>Test if code clears the NetworkHandleToFunctionGroupStateMapping and
/// NetworkHandleToInstanceIdMapping lists</dd> <dt>Expected result</dt><dd>The lists are empty</dd>
TEST_F(CNMConfig_Test, CheckClearStorage)
{
    m_cfg->addNetworkHandleToStateMachineMapping("Handle0", "A");
    m_cfg->addNetworkHandleToInstanceIdMapping("Handle1", 0);

    m_cfg->clearStorage();

    EXPECT_EQ(m_cfg->m_NetworkHandleToStateMachinesMappings.size(), 0);
    EXPECT_EQ(m_cfg->getNetworkHandleToInstanceIdMappings().size(), 0);
}

/// <dt>Description</dt><dd>Test if the instance id is returned from the network hangle</dd>
/// <dt>Expected result</dt><dd>The instance id is returneds</dd>
TEST_F(CNMConfig_Test, CheckGetInstanceIdByNetworkHandle)
{
    m_cfg->addNetworkHandleToInstanceIdMapping("Handle1", 0);
    int32_t result;

    result = m_cfg->getInstanceIdByNetworkHandle("Handle1");

    EXPECT_EQ(result, 0);
}

/// <dt>Description</dt><dd>Test if the getter getStateMachinesByNetworkHandle works properly</dd>
/// <dt>Expected result</dt><dd>The function group gets returned</dd>
TEST_F(CNMConfig_Test, CheckGetStateMachinesByNetworkHandle)
{
    m_cfg->init();
    m_cfg->addNetworkHandleToStateMachineMapping("NM_PN1", "StateMachine_1");
    m_cfg->addNetworkHandleToStateMachineMapping("NM_PN1", "StateMachine_2");
    m_cfg->addNetworkHandleToStateMachineMapping("NM_PN1", "StateMachine_2");
    stm::Vector<stm::String> result;
    stm::Vector<stm::String> expectedResult{"StateMachine_1", "StateMachine_2"};
    result = m_cfg->getStateMachinesByNetworkHandle("NM_PN1");
    EXPECT_EQ(result, expectedResult);
}

/// <dt>Description</dt><dd>Test if the getter getNetworkHandleByInstanceId works properly</dd>
/// <dt>Expected result</dt><dd>The network handle gets returned</dd>
TEST_F(CNMConfig_Test, CheckGetNetworkHandleByInstanceId)
{
    m_cfg->init();
    m_cfg->addNetworkHandleToInstanceIdMapping("NM_PN1", 60000);
    stm::String result;
    result = m_cfg->getNetworkHandleByInstanceId("60000");
    EXPECT_EQ(result, stm::String("NM_PN1"));
    result = m_cfg->getNetworkHandleByInstanceId("invalid");
    EXPECT_EQ(result, stm::String(""));
}

/// <dt>Description</dt><dd>Query undefined keys from the storage</dd>
/// <dt>Expected result</dt><dd>Receive default values</dd>
TEST_F(CNMConfig_Test, QueryUndefinedKeys)
{
    uint32_t                 expectedInstanceId      = 0;
    stm::String              expectedNmHandle        = "";
    stm::String              expectedNmStatus        = "kNoCom";
    stm::String              undefinedFNetworkHandle = "UndefinedHandle";
    stm::String              undefinedInstanceId     = "12345678";
    stm::Vector<stm::String> expectedStateMachines{};

    m_cfg->init();
    m_cfg->addNetworkHandleToInstanceIdMapping("NM_PN1", 60000);
    m_cfg->addNetworkHandleToStateMachineMapping("Handle1", "A");

    EXPECT_EQ(m_cfg->getNetworkHandleByInstanceId(undefinedInstanceId), expectedNmHandle);
    EXPECT_EQ(m_cfg->getStateMachinesByNetworkHandle(undefinedFNetworkHandle), expectedStateMachines);
    EXPECT_EQ(m_cfg->getInstanceIdByNetworkHandle(undefinedFNetworkHandle), expectedInstanceId);
}
