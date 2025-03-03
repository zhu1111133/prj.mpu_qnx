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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/ecucfg/mock_iconfigmanager.hpp
/// @brief     Mock of CIConfigManager
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_ICONFIGMANAGER_HPP_INCLUDED
#define MOCK_ICONFIGMANAGER_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/mock_base.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{
class Mock_CIConfigManager
{
public:
    MOCK_CONST_METHOD0(getFGDataInfoList, const Vector<FunctionGroupInfo>());
    MOCK_CONST_METHOD2(getFGDataInfo, bool(FunctionGroupInfo&, const String&));
    MOCK_CONST_METHOD0(getNmConfig, std::shared_ptr<CNMConfig>());
    MOCK_METHOD0(reloadEcuCfg, bool());
    MOCK_CONST_METHOD4(getStmConfigParameter, bool(String&, const String&, const String&, const String&));
    MOCK_CONST_METHOD2(getDuration, std::chrono::milliseconds(const String&, std::chrono::milliseconds));
    MOCK_CONST_METHOD0(getStateMachineInfoList, const Vector<StateMachineInfo>());
    MOCK_CONST_METHOD0(getStateMachineActionItemList, const Vector<StateMachineActionItemList>());
    MOCK_CONST_METHOD0(getStateMachineServiceInstanceSpecifiers, const Vector<ServiceInstanceSpecifier>());
    MOCK_CONST_METHOD0(getStateMachineNotifications, const Vector<StateMachineNotification>());
};

Mock_CIConfigManager* g_mockCIConfigManager = nullptr;
CREATE_MOCK_INSTANCE(Mock_CIConfigManager, g_mockCIConfigManager);

class CIConfigManagerMockDelegate : public CIConfigManager
{
public:
    const Vector<FunctionGroupInfo> getFGDataInfoList() const
    {
        return g_mockCIConfigManager->getFGDataInfoList();
    }

    bool getFGDataInfo(FunctionGroupInfo& f_fgInfo, const String& f_fgname) const
    {
        return g_mockCIConfigManager->getFGDataInfo(f_fgInfo, f_fgname);
    }

    std::shared_ptr<CNMConfig> getNmConfig() const
    {
        return g_mockCIConfigManager->getNmConfig();
    }

    bool reloadEcuCfg()
    {
        return g_mockCIConfigManager->reloadEcuCfg();
    }

    bool getStmConfigParameter(String&       f_parameterValue,
                               const String& f_parameterName,
                               const String& f_shortNameOfMachine,
                               const String& f_shortNameOfStmModuleInstantiation) const
    {
        return g_mockCIConfigManager->getStmConfigParameter(f_parameterValue, f_parameterName, f_shortNameOfMachine,
                                                            f_shortNameOfStmModuleInstantiation);
    }

    std::chrono::milliseconds getDuration(const String& f_parameter, std::chrono::milliseconds f_defaultValue) const
    {
        return g_mockCIConfigManager->getDuration(f_parameter, f_defaultValue);
    }

    const Vector<ServiceInstanceSpecifier> getStateMachineServiceInstanceSpecifiers() const override
    {
        return g_mockCIConfigManager->getStateMachineServiceInstanceSpecifiers();
    }

    const Vector<StateMachineNotification> getStateMachineNotifications() const override
    {
        return g_mockCIConfigManager->getStateMachineNotifications();
    }

    const Vector<StateMachineInfo> getStateMachineInfoList() const override
    {
        return g_mockCIConfigManager->getStateMachineInfoList();
    }

    const Vector<StateMachineActionItemList> getStateMachineActionItemList() const override
    {
        return g_mockCIConfigManager->getStateMachineActionItemList();
    }
};
}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // MOCK_ICONFIGMANAGER_HPP_INCLUDED
