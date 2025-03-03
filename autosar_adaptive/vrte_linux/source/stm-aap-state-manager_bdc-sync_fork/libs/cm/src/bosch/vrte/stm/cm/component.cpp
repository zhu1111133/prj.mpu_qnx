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
/// @file      libs/cm/src/bosch/vrte/stm/cm/component.cpp
/// @brief     State Management subcomponent ComponentManager
///            This class represents a component inside the ComponentManager.
///            When a component will register via the ComponentStateStatus interface
///            an object of this class will be created as a representative for the
///            real component. The object handles the connection to libsm and applies
///            the communication protocol. (Implementation)
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT CM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/cm/component.hpp"
#include "bosch/vrte/stm/cm/componentmanager.hpp"
#include "bosch/vrte/stm/cm/icomponentplugin.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <chrono>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{

CComponent::CComponent(CIComponentManager&              f_cm,
                       eh::CIEventHandler&              f_eh,
                       const std::string&               f_name,
                       std::weak_ptr<CIComponentPlugin> f_plugin)
    : m_cm(f_cm)
    , m_eh(f_eh)
    , m_plugin(f_plugin)
    , m_name(f_name)
    , m_timeout("Timeout_Ref", "Component_Timeout_" + f_name)
{
    LOG_DEBUG() << m_name;

    if (auto plugin = m_plugin.lock())
    {
        // Connect the component with the plugin.
        plugin->registerComponent(this);
    }
    else
    {
        LOG_ERROR() << "nullptr reference to component plugin.";
    }
}

CComponent::~CComponent()
{
    LOG_DEBUG() << m_name;

    if (auto plugin = m_plugin.lock())
    {
        plugin->unregisterComponent(this);
    }
}

void CComponent::requestState(const std::string&        f_state,
                              ERequestMode              f_mode,
                              uint32_t                  f_retries,
                              std::chrono::milliseconds f_timeout,
                              bool                      f_abortCurrent)
{
    LOG_DEBUG() << m_name << ": Requesting state change (state: " << f_state
                << ", mode: " << static_cast<uint32_t>(f_mode) << ").";

    // Do not accept empty state strings.
    if (f_state.empty())
    {
        LOG_ERROR() << m_name << ": Invalid (empty) state string.";

        onRequestResult(f_state, EStdReturnType::NOT_OK);
        return;
    }

    if (ERequestMode::kInvalid == f_mode)
    {
        LOG_ERROR() << m_name << ": Invalid request mode.";

        onRequestResult(f_state, EStdReturnType::NOT_OK);
        return;
    }

    Request request{f_state, f_mode, f_retries, f_timeout};

    std::unique_lock<std::mutex> guard(m_requestsMutex);

    if (m_requests.empty())
    {
        LOG_DEBUG() << m_name << ": Sending request to external interface.";
        m_requests.push(request);
        guard.unlock();
        sendRequest(m_requests.front());
    }
    else
    {
        // A request is already running.

        // If the last issued request is for the same state we don't have to do anything.
        if (m_requests.back().state == f_state)
        {
            LOG_DEBUG()
                << m_name
                << ": Request ignored because one with the same state is already at the end of the request queue.";
        }
        else
        {
            if (f_abortCurrent)
            {
                LOG_DEBUG() << m_name << ": Request sent to external interface.";
                m_timeout.abort();
                while (!m_requests.empty())
                {
                    m_requests.pop();
                }
                m_requests.push(request);
                guard.unlock();
                sendRequest(request);
            }
            else
            {
                LOG_DEBUG() << m_name << ": Request queued.";
                m_requests.push(request);
            }
        }
    }
}

