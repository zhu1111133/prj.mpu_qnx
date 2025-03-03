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
/// @file      include/bosch/vrte/stm/osm/operationalstatemanagerproject.hpp
/// @brief     Operational State Manager Project header file
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_OSM_OPERATIONALSTATEMANAGERPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_OSM_OPERATIONALSTATEMANAGERPROJECT_HPP_INCLUDED

#include "bosch/vrte/stm/osm/operationalstatemanager.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace osm
{
/// @brief The project class of OSM - OperationalStateManagerProject
class COperationalStateManagerProject : public COperationalStateManager
{
public:
    /// @brief Parameterized Constructor
    ///
    /// @param[in] f_eh                   Reference to EventHandler. It must be derived from base class CIEventHandler
    /// @param[in] f_pluginManager        Reference to PluginManager. It must be derived from base class CIPluginManager
    /// @param[in] f_ecucfg               Reference to ConfigManager. It must be derived from base class CIConfigManager
    /// @param[in] f_subsystemName        Unique name of the STM subsystem
    COperationalStateManagerProject(eh::CIEventHandler&             f_eh,
                                    pluginmanager::CIPluginManager& f_pluginManager,
                                    const ecucfg::CIConfigManager&  f_ecucfg,
                                    const std::string&              f_subsystemName);

    /// @brief OSM Destructor
    ~COperationalStateManagerProject() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(COperationalStateManagerProject);

private:
    /// @brief This function forwards events to the configured clients.
    ///
    /// @param[in] f_event: Event that should be checked if this configuration needs to process it
    /// @param[in] f_data:  Event payload
    void handleEvent(uint64_t f_event, const std::string& f_data) override;
};

}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_OSM_OPERATIONALSTATEMANAGERPROJECT_HPP_INCLUDED
