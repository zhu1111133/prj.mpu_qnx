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

#ifndef MOCK_CONFIGMANAGERPROJECT_H_INCLUDED
#define MOCK_CONFIGMANAGERPROJECT_H_INCLUDED

#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "mock_base.h"
namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{

/// @brief: Mock implementation of cm::CConfigManagerProject
class MockCConfigManagerProject
{
public:
    MOCK_CONST_METHOD0(getNmConfig, std::shared_ptr<CNMConfig>());
    MOCK_CONST_METHOD0(getFGDataInfoList, std::vector<bosch::vrte::stm::ecucfg::FunctionGroupInfo>());
    MOCK_CONST_METHOD2(getFGDataInfo, bool(FunctionGroupInfo&, const std::string&));
    MOCK_METHOD0(reloadEcuCfg, bool());
    MOCK_METHOD0(loadDataFromEcuCfg, bool());
    MOCK_CONST_METHOD4(getStmConfigParameter,
                       bool(std::string&, const std::string&, const std::string&, const std::string&));
    MOCK_CONST_METHOD0(getAliveReferenceCycle, std::chrono::milliseconds());
    MOCK_CONST_METHOD0(getExpectedAliveIndications, uint32_t());
};

MockCConfigManagerProject* mockCConfigManagerProjectPtr = nullptr;

bool CConfigManagerProject::getFGRecoveryAction(std::string&, const uint32_t, const std::string&) const
{
    return false;
}

std::chrono::milliseconds CConfigManagerProject::getDuration(const std::string&        f_parameter,
                                                             std::chrono::milliseconds f_default) const
{
    auto        ret = f_default;
    std::string durationStr;
    if (getStmConfigParameter(durationStr, f_parameter, ecucfg::SHORTNAME_MACHINE,
                              ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION))
    {
        uint32_t durationInt;
        if (ToUint32(durationStr, durationInt))
        {
            ret = std::chrono::seconds(static_cast<int64_t>(durationInt));
        }
    }

    return ret;
}

const std::vector<bosch::vrte::stm::ecucfg::FunctionGroupInfo> CConfigManagerProject::getFGDataInfoList() const
{
    return mockCConfigManagerProjectPtr->getFGDataInfoList();
}

bool CConfigManagerProject::getFGDataInfo(FunctionGroupInfo& f_gInfo, const std::string& f_fgName) const
{
    return mockCConfigManagerProjectPtr->getFGDataInfo(f_gInfo, f_fgName);
}

bool CConfigManagerProject::reloadEcuCfg()
{
    return mockCConfigManagerProjectPtr->reloadEcuCfg();
}

bool CConfigManagerProject::loadDataFromEcuCfg()
{
    return mockCConfigManagerProjectPtr->loadDataFromEcuCfg();
}

std::shared_ptr<CNMConfig> CConfigManagerProject::getNmConfig() const
{
    return mockCConfigManagerProjectPtr->getNmConfig();
}

void CConfigManagerProject::showFGDataInfoList() {}

bool CConfigManagerProject::getStmConfigParameter(std::string&       f_parameterValue,
                                                  const std::string& f_parameterName,
                                                  const std::string& f_shortNameOfMachine,
                                                  const std::string& f_shortNameOfStmModuleInstantiation) const
{
    return mockCConfigManagerProjectPtr->getStmConfigParameter(f_parameterValue, f_parameterName, f_shortNameOfMachine,
                                                               f_shortNameOfStmModuleInstantiation);
}

std::chrono::milliseconds CConfigManagerProject::getAliveReferenceCycle() const
{
    return mockCConfigManagerProjectPtr->getAliveReferenceCycle();
}

uint CConfigManagerProject::getExpectedAliveIndications() const
{
    return mockCConfigManagerProjectPtr->getExpectedAliveIndications();
}

CConfigManagerProject::CConfigManagerProject() {}

CREATE_MOCK_INSTANCE(MockCConfigManagerProject, mockCConfigManagerProjectPtr);

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif
