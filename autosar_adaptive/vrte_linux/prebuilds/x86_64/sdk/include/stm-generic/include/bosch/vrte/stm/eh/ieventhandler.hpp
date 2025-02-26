//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/eh/include/bosch/vrte/stm/eh/ieventhandler.hpp
/// @brief     Event Handler interface header
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_EH_IEVENTHANDLER_HPP_INCLUDED
#define BOSCH_VRTE_STM_EH_IEVENTHANDLER_HPP_INCLUDED

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/types.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace osm
{
class CIOperationalStateManager;
}

namespace fgm
{
class CIFunctionGroupManager;
}

namespace nm
{
class CINetworkManager;
}

namespace cm
{
class CIComponentManager;
}

namespace sm
{
class CIStartupManager;
}

namespace ecucfg
{
class CIConfigManager;
}

namespace sh
{
class CISupervisionHandler;
}

namespace eh
{

class CIExternalInterface;

/// @brief Class for the internal interface between eh and other stm components

class CIEventHandler : public CIEventAcceptor
{
public:
    /// @brief Default destructor
    virtual ~CIEventHandler() = default;

    /// @brief Method to register at Eventhandler
    /// @details This method allows other entities like stm components or ara::com interfaces implementation
    ///          classes, to register at EH in order to communicate with the rest of the stm, only registered
    ///          entities can get/send events via eventhandler
    /// @param[in] ehClient       Client to be registered
    /// @param[in] f_name         Unique name of the registered client
    /// @param[in] f_isSupervised Flag if client is considered for alive supervision
    /// @return EStdReturnType: registration status\n
    ///         OK = 0,     registration ok\n
    ///         NOT_OK = 1  registration not ok
    virtual EStdReturnType
    intRegisterAtEventHandler(CIExternalInterface& ehClient, const std::string& f_name, bool f_isSupervised) = 0;

    /// @brief Method to remove a client from Eventhandler list
    /// @details This method allows the EH  registered clients, to  be removed from EH list so they will no
    ///          longer get events from it. After de-registration, the components will be still be able to send
    ///          events to EH, but won't receive any events via EH.
    ///          After invoking this call, the component may register again at EH.
    /// @param[in] ehClient       Client to be unregistered
    /// @param[in] f_name         Unique name of the unregistered client
    /// @param[in] f_isSupervised Flag if client is considered for alive supervision
    /// @return EStdReturnType: registration status\n
    ///         OK = 0,     de-registration ok\n
    ///         NOT_OK = 1  de-registration not ok
    virtual EStdReturnType
    intRemoveClientAtEventHandler(CIExternalInterface& ehClient, const std::string& f_name, bool f_isSupervised) = 0;

    /// @brief Method to register a permanent subsystem with Event Handler to receive events
    /// @param[in] f_eventAcceptor Pointer to the event acceptor object
    /// @param[in] f_name          Unique name of the registered client
    /// @param[in] f_isSupervised  Flag if client is considered for alive supervision
    virtual void registerClient(CIEventAcceptor* f_eventAcceptor, const std::string& f_name, bool f_isSupervised) = 0;

    /// @brief Method to register SH with Event Handler to receive events
    /// @param[in] f_ish Pointer to SH object
    virtual void registerClient(sh::CISupervisionHandler* f_ish) = 0;

    /// @brief Get detailed information of an event
    /// @param[in] f_event   Numerical event ID
    /// @param[in] f_data    Payload of the event
    /// @return const std::string / Matching event name (or a decoded event mask pattern
    ///                             in case of no match) along with the content of f_data
    virtual std::string getEventInfo(const uint64_t f_event, const std::string& f_data = std::string()) = 0;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_EH_IEVENTHANDLER_HPP_INCLUDED
