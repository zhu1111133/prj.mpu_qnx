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
/// @file      libs/common/include/bosch/vrte/stm/ecucfg/iconfigmanager.hpp
/// @brief     Interface definition for Config Manager class.
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_ECUCFG_ICONFIGMANAGER_HPP_INCLUDED
#define BOSCH_VRTE_STM_ECUCFG_ICONFIGMANAGER_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/nmconfig.hpp"
#include "bosch/vrte/stm/event.hpp"
#include <chrono>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{

/// @brief  Function Group information struct
///         This struct contains FG name, FG initialized state, list of FG state and PHM recovery actions mapping
struct FunctionGroupInfo
{
    std::string                     m_fgName;
    std::string                     m_fgInitState;
    std::vector<std::string>        m_fgStateList;
    std::map<uint32_t, std::string> m_fgRecoveryActions;
    bool m_hasTriggerInOutInterface;  //! Flag indicating if the Function group has a TriggerInOut interface
};

/// @brief  STM Configuration struct
///         This struct contains shortname of Machine, shortname of StmModuleInstantiation, parameter name and parameter
///         value mapping
struct StmConfigInfo
{
    std::string                        m_shortNameOfMachine;
    std::string                        m_shortNameOfStmModuleInstantiation;
    std::map<std::string, std::string> m_parameter;  // parameterName - parameterValue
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
    virtual const std::vector<FunctionGroupInfo> getFGDataInfoList() const = 0;

    /// @brief      Get Function Group configuration based on function group name
    ///
    /// @param[out] f_fgInfo Function group information structure if the return value is "true"
    /// @param[in] f_fgname function group name
    /// @return     true if something found, false else
    virtual bool getFGDataInfo(FunctionGroupInfo& f_fgInfo, const std::string& f_fgname) const = 0;

    /// @brief      Get recovery action from config
    ///
    /// @param[out] f_action string where an action will be returned if the return value is "true"
    /// @param[in] f_error  error used for find the recoveryation in the mapping
    /// @param[in] f_fgName function group name
    /// @return     true if something found, false else
    virtual bool
    getFGRecoveryAction(std::string& f_action, const uint32_t f_error, const std::string& f_fgName) const = 0;

    /// @brief Returns the STM-NM configuration
    ///
    /// @return object containing the STM-NM configuration
    virtual std::shared_ptr<CNMConfig> getNmConfig() const = 0;

    /// @brief      Reload the data from ECUCFG file
    ///
    /// @return     true (Success) or false (Failure)
    virtual bool reloadEcuCfg() = 0;

    /// @brief      Get parameter value of STM configuration in the configuration
    ///
    /// @param[out] f_parameterValue string where a parameter value will be returned if the return value is "true"
    /// @param[in]  f_parameterName  string used for find the f_parameterValue in the mapping
    /// @param[in]  f_shortNameOfMachine shortname of Machine in the configuration
    /// @param[in]  f_shortNameOfStmModuleInstantiation shortname of StmModuleInstantiation in the configuration
    /// @return     true if something found, false else
    virtual bool getStmConfigParameter(std::string&       f_parameterValue,
                                       const std::string& f_parameterName,
                                       const std::string& f_shortNameOfMachine,
                                       const std::string& f_shortNameOfStmModuleInstantiation) const = 0;

    /// @brief      Get duration from config
    ///
    /// @param[in]  f_parameterName  string used for find the f_parameterValue
    /// @param[in]  f_defaultValue default value will be used in case parameter is not found
    /// @return     duration in milliseconds
    virtual std::chrono::milliseconds getDuration(const std::string&        f_parameter,
                                                  std::chrono::milliseconds f_defaultValue) const = 0;
};

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_ECUCFG_ICONFIGMANAGER_HPP_INCLUDED
