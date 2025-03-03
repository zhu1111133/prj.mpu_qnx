//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/ecucfg/mock_configmanagerproject.hpp
/// @brief     Mock class for CConfigManagerProject
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_CONFIGMANAGERPROJECT_HPP_INCLUDED
#define MOCK_CONFIGMANAGERPROJECT_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include "bosch/vrte/stm/mock_base.hpp"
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
    MOCK_CONST_METHOD1(loadStmFlatBuffer, bool(std::vector<std::shared_ptr<void>>&));
    MOCK_CONST_METHOD1(getStmLogLevel, bool(CLogger::LogLevel&));
    MOCK_CONST_METHOD0(getNmConfig, std::shared_ptr<CNMConfig>());
    MOCK_CONST_METHOD0(getFGDataInfoList, Vector<FunctionGroupInfo>());
    MOCK_CONST_METHOD2(getFGDataInfo, bool(FunctionGroupInfo&, const String&));
    MOCK_METHOD0(reloadEcuCfg, bool());
    MOCK_METHOD0(loadDataFromEcuCfg, bool());
    MOCK_CONST_METHOD4(getStmConfigParameter,bool(String&, const String&, const String&, const String&));
    MOCK_CONST_METHOD0(getAliveReferenceCycle, std::chrono::milliseconds());
    MOCK_CONST_METHOD0(getExpectedAliveIndications, uint32_t());
    MOCK_CONST_METHOD0(getStmSafeMemoryPoolSize, size_t());
    MOCK_CONST_METHOD2(getDuration,
                       std::chrono::milliseconds(const String&, std::chrono::milliseconds));
    MOCK_CONST_METHOD0(getStateMachineInfoList, const Vector<StateMachineInfo>());
    MOCK_CONST_METHOD0(getStateMachineActionItemList, const Vector<StateMachineActionItemList>());
    MOCK_CONST_METHOD0(getStateMachineServiceInstanceSpecifiers, const Vector<ServiceInstanceSpecifier>());
    MOCK_CONST_METHOD0(getStateMachineNotifications, const Vector<StateMachineNotification>());
};

MockCConfigManagerProject* mockCConfigManagerProjectPtr = nullptr;

bool CConfigManagerProject::loadStmFlatBuffer(std::vector<std::shared_ptr<void>>& f_swClBufferList) const
{
    return mockCConfigManagerProjectPtr->loadStmFlatBuffer(f_swClBufferList);
}

bool CConfigManagerProject::getStmLogLevel(CLogger::LogLevel& logLevel) const
{
    return mockCConfigManagerProjectPtr->getStmLogLevel(logLevel);
}

size_t CConfigManagerProject::getStmSafeMemoryPoolSize() const
{
    return mockCConfigManagerProjectPtr->getStmSafeMemoryPoolSize();
}

std::chrono::milliseconds CConfigManagerProject::getDuration(const bosch::vrte::stm::String& f_parameter,
                                                             std::chrono::milliseconds       f_default) const
{
    auto                     ret = f_default;
    bosch::vrte::stm::String durationStr;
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

const Vector<FunctionGroupInfo> CConfigManagerProject::getFGDataInfoList() const
{
    return mockCConfigManagerProjectPtr->getFGDataInfoList();
}

bool CConfigManagerProject::getFGDataInfo(FunctionGroupInfo& f_fgInfo, const String& f_fgname) const
{
     return mockCConfigManagerProjectPtr->getFGDataInfo(f_fgInfo, f_fgname);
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

bool CConfigManagerProject::getStmConfigParameter(
    String&       f_parameterValue,
    const String& f_parameterName,
    const String& f_shortNameOfMachine,
    const String& f_shortNameOfStmModuleInstantiation) const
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

const Vector<ServiceInstanceSpecifier> CConfigManagerProject::getStateMachineServiceInstanceSpecifiers() const
{
    return mockCConfigManagerProjectPtr->getStateMachineServiceInstanceSpecifiers();
}

const Vector<StateMachineNotification> CConfigManagerProject::getStateMachineNotifications() const
{
    return mockCConfigManagerProjectPtr->getStateMachineNotifications();
}

const Vector<StateMachineInfo> CConfigManagerProject::getStateMachineInfoList() const
{
    return mockCConfigManagerProjectPtr->getStateMachineInfoList();
}

const Vector<StateMachineActionItemList>
CConfigManagerProject::getStateMachineActionItemList() const
{
    return mockCConfigManagerProjectPtr->getStateMachineActionItemList();
}

CConfigManagerProject::CConfigManagerProject() {}

CREATE_MOCK_INSTANCE(MockCConfigManagerProject, mockCConfigManagerProjectPtr);

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif
