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
/// @file      include/bosch/vrte/stm/ecucfg/configmanagerproject.hpp
/// @brief     Config Manager Project header file
/// @copyright Robert Bosch GmbH 2018-2025
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_ECUCFG_CONFIGMANAGERPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_ECUCFG_CONFIGMANAGERPROJECT_HPP_INCLUDED

#include <chrono>
#include <list>
#include <mutex>
// FlatCfg header - always needed
#include "flatcfg/flatcfg.h"
// One or more headers for the configuration
#include "stm_flatcfg_generated.h"

#include "bosch/vrte/stm/ecucfg/configmanager.hpp"
#include "bosch/vrte/stm/ecucfg/nmconfig.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/types.hpp"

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

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CConfigManagerProject);

    /// @brief This method loads STM EcuCfg that has been converted into usable flat buffer structure
    /// @param f_swClBufferList vector to store STM EcuCfg FlatBuffer in each SoftwareCluster
    /// @return Success (true) or Failure (false)
    bool loadStmFlatBuffer(std::vector<std::shared_ptr<void>>& f_swClBufferList) const;

    /// @brief get stm log level from ecucfg
    /// @param logLevel referrence to store logLevel value
    /// @return Success (true) or Failure (false)
    bool getStmLogLevel(CLogger::LogLevel& logLevel) const;

    /// @brief get stm log level from ecucfg
    /// @param logLevel referrence to store logLevel value
    /// @return Success (true) or Failure (false)
    size_t getStmSafeMemoryPoolSize() const;

    /// @brief This method gets the data information from STM ECUCFG file
    /// @param f_forceReload boolean to either force the reload or not
    /// @return Success (true) or Failure (false)
    bool loadDataFromEcuCfg(bool f_forceReload);

    /// @brief loads the STM-NM configuration into an internal data base. Before loading any previous configuration is
    /// removed.
    ///
    /// @return object containing the STM-NM configuration
    std::shared_ptr<CNMConfig> getNmConfig() const override;

    /// @brief Returns the state machine service instance specifiers that have been parsed from the ARXML configuration
    ///
    /// @return vector containing the state machine service instance specifiers
    const Vector<ServiceInstanceSpecifier> getStateMachineServiceInstanceSpecifiers() const override;

    /// @brief Returns the state network state instance specifiers that have been parsed from the ARXML configuration
    ///
    /// @return vector containing the network state instance specifiers
    const Vector<ServiceInstanceSpecifier> getNetworkStateInstanceSpecifiers() const override;

    /// @brief Returns the state machine notifications that have been parsed from the ARXML configuration
    ///
    /// @return vector containng the state machine notifications
    const Vector<StateMachineNotification> getStateMachineNotifications() const override;

    /// @brief This method show the result to DLT for SWQT purpose
    ///
    /// @return                     void
    void showFGDataInfoList();

    /// @brief This method shows the state machine parsed result to DLT for SWQT purpose.
    ///
    /// @return                     void
    void showStateMachineInfo();

    /// @brief This method returns the list of state machines from configuration.
    ///
    /// @return                     Vector<StateMachineInfo>
    const Vector<StateMachineInfo> getStateMachineInfoList() const override;

    /// @brief  This method returns the action item list from configuration.
    ///
    /// @return                     Vector<StateMachineActionItemList>
    const Vector<StateMachineActionItemList> getStateMachineActionItemList() const override;

    /// @brief Please check CIConfigManager for documentation of this method.
    const Vector<FunctionGroupInfo> getFGDataInfoList() const override;

    /// @brief Please check CIConfigManager for documentation of this method.
    bool getFGDataInfo(FunctionGroupInfo& f_fgInfo, const String& f_fgname) const override;

    /// @brief Please check CIConfigManager for documentation of this method.
    /// @param f_forceReload boolean to either force the reload or not
    /// @return Success (true) or Failure (false)
    bool reloadEcuCfg(bool f_forceReload) override;

    /// @brief Please check CIConfigManager for documentation of this method
    bool getStmConfigParameter(String& f_parameterValue, const String& f_parameterName) const override;

    /// @brief Get the configured value of the Alive-Reference-Cyle used by the alive supervision.
    std::chrono::milliseconds getAliveReferenceCycle() const;

    /// @brief Get duration based on inputed parameter name and config
    std::chrono::milliseconds getDuration(const String&             f_parameter,
                                          std::chrono::milliseconds f_defaultValue) const override;

    /// @brief Get the configured value of the Expected-Alive-Indications used by the alive supervision
    uint32_t getExpectedAliveIndications() const;

    /// @brief This method loads the cached STM EcuCfg that has been converted into usable flat buffer structure
    bool loadStmFlatBufferCache(std::vector<std::shared_ptr<void>>& f_swClBufferList) const;

    /// @brief Get the vector containing the disabled plugins in the configuration
    const Vector<String> getDisabledPlugins() const override;

