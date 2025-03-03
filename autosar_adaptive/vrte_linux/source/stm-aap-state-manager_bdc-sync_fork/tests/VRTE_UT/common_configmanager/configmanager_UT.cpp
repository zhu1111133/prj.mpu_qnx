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
/// @file      tests/VRTE_UT/common_configmanager/configmanager_UT.cpp
/// @brief     Unit tests for STM class ecucfg::CConfigManager
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CConfigManager class.</ts_dd>

#include "bosch/vrte/stm/ecucfg/configmanager.hpp"

#include <gtest/gtest.h>

class ConfigManager_Test : public ::testing::Test
{
protected:
    void SetUp() override {}
};

/// <dt>Description</dt><dd>Deriving from ConfigManager is successful</dd>
/// <dt>Expected result</dt><dd>Derived class is initialized with no errors</dd>
TEST_F(ConfigManager_Test, initializeWithNoError)
{
    struct CConfigManagerImpl : public bosch::vrte::stm::ecucfg::CConfigManager
    {
        CConfigManagerImpl()
            : bosch::vrte::stm::ecucfg::CConfigManager()
        {
        }

        const std::vector<bosch::vrte::stm::ecucfg::FunctionGroupInfo> getFGDataInfoList() const override
        {
            return {};
        }

        bool getFGDataInfo(bosch::vrte::stm::ecucfg::FunctionGroupInfo& fgInfo,
                           const std::string&                           f_fgname) const override
        {
            static_cast<void>(fgInfo);
            static_cast<void>(f_fgname);
            return true;
        }

        std::shared_ptr<bosch::vrte::stm::ecucfg::CNMConfig> getNmConfig() const override
        {
            std::shared_ptr<bosch::vrte::stm::ecucfg::CNMConfig> configStorage;
            return configStorage;
        }
        bool reloadEcuCfg() override
        {
            return true;
        }

        bool getStmConfigParameter(std::string& /*f_parameterValue*/,
                                   const std::string& /*f_parameterName*/,
                                   const std::string& /*f_shortNameOfMachine*/,
                                   const std::string& /*f_shortNameOfStmModuleInstantiation*/) const override
        {
            return true;
        }

        std::chrono::milliseconds getDuration(const std::string& /*f_parameter*/,
                                              std::chrono::milliseconds f_defaultValue) const override
        {
            return f_defaultValue;
        }
    };

    EXPECT_NO_THROW(CConfigManagerImpl{});
    EXPECT_TRUE(CConfigManagerImpl{}.getFGDataInfoList().empty());
    EXPECT_NO_THROW(CConfigManagerImpl{}.getNmConfig());
    EXPECT_TRUE(CConfigManagerImpl{}.reloadEcuCfg());
    std::string result;
    EXPECT_FALSE(CConfigManagerImpl{}.getFGRecoveryAction(result, 0U, ""));

    std::string result_1;
    EXPECT_TRUE(CConfigManagerImpl{}.getStmConfigParameter(result_1, "", "", ""));
}
