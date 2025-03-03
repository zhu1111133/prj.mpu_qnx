//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/smm/include/bosch/vrte/stm/smm/statemachinemanager.hpp
/// @brief     Class of State Machine Subcomponent Manager
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SMM_STATEMACHINEMANAGER_HPP_INCLUDED
#define BOSCH_VRTE_STM_SMM_STATEMACHINEMANAGER_HPP_INCLUDED

#include "bosch/vrte/stm/eventloop.hpp"
#include "istatemachinemanager.hpp"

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

namespace smm
{

class CStateMachineManager : public CIStateMachineManager
{
public:
    /// @brief      Constructor
    /// @param f_eh            Reference to EventHandler
    /// @param f_subsystemName Unique name of the STM subsystem
    explicit CStateMachineManager(eh::CIEventHandler& f_eh, const String& f_subsystemName);

    /// @brief SMM destructor
    ~CStateMachineManager() override;

    /// @brief get an event from event handler
    void acceptEvent(const uint64_t f_event, const String& f_data) override;

    /// @details Establishes all communications with other components.
    /// @brief Start event loop
    virtual void run();

    /// @brief Get the name of the subsystem
    ///
    /// @return Name of the subsystem
    const String& getSubsystemName() const
    {
        return m_subsystemName;
    }

protected:
    /// @brief Classify the task and dispatch it to appropriate handler.
    ///
    /// @param [in] f_event: Received event
    /// @param [in] f_data:  Optional string data
    virtual void handleEvent(uint64_t f_event, const String& f_data) = 0;

    eh::CIEventHandler& m_eh;  /// Reference to EventHandler
    CEventLoop          m_events;

    /// Unique name of the STM subsystem
    String m_subsystemName;
};

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SMM_STATEMACHINEMANAGER_HPP_INCLUDED
