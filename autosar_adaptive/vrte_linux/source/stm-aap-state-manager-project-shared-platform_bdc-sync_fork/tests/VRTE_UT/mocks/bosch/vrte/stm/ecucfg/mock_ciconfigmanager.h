//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
//=============================================================================

#ifndef MOCK_CICONFIGMANAGER_H_INCLUDED
#define MOCK_CICONFIGMANAGER_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"

#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{

class MockCIConfigManager
{
public:
    MOCK_CONST_METHOD0(getFGDataInfoList, const std::vector<FunctionGroupInfo>());
    MOCK_CONST_METHOD2(getFGDataInfo, bool(FunctionGroupInfo&, const std::string&));
    MOCK_CONST_METHOD3(getFGRecoveryAction, bool(std::string&, const uint32_t, const std::string&));
    MOCK_CONST_METHOD0(getNmConfig, std::shared_ptr<CNMConfig>());
    MOCK_METHOD0(reloadEcuCfg, bool());
    MOCK_CONST_METHOD4(getStmConfigParameter,
                       bool(std::string&, const std::string&, const std::string&, const std::string&));
    MOCK_CONST_METHOD2(getDuration, std::chrono::milliseconds(const std::string&, std::chrono::milliseconds));
};

MockCIConfigManager* mockCIConfigManagerPtr = nullptr;

class StubCIConfigManager : public CIConfigManager
{
public:
    StubCIConfigManager() = default;
    const std::vector<FunctionGroupInfo> getFGDataInfoList() const override
    {
        return mockCIConfigManagerPtr->getFGDataInfoList();
    }
    bool getFGDataInfo(FunctionGroupInfo& f_gInfo, const std::string& f_fgName) const override
    {
        return mockCIConfigManagerPtr->getFGDataInfo(f_gInfo, f_fgName);
    }
    bool reloadEcuCfg() override
    {
        return mockCIConfigManagerPtr->reloadEcuCfg();
    }
    std::shared_ptr<CNMConfig> getNmConfig() const override
    {
        return mockCIConfigManagerPtr->getNmConfig();
    }
    bool getFGRecoveryAction(std::string& f_action, const uint32_t f_error, const std::string& f_fgName) const override
    {
        return mockCIConfigManagerPtr->getFGRecoveryAction(f_action, f_error, f_fgName);
    }
    bool getStmConfigParameter(std::string&       f_parameterValue,
                               const std::string& f_parameterName,
                               const std::string& f_shortNameOfMachine,
                               const std::string& f_shortNameOfStmModuleInstantiation) const override
    {
        return mockCIConfigManagerPtr->getStmConfigParameter(f_parameterValue, f_parameterName, f_shortNameOfMachine,
                                                             f_shortNameOfStmModuleInstantiation);
    }
    std::chrono::milliseconds getDuration(const std::string& f_parameter, std::chrono::milliseconds f_default) const
    {
        return mockCIConfigManagerPtr->getDuration(f_parameter, f_default);
    }
};

CREATE_MOCK_INSTANCE(MockCIConfigManager, mockCIConfigManagerPtr);

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif
