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
/// @file      libs/eh/src/bosch/vrte/stm/eh/eventhandler.cpp
/// @brief     Event Handler implementation functions
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH

#include "bosch/vrte/stm/eh/eventhandler.hpp"
#ifdef CM_ACTIVATED
#include "bosch/vrte/stm/cm/componentmanager.hpp"
#endif
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/fgm/ifunctiongroupmanager.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/sh/supervisionhandler.hpp"

#include <algorithm>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CEventHandler::CEventHandler(CIEventNames& f_eventNames, std::chrono::milliseconds f_eventLoopPushTimeout)

    : CIEventHandler()
    , m_events([this](uint64_t f_event, const String& f_data) { handleEvent(f_event, f_data); },
               CLogger::Context::STM_LOG_CONTEXT,
               "EH",
               f_eventLoopPushTimeout)
    , m_eventNames(f_eventNames)
    , m_ehClients_lock{}
{
    static_cast<void>(LOG_DEBUG());
    // See file /scripts/eventparser.py for the definition of the values for EV_ID_OSM,
    // EV_ID_FGM, etc. which are in the following used as index of array m_contexts[].
    /*RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization,
    "true but not defect - Map c'tor is not a constexpr and noexcept", true_no_defect);*/
    m_eventContextMap = {
        {"CM", EV_ID_CM}, {"FGM", EV_ID_FGM}, {"ECUCFG", EV_ID_ECUCFG}, {"PLG", EV_ID_PLG}, {"SMM", EV_ID_SMM}};
}

/// Called by the factory to destroy EventHandler object
CEventHandler::~CEventHandler()
{
    static_cast<void>(LOG_DEBUG());

    // Stop handling events.
    m_events.stop();
}

bool CEventHandler::run()
{
    static_cast<void>(LOG_DEBUG());
    bool              subcomponentsRegistered{true};
    std::list<size_t> eventIdList{EV_ID_FGM, EV_ID_SMM, EV_ID_SH};
#ifdef CM_ACTIVATED
    eventIdList.push_back(EV_ID_CM);
#endif
    for (size_t i : eventIdList)
    {
        if (nullptr == m_contexts[i])
        {
            LOG_ERROR() << "STM sub-component with Id " << i << " is not registered";
            subcomponentsRegistered = false;
        }
    }

    m_events.start();  // event thread is started irrespective of the status of registered sub-components
    return subcomponentsRegistered;
}

void CEventHandler::stop()
{
    m_events.stop();
}

/// Get events from other stm entities
void CEventHandler::acceptEvent(const uint64_t f_event, const String& f_data)
{
    m_events.push(f_event, f_data);
}

/// See CIEventHandler for more information
EStdReturnType
CEventHandler::intRegisterAtEventHandler(CIExternalInterface& ehClient, const String& f_name, bool f_isSupervised)
{
    EStdReturnType status{EStdReturnType::NOT_OK};

    std::lock_guard<std::mutex> guard{m_ehClients_lock};
    if (std::find(m_ehClients.begin(), m_ehClients.end(), &ehClient) == m_ehClients.end())
    {
        m_ehClients.push_back(&ehClient);
        LOG_VERBOSE() << "Client registered. It will now receive events from EH.";

        // Inform supervision handler about the registration of a client at the event handler
        if (f_isSupervised)
        {
            if (nullptr == m_contexts[EV_ID_SH])
            {
                LOG_ERROR() << "Can't forward registration of " << quote(f_name)
                            << " to SH. Please register SH at first.";
            }
            else
            {
                m_contexts[EV_ID_SH]->acceptEvent(EV_EH_CLIENT_REGISTERED, f_name);
            }
        }

        status = EStdReturnType::OK;
    }
    else
    {
        LOG_WARN() << "Client registered twice.";
    }

    return status;
}

/// See CIEventHandler for more information
EStdReturnType
CEventHandler::intRemoveClientAtEventHandler(CIExternalInterface& ehClient, const String& f_name, bool f_isSupervised)
{
    EStdReturnType              status{EStdReturnType::NOT_OK};
    std::lock_guard<std::mutex> guard{m_ehClients_lock};
    // Check if client was registered and erase it
    auto it{std::find(m_ehClients.cbegin(), m_ehClients.cend(), &ehClient)};

    if (it == m_ehClients.cend())
    {
        LOG_ERROR() << "Client was not in EH database, unregistration failed.";
        status = EStdReturnType::NOT_OK;
    }
    else
    {
        static_cast<void>(m_ehClients.erase(it));
        LOG_VERBOSE() << "Client successfully removed from EH client list.";

        // Inform supervision handler about the de-registration of a client from the event handler
        if (f_isSupervised)
        {
            if (nullptr == m_contexts[EV_ID_SH])
            {
                LOG_ERROR() << "Can't forward deregistration of " << quote(f_name)
                            << " to SH. Please register SH at first.";
            }
            else
            {
                m_contexts[EV_ID_SH]->acceptEvent(EV_EH_CLIENT_DEREGISTERED, f_name);
            }
        }

        status = EStdReturnType::OK;
    }
    return (status);
}

void CEventHandler::registerClient(CIEventAcceptor* f_eventAcceptor, const String& f_name, bool f_isSupervised)
{
    auto it{m_eventContextMap.find(f_name)};
    if (it != m_eventContextMap.end())
    {
        m_contexts[static_cast<unsigned long>(it->second)] = f_eventAcceptor;
    }
    else
    {
        LOG_ERROR() << "Unknown client tried to register at the EH :" << quote(f_name);
    }

    // Inform supervision handler about the registration at the event handler
    if (nullptr == m_contexts[EV_ID_SH])
    {
        LOG_ERROR() << "Can't forward registration of " << quote(f_name) << " to SH. Please register SH at first.";
    }
    else
    {
        if (f_isSupervised)
        {
            m_contexts[EV_ID_SH]->acceptEvent(EV_EH_CLIENT_REGISTERED, f_name);
        }
    }
}

void CEventHandler::registerClient(sh::CISupervisionHandler* f_ish)
{
    m_contexts[EV_ID_SH] = f_ish;
}

void CEventHandler::handleEvent(uint64_t f_event, const String& f_data)
{
    if (EH_INTERNAL_INVALID == f_event)
    {
        LOG_ERROR() << "Got invalid event " << getEventInfo(f_event, f_data);
    }
    else
    {
        // Log if the logging flag is set
        if ((f_event & EV_MASK_LOGGING) != 0U)
        {
            LOG_INFO() << "Broadcasting " << getEventInfo(f_event, f_data);
        }

        // with the approach of event based communication used in STM, it is not possible to
        // identify the clients of STM, therefore, all events will be sent to all registered clients.
        // This means, that the event sender will also get the event it just sent
        {
            std::lock_guard<std::mutex> guard{m_ehClients_lock};
            for (CIExternalInterface* client : m_ehClients)
            {
                client->acceptEventFromEh(f_event, f_data); // HEAP_DOCUMENTATION https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-StateManagement/stm-project-daemon/latest/docs/architecture/Concepts/StateMachine/state_machine_network_state.html
            }
        }

        uint8_t senderId{GetEventSender(f_event)};

        // Forward the event to the stm sub components.
        for (size_t i{0U}; i < m_contexts.size(); ++i)
        {
            // Don't re-send the event to the sender and Skip unregistered contexts.
            // And only forward EV_SH_ALIVE_TOKEN_RESPONSE events to the SH and not to any other subsystem.
            if ((i != static_cast<size_t>(senderId)) && (nullptr != m_contexts[i]))
            {
                if ((EV_SH_ALIVE_TOKEN_RESPONSE == f_event) && (nullptr != m_contexts[EV_ID_SH]))
                {
                    m_contexts[EV_ID_SH]->acceptEvent(f_event, f_data);
                    break;
                }
                else
                {
                    m_contexts[i]->acceptEvent(f_event, f_data);
                }
            }
        }
    }
}

String CEventHandler::getEventInfo(const uint64_t f_event, const String& f_data)
{
    String s{};

    String eventName{};

    if (m_eventNames.get(f_event, eventName))
    {
        s = "<" + eventName + ">";
    }
    else
    {
        s = eventName;
    }

    if (f_data != String())
    {
        s += "<" + f_data + ">";
    }

    return s;
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
