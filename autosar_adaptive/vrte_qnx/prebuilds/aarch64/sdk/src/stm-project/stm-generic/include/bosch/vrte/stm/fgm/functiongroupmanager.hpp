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
/// @file      libs/fgm/include/bosch/vrte/stm/fgm/functiongroupmanager.hpp
/// @brief     State Management subcomponent FunctionGroupManager, main class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_FGM_FUNCTIONGROUPMANAGER_HPP_INCLUDED
#define BOSCH_VRTE_STM_FGM_FUNCTIONGROUPMANAGER_HPP_INCLUDED

#include <atomic>
#include <memory>

#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"
// event
#include "bosch/vrte/stm/eventloop.hpp"

// fgm
#include "bosch/vrte/stm/fgm/ifunctiongroup.hpp"
#include "bosch/vrte/stm/fgm/ifunctiongroupmanager.hpp"

#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace eh
{
class CIEventHandler;
}

namespace fgm
{

/// @brief The main class of FGM - CFunctionGroupManager
class CFunctionGroupManager : public CIFunctionGroupManager
{
public:
    /// @brief Initialize data member of class CFunctionGroupManager.
    ///        Get configured data from ECUConfig.
    ///        FGM registers to each FunctionGroup to receive and handle their notifications.
    /// @param [in] f_eh: Back reference to event handler
    /// @param [in] f_subsystemName: Unique name of the STM subsystem
    /// @param [in] f_eventLoopPushTimeout: Maximum amount of time to wait for an event queue of the eventloop
    explicit CFunctionGroupManager(eh::CIEventHandler&       f_eh,
                                   const String&             f_subsystemName,
                                   std::chrono::milliseconds f_eventLoopPushTimeout = std::chrono::seconds(10));

    /// @brief Destructor. Stops running FGMMainThread.
    ///        Unregister to each FunctionGroup to not receive and handle their notifications.
    ///        Do activities to release resources if any.
    ~CFunctionGroupManager() override;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFunctionGroupManager);

    /// @brief Implement method of interface CIEventAcceptor::acceptEvent().
    ///        Create a EventTask and add it into the queue of FGM-tasks to be processed later
    ///
    /// @param [in] f_event: The event FGM shall evaluate
    /// @param [in] f_data:  Event payload
    void acceptEvent(const uint64_t f_event, const String& f_data) override;

    /// @brief Start event loop
    virtual void run();

    /// @brief Get function group by name.
    ///
    /// @param [in] f_fgName: Function group name
    ///
    /// @return               Invalid pointer when the function group does not exists.
    std::shared_ptr<CIFunctionGroup> getFunctionGroup(const String& f_fgName) const;

    /// @brief Get the name of the subsystem
    ///
    /// @return Name of the subsystem
    const String& getSubsystemName() const
    {
        return m_subsystemName;
    }

    /// @brief Get the state of the flag which controls if the
    ///        FGM participates in the STM alive supervision.
    /// @return true or false
    bool isSendAliveTokenResponse() const
    {
        return m_sendAliveTokenResponse;
    }

protected:
    /// @brief Classify the FGM-task and dispatch it to appropriate handler.
    ///
    /// @param [in] f_event: Received event
    /// @param [in] f_data:  Optional string data
    virtual void handleEvent(uint64_t f_event, const String& f_data);

    ///< List of all FunctionGroup
    Vector<std::shared_ptr<CIFunctionGroup>> m_functionGroups{};

    ///< Reference to EH component
    eh::CIEventHandler& m_eh;

    CEventLoop m_events;

    /// Unique name of the STM subsystem
    String m_subsystemName;

    // @brief Method via which the participation in the STM alive supervision can be stopped.
    //        It is intentionally not possible to again re-activate the participation in the
    //        STM alive supervision and that's why we only have a STOP but no START method.
    void stopSendingAliveTokenResponse();

private:
    // Flag which can be set to stop to participate in the STM alive
    // supervision and thereby force a reset of the STM via the PHM.
    std::atomic<bool> m_sendAliveTokenResponse;
};  // class CFunctionGroupManager

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_FGM_FUNCTIONGROUPMANAGER_HPP_INCLUDED
