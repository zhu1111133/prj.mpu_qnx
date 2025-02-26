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
/// @file      include/bosch/vrte/stm/cm/componentmanagerproject.hpp
/// @brief     This class is used to configure the CComponentManager
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_CM_COMPONENTMANAGERPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_CM_COMPONENTMANAGERPROJECT_HPP_INCLUDED

#include "bosch/vrte/stm/cm/componentgroup.hpp"
#include "bosch/vrte/stm/cm/componentmanager.hpp"
#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/pluginmanager/ipluginmanager.hpp"
#include "bosch/vrte/stm/types.hpp"

#include <map>
#include <mutex>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{

/// @brief Project configuration of CComponentManager
///
/// This class subclasses CComponentManager in order to implement
/// project-specific behaviour.
class CComponentManagerProject : public CComponentManager
{
public:
    /// @brief Constructor
    ///
    /// @param[in] f_eh                   Reference to EventHandler
    /// @param[in] f_plugins              Reference to PluginManager
    /// @param[in] f_ecucfg               Reference to ConfigManager
    /// @param[in] f_subsystemName        Unique name of the STM subsystem
    CComponentManagerProject(eh::CIEventHandler&             f_eh,
                             pluginmanager::CIPluginManager& f_plugins,
                             const ecucfg::CIConfigManager&  f_ecucfg,
                             const std::string&              f_subsystemName);

    /// @brief Destructor
    ~CComponentManagerProject() override;

    /// @brief See documentation of CComponentManager.
    void onComponentRegistered(std::shared_ptr<CIComponent> f_component) override;

    /// @brief See documentation of CComponentManager.
    void onComponentChangedState(std::shared_ptr<CIComponent> f_component) override;

    /// @brief Override handleEvent for project-specific events.
    /// @param[in] f_event       Received event
    /// @param[in] f_data        Event payload
    void handleEvent(uint64_t f_event, const std::string& f_data) override;

protected:
    /// @brief Check if all plugins reached the currently requested state.
    ///
    /// @return                 true if all components switched successfully.
    bool haveAllComponentsReachedNewState() const;

    std::vector<CComponentGroup> m_groups;
    std::mutex                   m_groupMutex;

    std::map<uint64_t, uint64_t> m_reachedEvents;

    // Whether to ignore incoming shutdown requests (Keepup-Usecase).
    bool m_ignoreShutdownRequests = false;

    // Operational State Handling
    struct
    {
        // The last received state from OSM.
        uint64_t current = EV_INVALID;

        // The last reached state.
        uint64_t reached = EV_INVALID;

        // Events to be sent based on which state was reached.
        std::map<uint64_t, uint64_t> reachedEvents;
    } m_operationalState;
};

}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_CM_COMPONENTMANAGERPROJECT_HPP_INCLUDED
