//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/nm/include/bosch/vrte/stm/nm/networkmanager.hpp
/// @brief     Class of Network Subcomponent Manager
/// @copyright DENSO Corporation 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_NM_NETWORKMANAGER_HPP_INCLUDED
#define BOSCH_VRTE_STM_NM_NETWORKMANAGER_HPP_INCLUDED

#include "bosch/vrte/stm/eventloop.hpp"
#include "inetworkmanager.hpp"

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

namespace nm
{

class CNetworkManager : public CINetworkManager
{
public:
    /// @brief      Constructor
    /// @param f_eh                     Reference to EventHandler
    /// @param f_subsystemName          Unique name of the STM subsystem
    /// @param f_eventLoopPushTimeout   Maximum amount of time to wait for an event queue of the eventloop
    explicit CNetworkManager(eh::CIEventHandler&       f_eh,
                             const std::string&        f_subsystemName,
                             std::chrono::milliseconds f_eventLoopPushTimeout = std::chrono::seconds(10));

    /// @brief SM destructor
    ~CNetworkManager() override;

    /// @brief get an event from event handler
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;

    /// @details Establishes all communications with other components.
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
    /// @brief Handle received event.
    /// @param f_event : received event
    /// @param f_data  : event payload
    /// @details Project side extension function shall forward all events it received
    /// to this functions after processing them
    virtual void handleEvent(uint64_t f_event, const std::string& f_data);

    eh::CIEventHandler& m_eh;  /// Reference to EventHandler
    CEventLoop          m_events;

    /// Unique name of the STM subsystem
    std::string m_subsystemName;
};

}  // namespace nm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_NM_NETWORKMANAGER_HPP_INCLUDED
