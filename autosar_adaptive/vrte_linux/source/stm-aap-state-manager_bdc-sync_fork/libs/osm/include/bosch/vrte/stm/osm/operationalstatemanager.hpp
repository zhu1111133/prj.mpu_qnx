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
/// @file      libs/osm/include/bosch/vrte/stm/osm/operationalstatemanager.hpp
/// @brief     Operational State Manager header file
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_OSM_OPERATIONALSTATEMANAGER_HPP_INCLUDED
#define BOSCH_VRTE_STM_OSM_OPERATIONALSTATEMANAGER_HPP_INCLUDED

#include "bosch/vrte/stm/eventloop.hpp"

#include "bosch/vrte/stm/osm/ioperationalstatemanager.hpp"

#include <memory>
#include <string>

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace eh
{
class CIEventHandler;
}  // namespace eh

namespace pluginmanager
{
class CIPluginManager;
}  // namespace pluginmanager

namespace ecucfg
{
class CIConfigManager;
}  // namespace ecucfg

namespace osm
{

class CIOperationalStatePlugin;

/// @brief The main class of OSM - OperationalStateManager
class COperationalStateManager : public CIOperationalStateManager
{
public:
    /// \brief OSM Constructor.
    ///  Create Fsm Manager object of OSM to manage the main state machine.
    ///
    /// \param[in] f_eh                   : Reference to Event Handler, to register the event callbacks
    /// \param[in] f_pluginManager        : Reference to Plugin Manager, to get list of plugins
    /// \param[in] f_ecucfg               : Reference to ConfigManager. It must be derived from base class
    /// \param[in] f_subsystemName        : Unique name of the STM subsystem
    /// \param[in] f_eventLoopPushTimeout : Maximum amount of time to wait for an event queue of the eventloop
    explicit COperationalStateManager(eh::CIEventHandler&             f_eh,
                                      pluginmanager::CIPluginManager& f_pluginManager,
                                      const ecucfg::CIConfigManager&  f_ecucfg,
                                      const std::string&              f_subsystemName,
                                      std::chrono::milliseconds f_eventLoopPushTimeout = std::chrono::seconds(10));

    /// \brief OSM Destructor.
    ~COperationalStateManager() override;

    /// @brief Implement method of interface CIEventAcceptor::acceptEvent().
    ///        Create a EventTask and add it into the queue of OSM-tasks to be processed later
    ///
    /// @param [in] f_event: The event OSM shall evaluate
    /// @param [in] f_data:  Event payload
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;

    /// @brief Start event loop
    virtual void run();

    /// @brief Get the name of the subsystem
    ///
    /// @return Name of the subsystem
    const std::string& getSubsystemName() const
    {
        return m_subsystemName;
    }

protected:
    /// @brief Classify the OSM-task and dispatch it to appropriate handler.
    ///
    /// @param [in] f_event: Received event
    /// @param [in] f_data:  Optional string data
    virtual void handleEvent(uint64_t f_event, const std::string& f_data) = 0;

    CEventLoop                              m_events;
    std::weak_ptr<CIOperationalStatePlugin> m_plugin;
    eh::CIEventHandler&                     m_eh;

    /// Unique name of the STM subsystem
    std::string m_subsystemName;
};

}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_OSM_OPERATIONALSTATEMANAGER_HPP_INCLUDED