void CComponent::onStateChanged(const std::string& f_state, uint64_t f_event)
{
    LOG_DEBUG() << m_name << ": state: " << quote(f_state) << " event: " << strevent(f_event);

    std::unique_lock<std::mutex> guard(m_requestsMutex);

    if (m_requests.empty())
    {
        LOG_WARN() << m_name << ": Received state change without having sent a request before.";
        return;
    }

    if (f_state != m_requests.front().state)
    {
        LOG_WARN() << m_name << ": Received state change to " << quote(f_state) << " while "
                   << quote(m_requests.front().state) << " was requested.";
    }

    m_timeout.abort();

    auto runNextRequestInQueue(true);

    switch (f_event)
    {
    case EV_EH_REQUEST_COMPONENT_STATE_UNCHANGED:
    case EV_EH_REQUEST_COMPONENT_STATE_SUCCESS:
    {
        LOG_INFO() << m_name << ": State change successfull.";

        // It is only save to use the callback, when the plugin still exists.
        Request request = m_requests.front();
        m_requests.pop();
        guard.unlock();

        onRequestResult(f_state, EStdReturnType::OK);

        m_confirmedState = f_state;
    }
    break;

    case EV_EH_REQUEST_COMPONENT_STATE_GENERAL_ERROR:
    case EV_EH_REQUEST_COMPONENT_STATE_INVALID:
    case EV_EH_REQUEST_COMPONENT_STATE_REJECTED:
    case EV_EH_REQUEST_COMPONENT_STATE_TIMEOUT:
    {
        LOG_INFO() << m_name << ": State change failed (status:" << strevent(f_event) << ").";

        // Only retry if request was not forced and there are retries left and the request did not time out.
        if ((EV_EH_REQUEST_COMPONENT_STATE_TIMEOUT != f_event) && decreaseRetryCounter(m_requests.front()))
        {
            Request request = m_requests.front();
            guard.unlock();

            LOG_INFO() << "Retrying state change (state: " << quote(request.state)
                       << ", mode: " << static_cast<int>(request.mode) << ").";
            sendRequest(request);
        }
        else
        {
            guard.unlock();

            // Inform globally about failed component state change.
            m_eh.acceptEvent(EV_CM_ERROR_COMPONENT_STATE_CHANGE_FAILED);

            // Run callback
            guard.lock();
            Request request = m_requests.front();
            m_requests.pop();
            guard.unlock();

            onRequestResult(f_state, EStdReturnType::NOT_OK);
        }
    }
    break;

    case EV_EH_REQUEST_COMPONENT_STATE_PENDING:
    {
        guard.unlock();
        LOG_DEBUG() << m_name << ": State change pending.";

        // wait for more
        runNextRequestInQueue = false;
    }
    break;

    case EV_EH_REQUEST_COMPONENT_STATE_ABORTED:
    {
        guard.unlock();
        LOG_DEBUG() << m_name << ": State change aborted due to other request incoming.";

        // Run callback
        guard.lock();
        Request request = m_requests.front();
        m_requests.pop();
        guard.unlock();

        onRequestResult(f_state, EStdReturnType::NOT_OK);
    }
    break;

    default:
    {
        guard.unlock();
        LOG_ERROR() << m_name << ": Received unknown state change return status: " << strevent(f_event);
    }
    }

    if (runNextRequestInQueue)
    {
        // Run next request in queue.
        guard.lock();
        if (!m_requests.empty())
        {
            Request request = m_requests.front();
            guard.unlock();
            sendRequest(request);
        }
    }
}

bool CComponent::isStateTransitionFinished() const
{
    std::lock_guard<std::mutex> guard(m_requestsMutex);
    return m_requests.empty();
}

void CComponent::onRequestResult(const std::string& f_state, EStdReturnType f_status)
{
    if (auto plugin = m_plugin.lock())
    {
        plugin->requestCallback(this, f_state, f_status);
    }
}

void CComponent::onPluginLoaded(std::weak_ptr<pluginmanager::CIPlugin> f_plugin)
{
    if (auto baseLocked = f_plugin.lock())
    {
        if (auto plugin = std::dynamic_pointer_cast<CIComponentPlugin>(baseLocked))
        {
            if (getName() == plugin->getName() || CM_COMP_NAME_DEFAULT == plugin->getName())
            {
                if (!m_plugin.expired())
                {
                    LOG_WARN() << "New plugin loaded for component " << quote(getName())
                               << " without previous plugin being unloaded first.";
                }

                plugin->setEventHandler(&m_eh);
                plugin->registerComponent(this);
                setPlugin(plugin);
            }
            else
            {
                LOG_WARN() << "Plugin name does not match component name (component: " << quote(getName())
                           << ", plugin: " << quote(plugin->getName()) << ")";
            }
        }
        else
        {
            LOG_ERROR() << "Could not convert plugin to CIComponentPlugin.";
        }
    }
}

void CComponent::timeoutCallback()
{
    LOG_DEBUG() << m_name << ": Component state change request timed out.";

    std::string state;
    {
        std::lock_guard<std::mutex> guard(m_requestsMutex);
        if (!m_requests.empty())
        {
            state = m_requests.front().state;
        }
        else
        {
            LOG_WARN() << "No request in queue.";
        }
    }

    if (!state.empty())
    {
        onStateChanged(state, EV_EH_REQUEST_COMPONENT_STATE_TIMEOUT);
    }
}

void CComponent::sendRequest(const Request& f_request)
{
    auto ret = m_timeout.start(std::chrono::milliseconds(f_request.timeout),
                               static_cast<std::function<void()>>(std::bind(&CComponent::timeoutCallback, this)));
    if (!ret)
    {
        LOG_ERROR() << "Could not start timeout callback thread";
    }
    std::vector<std::string> tmp{m_name, f_request.state};
    auto                     data = JoinStrings(std::move(tmp), cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR);

    switch (f_request.mode)
    {
    case ERequestMode::kVoluntary:
        m_eh.acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY, data);
        break;
    case ERequestMode::kForced:
        m_eh.acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_FORCED, data);
        break;
    default:
        LOG_ERROR() << "Unknown request mode: " << static_cast<int>(f_request.mode);
        break;
    }
}

bool CComponent::decreaseRetryCounter(Request& f_request)
{
    if (ERequestMode::kForced == f_request.mode || 0 == f_request.retries)
    {
        return false;
    }

    f_request.retries--;

    // The last request shall be send with kForced.
    if (0 == f_request.retries)
    {
        f_request.mode = ERequestMode::kForced;
    }

    return true;
}

}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
