//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2025 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/include/bosch/vrte/stm/ecucfg/iconfigmanager.hpp
/// @brief     Interface definition for Config Manager class.
/// @copyright Robert Bosch GmbH 2018-2025
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_ECUCFG_ICONFIGMANAGER_HPP_INCLUDED
#define BOSCH_VRTE_STM_ECUCFG_ICONFIGMANAGER_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/nmconfig.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/types.hpp"
#include <chrono>
#include <cstdint>
#include <map>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{

/// @brief  Function Group information struct
///         This struct contains FG name, Autosar path of FG, FG initialized state, list of FG state.
struct FunctionGroupInfo
{
    String         m_fgName{};
    String         m_fgARPath{};
    String         m_fgInitState{};
    Vector<String> m_fgStateList{};
    bool           m_hasTriggerInOutInterface{};  //! Flag indicating if the Function group has a TriggerInOut interface
};

/// @brief  STM Configuration struct
///         This struct contains shortname of Machine, shortname of StmModuleInstantiation, parameter name and parameter
///         value mapping
struct StmConfigInfo
{
    String              m_shortNameOfMachine{};
    String              m_shortNameOfStmModuleInstantiation{};
    Map<String, String> m_parameter{};  // parameterName - parameterValue
};

/// @brief  STM State Machine lookup table item struct
struct TransitionRequestTableItems
{
    String m_stmTriggerEventName{};
    String m_assumedCurrentState{};
    String m_nextState{};
    String m_itemType{};
};

/// @brief  STM State Machine action item list struct
struct StateMachineActionItemList
{
    String         m_actionListName{};
    String         m_affectedState{};
    Vector<String> m_modeDeclarationGroupReferences{};
    String         m_currentActionListTimeout{};
};

/// @brief  STM State Machine information struct
struct StateMachineInfo
{
    String                              m_stateMachineName{};
    String                              m_serviceInstanceNameReferred{};
    Vector<TransitionRequestTableItems> m_lookUpTable{};
    Vector<String>                      m_stateMachineStateDefinitions{};
    String                              m_stmStateMachineInitialMode{};
    String                              m_stmStateMachineFinalMode{};
    String                              m_stmStateMachineFunctionality_Type{};
    String                              m_stmStateMachinePrepareUpdate{};
    String                              m_stmStateMachinePrepareRollback{};
    String                              m_stmStateMachineVerifyUpdate{};
    String                              m_stmStateMachineRestartState{};
    String                              m_stmStateMachineContinueUpdate{};
    String                              m_stmStateMachineAfterUpdate{};
};

/// @brief  STM State Machine Notification struct
struct StateMachineNotification
{
    String   m_stateMachineName{};
    String   m_serviceInstanceNameReferred{};
    String   m_specifier_path{};
    uint32_t m_serviceId{};
};

/// @brief  STM Service Instance struct
struct ServiceInstanceSpecifier
{
    String   m_ruleContextKey{};
    String   m_specifier_path{};
    uint32_t m_instanceId{};
    uint16_t m_serviceId{};
    String   m_mappedStateMachine{};
};

class CIConfigManager
{
public:
    /// @brief Default destructor
    ///
    virtual ~CIConfigManager() = default;

    /// @brief      Get list of Function Group configurations
    ///
    /// @return     List of FG data information
    virtual const Vector<FunctionGroupInfo> getFGDataInfoList() const = 0;

    /// @brief      Get list of State Machine configurations
    ///
    /// @return     List of State Machine data
    virtual const Vector<StateMachineInfo> getStateMachineInfoList() const = 0;

    /// @brief      Get list of Action Item Lists configurations
    ///
    /// @return     List of ActionItemLists informationStateMachineActionItemList
    virtual const Vector<StateMachineActionItemList> getStateMachineActionItemList() const = 0;

    /// @brief      Get Function Group configuration based on function group name
    ///
    /// @param[out] f_fgInfo Function group information structure if the return value is "true"
    /// @param[in] f_fgname function group name
    /// @return     true if something found, false else
    virtual bool getFGDataInfo(FunctionGroupInfo& f_fgInfo, const String& f_fgname) const = 0;

    /// @brief Returns the STM-NM configuration
    ///
    /// @return object containing the STM-NM configuration
    virtual std::shared_ptr<CNMConfig> getNmConfig() const = 0;

    /// @brief Returns the state machine service instance IDs that have been parsed from the ARXML configuration
    ///
    /// @return vector containing the state machine service IDs
    virtual const Vector<ServiceInstanceSpecifier> getStateMachineServiceInstanceSpecifiers() const = 0;

    /// @brief Returns the network state instance IDs that have been parsed from the ARXML configuration
    ///
    /// @return vector containing the network state service IDs
    virtual const Vector<ServiceInstanceSpecifier> getNetworkStateInstanceSpecifiers() const = 0;

    /// @brief Returns the state machine notifications that have been parsed from the ARXML configuration
    ///
    /// @return vector containng the state machine notifications
    virtual const Vector<StateMachineNotification> getStateMachineNotifications() const = 0;

    /// @brief      Reload the data from ECUCFG file
    /// @param      f_forceReload boolean to either force the reload or not
    /// @return     true (Success) or false (Failure)
    virtual bool reloadEcuCfg(bool f_forceReload) = 0;

    /// @brief      Get parameter value of STM configuration in the configuration
    ///
    /// @param[out] f_parameterValue string where a parameter value will be returned if the return value is "true"
    /// @param[in]  f_parameterName  string used for find the f_parameterValue in the mapping
    /// @return     true if something found, false else
    virtual bool getStmConfigParameter(String& f_parameterValue, const String& f_parameterName) const = 0;

    /// @brief      Get duration from config
    ///
    /// @param[in]  f_parameterName  string used for find the f_parameterValue
    /// @param[in]  f_defaultValue default value will be used in case parameter is not found
    /// @return     duration in milliseconds
    virtual std::chrono::milliseconds getDuration(const String&             f_parameter,
                                                  std::chrono::milliseconds f_defaultValue) const = 0;

    /// @brief      Returns the vector containing the disabled plugins in the ARXML configuration
    ///
    /// @return     vector containing the names of the disabled plugins
    virtual const Vector<String> getDisabledPlugins() const = 0;
};

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_ECUCFG_ICONFIGMANAGER_HPP_INCLUDED
