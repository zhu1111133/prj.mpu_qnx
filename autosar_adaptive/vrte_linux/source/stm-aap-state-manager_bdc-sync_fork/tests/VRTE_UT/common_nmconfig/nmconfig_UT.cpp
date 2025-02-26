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
/// @file      tests/VRTE_UT/common_nmconfig/nmconfig_UT.cpp
/// @brief     Unit test of CNMConfig
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CNMConfig class.</ts_dd>

#include "bosch/vrte/stm/ecucfg/nmconfig.hpp"
#include <gtest/gtest.h>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{
namespace testing
{

class CNMConfig_Test : public ::testing::Test
{
public:
    void SetUp() override
    {
        m_cfg = std::make_shared<CNMConfig>();
    }

protected:
    std::shared_ptr<CNMConfig> m_cfg;
};

/// <dt>Description</dt><dd>Test if code adds a new element in the NetworkHandleToFunctionGroupStateMapping</dd>
/// <dt>Expected result</dt><dd>A new element is added</dd>
TEST_F(CNMConfig_Test, CheckAddNetworkHandleToFunctionGroupStateMapping)
{
    m_cfg->addNetworkHandleToFunctionGroupStateMapping("Handle1", "A");
    EXPECT_EQ(m_cfg->getNetworkHandleToFunctionGroupStateMappings().size(), 1);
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
    m_cfg->addNetworkHandleToFunctionGroupStateMapping("Handle0", "A");
    m_cfg->addNetworkHandleToInstanceIdMapping("Handle1", 0);

    m_cfg->clearStorage();

    EXPECT_EQ(m_cfg->getNetworkHandleToFunctionGroupStateMappings().size(), 0);
    EXPECT_EQ(m_cfg->getNetworkHandleToInstanceIdMappings().size(), 0);
}

/// <dt>Description</dt><dd>Test if the getter works properly for the NetworkHandle from a FunctionGroup</dd>
/// <dt>Expected result</dt><dd>The network handle gets returned</dd>
TEST_F(CNMConfig_Test, CheckGetNetworkHandleByFunctionGroup)
{
    m_cfg->addNetworkHandleToFunctionGroupStateMapping("Handle0", "A");
    std::string result;

    result = m_cfg->getNetworkHandleByFunctionGroup("A");

    EXPECT_EQ(result, "Handle0");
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

/// <dt>Description</dt><dd>Test the network status from the Function Group </dd>
/// <dt>Expected result</dt><dd>Either kFullCom or kNoCom gets returned</dd>
TEST_F(CNMConfig_Test, CheckGetNetworkStatusFromFunctionGroup)
{
    m_cfg->addNetworkHandleToFunctionGroupStateMapping("Handle0", "A");
    std::string result;

    result = m_cfg->getNetworkStatusFromFunctionGroup("A", "Handle0");

    EXPECT_EQ(result, "kFullCom");
}

/// <dt>Description</dt><dd>Test if the getter getFunctionGroupByNetworkHandle works properly</dd>
/// <dt>Expected result</dt><dd>The function group gets returned</dd>
TEST_F(CNMConfig_Test, CheckGetFunctionGroupByNetworkHandle)
{
    m_cfg->init();
    m_cfg->addNetworkHandleToFunctionGroupStateMapping("NM_PN1", "UpdateFG::On");
    std::string result;
    result = m_cfg->getFunctionGroupByNetworkHandle("NM_PN1");
    EXPECT_EQ(result, "UpdateFG::On");
}

/// <dt>Description</dt><dd>Test if the getter getNetworkHandleByInstanceId works properly</dd>
/// <dt>Expected result</dt><dd>The network handle gets returned</dd>
TEST_F(CNMConfig_Test, CheckGetNetworkHandleByInstanceId)
{
    m_cfg->init();
    m_cfg->addNetworkHandleToInstanceIdMapping("NM_PN1", 60000);
    std::string result;
    result = m_cfg->getNetworkHandleByInstanceId("60000");
    EXPECT_EQ(result, "NM_PN1");
    result = m_cfg->getNetworkHandleByInstanceId("invalid");
    EXPECT_EQ(result, "");
}

/// <dt>Description</dt><dd>Query undefined keys from the storage</dd>
/// <dt>Expected result</dt><dd>Receive default values</dd>
TEST_F(CNMConfig_Test, QueryUndefinedKeys)
{
    uint32_t    expectedInstanceId      = -1;
    std::string expectedNmHandle        = "";
    std::string expectedFgGroup         = "";
    std::string expectedNmStatus        = "kNoCom";
    std::string undefinedFG             = "UndefinedFG";
    std::string undefinedFNetworkHandle = "UndefinedHandle";
    std::string undefinedInstanceId     = "12345678";

    m_cfg->init();
    m_cfg->addNetworkHandleToInstanceIdMapping("NM_PN1", 60000);
    m_cfg->addNetworkHandleToFunctionGroupStateMapping("Handle1", "A");

    EXPECT_EQ(m_cfg->getNetworkHandleByFunctionGroup(undefinedFG), expectedNmHandle);
    EXPECT_EQ(m_cfg->getNetworkHandleByInstanceId(undefinedInstanceId), expectedNmHandle);
    EXPECT_EQ(m_cfg->getFunctionGroupByNetworkHandle(undefinedFNetworkHandle), expectedFgGroup);
    EXPECT_EQ(m_cfg->getInstanceIdByNetworkHandle(undefinedFNetworkHandle), expectedInstanceId);
    EXPECT_EQ(m_cfg->getNetworkStatusFromFunctionGroup(undefinedFG, undefinedFNetworkHandle), expectedNmStatus);
}

}  // namespace testing
}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
