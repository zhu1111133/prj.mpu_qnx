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
/// @file      tests/VRTE_UT/common_configmanager_UT/configmanager_UT.cpp
/// @brief     Unit tests for STM class ecucfg::CConfigManager
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CConfigManager class.</ts_dd>

#include "bosch/vrte/stm/ecucfg/configmanager.hpp"
#include "bosch/vrte/stm/ecucfg/mock_nmconfig.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/types.hpp"

#include <gtest/gtest.h>

namespace stm    = bosch::vrte::stm;
namespace ecucfg = stm::ecucfg;

using ::testing::_;

// Derive class of CConfigManager
class CConfigManagerImpl : public ecucfg::CConfigManager
{
public:
    CConfigManagerImpl()
        : ecucfg::CConfigManager()
    {
    }

    const stm::Vector<ecucfg::FunctionGroupInfo> getFGDataInfoList() const override
    {
        return {};
    }

    bool getFGDataInfo(ecucfg::FunctionGroupInfo& fgInfo, const stm::String& f_fgname) const override
    {
        static_cast<void>(fgInfo);
        static_cast<void>(f_fgname);
        return true;
    }

    const stm::Vector<ecucfg::ServiceInstanceSpecifier>
    getStateMachineServiceInstanceSpecifiers() const override
    {
        return {};
    }

    const stm::Vector<ecucfg::StateMachineNotification> getStateMachineNotifications() const override
    {
        return {};
    }

    const stm::Vector<ecucfg::StateMachineInfo> getStateMachineInfoList() const override
    {
        return {};
    }

    const stm::Vector<ecucfg::StateMachineActionItemList> getStateMachineActionItemList() const override
    {
        return {};
    }

    std::shared_ptr<ecucfg::CNMConfig> getNmConfig() const override
    {
        std::shared_ptr<ecucfg::CNMConfig> configStorage = std::make_shared<ecucfg::CNMConfig>();
        return configStorage;
    }
    bool reloadEcuCfg() override
    {
        return true;
    }

    bool getStmConfigParameter(stm::String& /*f_parameterValue*/,
                               const stm::String& /*f_parameterName*/,
                               const stm::String& /*f_shortNameOfMachine*/,
                               const stm::String& /*f_shortNameOfStmModuleInstantiation*/) const override
    {
        return true;
    }

    std::chrono::milliseconds getDuration(const  stm::String& /*f_parameter*/,
                                          std::chrono::milliseconds f_defaultValue) const override
    {
        return f_defaultValue;
    }
};
class ConfigManager_Test : public StateManagementTest
{
protected:
    std::shared_ptr<CConfigManagerImpl> m_configManager;
    std::chrono::milliseconds           mili = std::chrono::milliseconds(1);
};

/// <dt>Description</dt><dd>Deriving from ConfigManager is successful</dd>
/// <dt>Expected result</dt><dd>Derived class is initialized with no errors</dd>
TEST_F(ConfigManager_Test, initializeWithNoError)
{
    EXPECT_CALL(*stm::g_mockCLogger, trace(_, _, _)).Times(1);
    m_configManager = std::make_shared<CConfigManagerImpl>();
    EXPECT_TRUE(nullptr != m_configManager);

    m_configManager->getNmConfig();

    EXPECT_TRUE(m_configManager->getFGDataInfoList().empty());
    EXPECT_TRUE(m_configManager->reloadEcuCfg());

    stm::String result{};
    EXPECT_TRUE(m_configManager->getStmConfigParameter(result, "", "", ""));
    EXPECT_EQ(mili.count(), m_configManager->getDuration("", mili).count());

    m_configManager.reset();
}