private:
    Vector<FunctionGroupInfo>                  m_fgDataInfoList{};
    std::shared_ptr<CNMConfig>                 m_configStorage;
    mutable std::mutex                         m_ecucfgMutex{};
    StmConfigInfo                              m_stmConfiguration{};
    std::chrono::milliseconds                  m_aliveReferenceCycle = std::chrono::milliseconds(500);
    uint32_t                                   m_expectedAliveIndications{2U};
    bool                                       m_clear_fgList = false;
    Vector<StateMachineInfo>                   m_stmStateMachines{};
    Vector<StateMachineActionItemList>         m_stmStateMachinesActionItemLists{};
    Vector<StateMachineNotification>           m_stmStateMachinesNotifications{};
    Vector<ServiceInstanceSpecifier>           m_stmStateMachineServiceInstanceSpecifiers{};
    Vector<ServiceInstanceSpecifier>           m_stmNetworkStateInstanceSpecifiers{};
    mutable std::vector<std::shared_ptr<void>> m_cachedSwClBufferList{};
    mutable bool                               m_isSwClBufferListLoaded = false;
    Vector<String>                             m_disabledPlugins{};

    /// @brief This method gets the FG information from STM Flatbufer.
    /// @param f_buffer Pointer to STMEcucfg data structure from Flatcfg
    void loadFunctionGroupInfo(const STMFlatBuffer::STMEcuCfg* f_buffer);

    /// @brief This method iterate throwth STM configuration from STM Flatbufer until stmConfigManagement
    /// @param f_buffer Pointer to STMEcucfg data structure from Flatcfg
    void loadStmConfiguration(const STMFlatBuffer::STMEcuCfg* f_buffer);

    /// @brief This method gets the STM State Machine definitions from STM Flatbufer.
    /// @param f_buffer Pointer to StateMachineStateDefinitions data structure from Flatcfg
    void
    loadStateMachines(const flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>>* f_buffer);

    /// @brief This method gets the STM State Machine definitions action item lists from STM Flatbufer.
    /// @param f_buffer Pointer to ActionItemLists data structure from Flatcfg
    void loadStateMachineActionItemLists(
        const flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::ActionItemLists>>* f_buffer);

    /// @brief This method gets the STM State Machine notifications from STM Flatbufer.
    /// @param f_buffer Pointer to stateManagementStateNotification data structure from Flatcfg
    void loadStateMachineNotifications(
        const flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateManagementStateNotification>>* f_buffer);

    /// @brief This method gets the STM Service instance specifiers from STM Flatbufer.
    /// @param f_buffer Pointer to InstanceSpecifier data structure from Flatcfg
    void loadServiceInstanceSpecifiers(const STMFlatBuffer::STMEcuCfg* f_buffer);

    /// @brief This method gets the STM configuration of parameters from STM Flatbufer
    /// @param f_configList Pointer to GenericModuleInstantiation data structure from Flatcfg
    void loadConfigurationList(
        const flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation>>* f_configList);

    /// @brief This method loads the Alive-Supervision configuration from STM Flatbuffer
    /// @param f_buffer Pointer to STMEcucfg data structure from Flatcfg
    void loadAliveSupervision(const STMFlatBuffer::STMEcuCfg* f_buffer);

    /// @brief This method loads the function group list configuration from STM Flatbuffer.
    /// @param f_buffer Pointer to STMEcucfg data structure from Flatcfg
    void loadFGListInfo(const STMFlatBuffer::STMEcuCfg* f_buffer);

    /// @brief This method loads machine configuration from STM Flatbuffer.
    /// @param f_buffer Pointer to STMEcucfg data structure from Flatcfg
    void loadMachineInfo(const STMFlatBuffer::STMEcuCfg* f_buffer) const;

    /// @brief This method creates a TransitionRequestTableItems and set it up based on lookUpTableItem
    /// @param f_buffer STMFlatBuffer::LookupTable item from Flatcfg
    /// @return TransitionRequestTableItems
    TransitionRequestTableItems createRequestTableItem(const STMFlatBuffer::LookupTable& lookUpTableItem) const;

    /// @brief This method process admin data.
    /// @param f_adminData adminData data structure
    void processAdminData(const STMFlatBuffer::AdminDataStorage& f_adminData) const;

    /// @brief This method gets the STM State Machine name from STM Flatbufer.
    /// @param f_stateMachineInfo STM State Machine information obj.
    /// @param f_stateMachineDefinition StateMachineStateDefinitions data structure from Flatcfg.
    bool loadStateMachineName(StateMachineInfo&                             f_stateMachineInfo,
                              const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition);

    /// @brief This method gets the STM State Machine names from STM Flatbufer.
    /// @param f_stateMachineInfo STM State Machine information obj.
    /// @param f_stateMachineDefinition StateMachineStateDefinitions data structure from Flatcfg.
    bool loadStateMachineNames(StateMachineInfo&                             f_stateMachineInfo,
                               const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition);

    /// @brief This method gets the STM State Machine service instance from STM Flatbufer.
    /// @param f_stateMachineInfo STM State Machine information obj.
    /// @param f_stateMachineDefinition StateMachineStateDefinitions data structure from Flatcfg.
    bool loadStateMachineServiceInstance(StateMachineInfo&                             f_stateMachineInfo,
                                         const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition);

    /// @brief This method gets the STM State Machine initial mode from STM Flatbufer.
    /// @param f_stateMachineInfo STM State Machine information obj.
    /// @param f_stateMachineDefinition StateMachineStateDefinitions data structure from Flatcfg.
    bool loadStateMachineInitialMode(StateMachineInfo&                             f_stateMachineInfo,
                                     const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition);

    /// @brief This method gets the STM State Machine final mode from STM Flatbufer.
    /// @param f_stateMachineInfo STM State Machine information obj.
    /// @param f_stateMachineDefinition StateMachineStateDefinitions data structure from Flatcfg.
    bool loadStateMachineFinalMode(StateMachineInfo&                             f_stateMachineInfo,
                                   const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition);

    /// @brief This method gets the STM State Machine functionality type from STM Flatbufer.
    /// @param f_stateMachineInfo STM State Machine information obj.
    /// @param f_stateMachineDefinition StateMachineStateDefinitions data structure from Flatcfg.
    bool loadStateMachineFunctionalityType(StateMachineInfo&                             f_stateMachineInfo,
                                           const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition);

    /// @brief This method gets the STM State Machine LookUpTable from STM Flatbufer.
    /// @param f_stateMachineInfo STM State Machine information obj.
    /// @param f_stateMachineDefinition StateMachineStateDefinitions data structure from Flatcfg.
    bool loadStateMachineLookUpTable(StateMachineInfo&                             f_stateMachineInfo,
                                     const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition);

    /// @brief This method gets the STM State Machine PrepareUpdate from STM Flatbufer.
    /// @param f_stateMachineInfo STM State Machine information obj.
    /// @param f_stateMachineDefinition StateMachineStateDefinitions data structure from Flatcfg.
    bool loadStateMachinePrepareUpdate(StateMachineInfo&                             f_stateMachineInfo,
                                       const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition);

    /// @brief This method gets the STM State Machine PrepareRollback from STM Flatbufer.
    /// @param f_stateMachineInfo STM State Machine information obj.
    /// @param f_stateMachineDefinition Pointer to StateMachineStateDefinitions data structure from Flatcfg.
    bool loadStateMachinePrepareRollback(StateMachineInfo&                             f_stateMachineInfo,
                                         const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition);

    /// @brief This method gets the STM State Machine VerifyUpdate from STM Flatbufer.
    /// @param f_stateMachineInfo STM State Machine information obj.
    /// @param f_stateMachineDefinition Pointer to StateMachineStateDefinitions data structure from Flatcfg.
    bool loadStateMachineVerifyUpdate(StateMachineInfo&                             f_stateMachineInfo,
                                      const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition);

    /// @brief This method gets the STM State Machine RestartState from STM Flatbufer.
    /// @param f_stateMachineInfo STM State Machine information obj.
    /// @param f_stateMachineDefinition Pointer to StateMachineStateDefinitions data structure from Flatcfg.
    void loadStateMachineRestartState(StateMachineInfo&                             f_stateMachineInfo,
                                      const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition);

    /// @brief This method gets the STM State Machine State ContinueUpdate from STM Flatbufer.
    /// @param f_stateMachineInfo STM State Machine information obj.
    /// @param f_stateMachineDefinition Pointer to StateMachineStateDefinitions data structure from Flatcfg.
    void loadStateMachineContinueUpdate(StateMachineInfo&                             f_stateMachineInfo,
                                        const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition);

    /// @brief This method gets the STM State Machine AfterUpdate from STM Flatbufer.
    /// @param f_stateMachineInfo STM State Machine information obj.
    /// @param f_stateMachineDefinition Pointer to StateMachineStateDefinitions data structure from Flatcfg.
    void loadStateMachineAfterUpdate(StateMachineInfo&                             f_stateMachineInfo,
                                     const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition);

    /// @brief This method loads the plugins according to the configuration
    /// @param f_stmConfig Generic module instantiation
    void loadPlugins(const STMFlatBuffer::GenericModuleInstantiation& f_stmConfig);
};

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_ECUCFG_CONFIGMANAGERPROJECT_HPP_INCLUDED
