//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/ecucfg/configmanagerproject.hpp
/// @brief     Config Manager Project header file
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_ECUCFG_CONFIGMANAGERPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_ECUCFG_CONFIGMANAGERPROJECT_HPP_INCLUDED

#include <chrono>
#include <list>
#include <mutex>
#include <string>
#include <vector>
// FlatCfg header - always needed
#include "flatcfg/flatcfg.h"

#include "bosch/vrte/stm/ecucfg/configmanager.hpp"
#include "bosch/vrte/stm/ecucfg/nmconfig.hpp"

// forward declaration
namespace STMFlatBuffer
{
class STMEcuCfg;
}

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{
class CConfigManagerProject : public CConfigManager
{
public:
    CConfigManagerProject();

    ~CConfigManagerProject() override = default;

    /// @brief This method gets the data information from STM ECUCFG file
    ///
    /// @return                     Success (true) or Failure (false)
    bool loadDataFromEcuCfg();

    /// @brief loads the STM-NM configuration into an internal data base. Before loading any previous configuration is
    /// removed.
    ///
    /// @param f_configStorage object where to store the STM-NM configuration
    std::shared_ptr<CNMConfig> getNmConfig() const override;

    /// @brief This method show the result to DLT for SWQT purpose
    ///
    /// @return                     void
    void showFGDataInfoList();

    /// @brief Please check CIConfigManager for documentation of this method
    const std::vector<FunctionGroupInfo> getFGDataInfoList() const override;

    /// @brief Please check CIConfigManager for documentation of this method
    bool getFGDataInfo(FunctionGroupInfo& f_fgInfo, const std::string& f_fgname) const override;

    /// @brief Please check CIConfigManager for documentation of this method
    bool getFGRecoveryAction(std::string& f_action, const uint32_t f_error, const std::string& f_fgName) const override;

    /// @brief Please check CIConfigManager for documentation of this method
    bool reloadEcuCfg() override;

    /// @brief Please check CIConfigManager for documentation of this method
    bool getStmConfigParameter(std::string&       f_parameterValue,
                               const std::string& f_parameterName,
                               const std::string& f_shortNameOfMachine,
                               const std::string& f_shortNameOfStmModuleInstantiation) const override;

    /// @brief Get the configured value of the Alive-Reference-Cyle used by the alive supervision
    std::chrono::milliseconds getAliveReferenceCycle() const;

    /// @brief Get duration based on inputed parameter name and config
    std::chrono::milliseconds getDuration(const std::string&        f_parameter,
                                          std::chrono::milliseconds f_default) const override;

    /// @brief Get the configured value of the Expected-Alive-Indications used by the alive supervision
    uint32_t getExpectedAliveIndications() const;

private:
    std::vector<FunctionGroupInfo> m_fgDataInfoList;
    std::shared_ptr<CNMConfig>     m_configStorage;
    mutable std::mutex             m_ecucfgMutex;
    StmConfigInfo                  m_stmConfiguration;
    std::chrono::milliseconds      m_aliveReferenceCycle      = std::chrono::milliseconds(500);
    uint32_t                       m_expectedAliveIndications = 2;

    /// @brief This method gets the FG information from STM Flatbufer
    /// @param f_buffer Pointer to STMEcucfg data structure from Flatcfg
    void loadFunctionGroupInfo(const STMFlatBuffer::STMEcuCfg* f_buffer);

    /// @brief This method gets the STM configuration of parameters from STM Flatbufer
    /// @param f_buffer Pointer to STMEcucfg data structure from Flatcfg
    void loadStmConfiguration(const STMFlatBuffer::STMEcuCfg* f_buffer);

    /// @brief Parse recovery actions from configuration and put them into Function group information
    /// @param[in]  f_configActions Configured recovery actions in string
    /// @param[out] f_fgInfo        Function group information data structure
    static void parseRecoveryActions(std::string f_configActions, FunctionGroupInfo& f_fgInfo);

    /// @brief This method loads the Alive-Supervision configuration from STM Flatbuffer
    /// @param f_buffer Pointer to STMEcucfg data structure from Flatcfg
    void loadAliveSupervision(const STMFlatBuffer::STMEcuCfg* f_buffer);

    /// @brief This method loads the function group list configuration from STM Flatbuffer
    /// @param f_buffer Pointer to STMEcucfg data structure from Flatcfg
    void loadFGListInfo(const STMFlatBuffer::STMEcuCfg* f_buffer);

    /// @brief This method loads network manager handler to function group configuration from STM Flatbuffer
    /// @param f_buffer Pointer to STMEcucfg data structure from Flatcfg
    void loadNmHanlderToFGInfo(const STMFlatBuffer::STMEcuCfg* f_buffer);

    /// @brief This method loads machine configuration from STM Flatbuffer
    /// @param f_buffer Pointer to STMEcucfg data structure from Flatcfg
    void loadMachineInfo(const STMFlatBuffer::STMEcuCfg* f_buffer);
};

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_ECUCFG_CONFIGMANAGERPROJECT_HPP_INCLUDED
