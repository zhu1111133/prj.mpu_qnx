//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2025 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file      libs/eh/include/bosch/vrte/stm/eh/eventhandler.hpp
/// @brief     Event Handler header file
/// @copyright Robert Bosch GmbH 2018-2025
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_EH_EVENTHANDLER_HPP_INCLUDED
#define BOSCH_VRTE_STM_EH_EVENTHANDLER_HPP_INCLUDED

#include <mutex>
// Event Handler configuration
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/ieventnames.hpp"

// Interaction with other StM sub-components
#include "bosch/vrte/stm/eventloop.hpp"

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/fgm/ifunctiongroupmanager.hpp"
#include "bosch/vrte/stm/sh/isupervisionhandler.hpp"
#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"
#include <mutex>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class CIExternalInterface;  // Forward declaration for registration of clients

/// @brief Main class of the event handler

class CEventHandler : public CIEventHandler
{
public:
    /// @brief Constructor of EventHandler class
    ///
    /// Initialize data member of CEventLoop and set event name
    /// @param[in] f_eventNames             Event name
    /// @param[in] f_eventLoopPushTimeout   Maximum amount of time to wait for an event queue of the eventloop
    CEventHandler(const CIEventNames&       f_eventNames,
                  std::chrono::milliseconds f_eventLoopPushTimeout = std::chrono::seconds(10));

    /// @brief Public destructor
    /// @details EventHandler main thread will be stopped by sending itself an event
    ///          All communication to other stm components will stop
    ~CEventHandler() override;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CEventHandler);

    /// @brief Overload acceptEvent(uint64_t) method to allow stm-subcomponents to send events with payload
    /// @details This function accepts event (uint64_t) and associated data (String)
    /// @param[in] f_event    Event ID
    /// @param[in] f_data     Event payload
    void acceptEvent(const uint64_t f_event, const String& f_data = String()) override;

    /// @brief Method used by stm entities ( ara::com interface objects and stm subcomponents) to register at eh
    /// @details After successfully registration at event handler, clients will get ALL events that arrive at eh
    /// @param[in] ehClient       Client to be registered
    /// @param[in] f_name         Unique name of the registered client
    /// @param[in] f_isSupervised Flag if client is considered for alive supervision
    /// @return Registration status
    EStdReturnType
    intRegisterAtEventHandler(CIExternalInterface& ehClient, const String& f_name, bool f_isSupervised) override;

    /// @brief Method used by stm entities ( ara::com interface objects and stm subcomponents) to unregister at eh
    /// @details After successfully unregistration at event handler, clients wont get any events, communication
    ///          to other stm components will stop
    /// @param[in] ehClient       Client to be unregistered
    /// @param[in] f_name         Unique name of the unregistered client
    /// @param[in] f_isSupervised Flag if client is considered for alive supervision
    /// @return Unregistration status
    EStdReturnType
    intRemoveClientAtEventHandler(CIExternalInterface& ehClient, const String& f_name, bool f_isSupervised) override;

    /// @brief Method to register a permanent subsystem with Event Handler to receive events
    /// @param[in] f_eventAcceptor Pointer to the event acceptor object
    /// @param[in] f_name          Unique name of the registered client
    /// @param[in] f_isSupervised  Flag if client is considered for alive supervision
    void registerClient(CIEventAcceptor* f_eventAcceptor, const String& f_name, bool f_isSupervised) override;

    /// @brief Method to register SH with Event Handler to receive events
    /// @param[in] f_ish Pointer to SH object
    void registerClient(sh::CISupervisionHandler* f_ish) override;

    /// @brief Get event name based on event ID and combine it with inputted data
    /// @param[in] f_event    Event ID
    /// @param[in] f_data     Event payload
    /// @return const String / Matching event name (or a decoded event mask pattern
    ///                 in case of no match) along with the content of f_data
    String getEventInfo(const uint64_t f_event, const String& f_data = String()) override;

    /// @brief Check validity of registered subcomponents and start event loop.
    /// @details Project can decide if it is acceptable to proceed with one or more sub-components not registered.
    ///          Side-effect is that the unregistred components do not receive any events and cannot function properly.
    /// @returns true if all the sub-components are registered, false otherwise
    virtual bool run();

    /// @brief Stop event handling.
    /// @details This methods needs to be called before clients are destroyed, because
    ///          otherwise the EH will call acceptEvent() on freed memory.
    void stop();

protected:
    /// @brief Handle received event.
    /// @param[in] f_event  Event ID
    /// @param[in] f_data   Event payload
    virtual void handleEvent(uint64_t f_event, const String& f_data = String());

private:
    CEventLoop m_events;

    Array<CIEventAcceptor*, EV_ID_ALL> m_contexts = {};

    // list of EH clients
    Vector<CIExternalInterface*> m_ehClients{};

    //! Event names object to maintain the STM wide event map (add and get event names).
    const CIEventNames& m_eventNames;

    //! mutex to make the external interface plugin thread safe
    std::mutex m_ehClients_lock;

    // Event map of context in string and it's enum
    Map<String, uint8_t> m_eventContextMap{};
};
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_EH_EVENTHANDLER_HPP_INCLUDED
