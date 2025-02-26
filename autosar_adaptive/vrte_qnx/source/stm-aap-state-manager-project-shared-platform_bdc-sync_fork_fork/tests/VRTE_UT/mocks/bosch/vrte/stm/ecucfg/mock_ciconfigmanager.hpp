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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp
/// @brief     Mock class for CIConfigManager
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_CICONFIGMANAGER_HPP_INCLUDED
#define MOCK_CICONFIGMANAGER_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"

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
    MOCK_CONST_METHOD0(getFGDataInfoList, const Vector<FunctionGroupInfo>());
    MOCK_CONST_METHOD2(getFGDataInfo, bool(FunctionGroupInfo&, const String&));
    MOCK_CONST_METHOD0(getNmConfig, std::shared_ptr<CNMConfig>());
    MOCK_METHOD0(reloadEcuCfg, bool());
    MOCK_CONST_METHOD4(getStmConfigParameter,
                       bool(String&, const String&, const String&, const String&));
    MOCK_CONST_METHOD2(getDuration,
                       std::chrono::milliseconds(const String&, std::chrono::milliseconds));
    MOCK_CONST_METHOD0(getStateMachineInfoList, const Vector<StateMachineInfo>());
    MOCK_CONST_METHOD0(getStateMachineActionItemList, const Vector<StateMachineActionItemList>());
    MOCK_CONST_METHOD0(getStateMachineServiceInstanceSpecifiers, const Vector<ServiceInstanceSpecifier>());
    MOCK_CONST_METHOD0(getStateMachineNotifications, const Vector<StateMachineNotification>());
};

MockCIConfigManager* mockCIConfigManagerPtr = nullptr;
CREATE_MOCK_INSTANCE(MockCIConfigManager, mockCIConfigManagerPtr);

class CIConfigManagerMockDelegate : public CIConfigManager
{
public:
    CIConfigManagerMockDelegate() = default;
    const Vector<FunctionGroupInfo> getFGDataInfoList() const override
    {
        return mockCIConfigManagerPtr->getFGDataInfoList();
    }
    bool getFGDataInfo(FunctionGroupInfo& f_gInfo, const String& f_fgName) const override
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
    bool getStmConfigParameter(String&       f_parameterValue,
                               const String& f_parameterName,
                               const String& f_shortNameOfMachine,
                               const String& f_shortNameOfStmModuleInstantiation) const override
    {
        return mockCIConfigManagerPtr->getStmConfigParameter(f_parameterValue, f_parameterName, f_shortNameOfMachine,
                                                             f_shortNameOfStmModuleInstantiation);
    }
    std::chrono::milliseconds getDuration(const String& f_parameter,
                                          std::chrono::milliseconds       f_default) const
    {
        return mockCIConfigManagerPtr->getDuration(f_parameter, f_default);
    }

    const Vector<ServiceInstanceSpecifier> getStateMachineServiceInstanceSpecifiers() const override
    {
        return mockCIConfigManagerPtr->getStateMachineServiceInstanceSpecifiers();
    }

    const Vector<StateMachineNotification> getStateMachineNotifications() const override
    {
        return mockCIConfigManagerPtr->getStateMachineNotifications();
    }

    const Vector<StateMachineInfo> getStateMachineInfoList() const override
    {
        return mockCIConfigManagerPtr->getStateMachineInfoList();
    }

    const Vector<StateMachineActionItemList> getStateMachineActionItemList() const override
    {
        return mockCIConfigManagerPtr->getStateMachineActionItemList();
    }
};

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif
