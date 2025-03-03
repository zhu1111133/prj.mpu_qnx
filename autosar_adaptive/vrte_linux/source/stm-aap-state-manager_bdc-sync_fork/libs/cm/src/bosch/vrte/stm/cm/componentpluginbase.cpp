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
/// @file      libs/cm/src/bosch/vrte/stm/cm/componentpluginbase.cpp
/// @brief     State Management subcomponent ComponentManager
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT CM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/cm/componentpluginbase.hpp"
#include "bosch/vrte/stm/cm/icomponent.hpp"

#include "bosch/vrte/stm/event.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{

using namespace pluginmanager;

CComponentPluginBase::CComponentPluginBase(const std::string& f_name,
                                           uint32_t           f_version,
                                           EPluginType        f_type,
                                           EServerPlugin      f_server)
    : CPlugin(f_version, f_name, f_type, f_server)
{
}

CComponentPluginBase::~CComponentPluginBase()
{
    std::lock_guard<std::recursive_mutex> guard(m_componentsMutex);
    m_components.clear();
}

void CComponentPluginBase::setEventHandler(CIEventAcceptor* f_eh)
{
    m_eh = f_eh;
}

void CComponentPluginBase::registerComponent(CIComponent* f_component)
{
    if (f_component != nullptr)
    {
        {
            std::lock_guard<std::recursive_mutex> guard(m_componentsMutex);
            static_cast<void>(m_components.insert({f_component, {std::string(), EStdReturnType::NOT_OK}}));
        }

        LOG_DEBUG() << m_name << ": Registered a component to this plugin.";

        // if the component registers after there already was a state change, request that state change now
        if (!m_lastRequestedState.empty())
        {
            f_component->requestState(m_lastRequestedState, m_lastRequestedMode, m_lastRequestedRetries,
                                      m_lastRequestedTimeout, m_lastRequestedAbortCurrent);
        }
    }
    else
    {
        LOG_ERROR() << m_name << ": No component provided!";
    }
}

void CComponentPluginBase::unregisterComponent(CIComponent* f_component)
{
    if (f_component != nullptr)
    {
        std::lock_guard<std::recursive_mutex> guard(m_componentsMutex);
        auto                                  it = m_components.find(f_component);
        if (it != m_components.end())
        {
            static_cast<void>(m_components.erase(it));
        }
        else
        {
            LOG_WARN() << m_name << ": Tried to unregister component from a plugin that was not previously registered.";
        }
    }
    else
    {
        LOG_ERROR() << m_name << ": No component provided!";
    }
}

void CComponentPluginBase::requestState(const std::string&        f_state,
                                        ERequestMode              f_mode,
                                        uint32_t                  f_retries,
                                        std::chrono::milliseconds f_timeout,
                                        callback_t                f_callback,
                                        bool                      f_abortCurrent)
{
    LOG_DEBUG() << f_state;

    // Store the callback.
    // This class uses its own callback, that will collect the responses of
    // all components and then call m_callback once.
    m_callback = f_callback;

    std::lock_guard<std::recursive_mutex> guard(m_componentsMutex);

    // If there are no components registered we return with success right away.
    if (m_components.empty())
    {
        f_callback(f_state, EStdReturnType::OK);
    }

    // Request state change on all connected components.
    for (auto component : m_components)
    {
        if (component.first != nullptr)
        {
            component.first->requestState(f_state, f_mode, f_retries, f_timeout, f_abortCurrent);
        }
    }

    // Remember the state change request in case further components will register.
    m_lastRequestedState        = f_state;
    m_lastRequestedMode         = f_mode;
    m_lastRequestedRetries      = f_retries;
    m_lastRequestedTimeout      = f_timeout;
    m_lastRequestedAbortCurrent = f_abortCurrent;
}

void CComponentPluginBase::requestCallback(CIComponent*       f_component,
                                           const std::string& f_state,
                                           EStdReturnType     f_status)
{
    static_cast<void>(LOG_DEBUG());

    std::lock_guard<std::recursive_mutex> guard(m_componentsMutex);
    auto                                  it = m_components.find(f_component);
    if (it != m_components.end())
    {
        // Store the result for this component.
        it->second.state  = f_state;
        it->second.status = f_status;

        // Calculate overall result.
        EStdReturnType overallStatus       = EStdReturnType::OK;
        bool           allRequestsFinished = true;
        for (const auto& component : m_components)
        {
            const ComponentData& componentData = component.second;

            // If at least one is NOT_OK, the overall result is NOT_OK.
            if (EStdReturnType::NOT_OK == componentData.status)
            {
                overallStatus = EStdReturnType::NOT_OK;
            }

            // If at least one has reported a different state
            // wait for the next reqCallback call to re-evaluate
            // and do nothing here.
            if (f_state != componentData.state)
            {
                allRequestsFinished = false;
                break;
            }
        }

        if (allRequestsFinished)
        {
            // All components have finished their work, let state handler know.
            if (m_callback)
            {
                m_callback(f_state, overallStatus);
                m_callback = nullptr;  // Make sure the callback is not called twice.
            }
            else
            {
                LOG_WARN() << m_name << ": No callback function defined.";
            }
        }
    }
    else
    {
        LOG_ERROR() << m_name << ": Component object is not in map.";
    }
}

void CComponentPluginBase::forwardToEH(uint64_t f_event, const std::string& f_data)
{
    if (m_eh != nullptr)
    {
        m_eh->acceptEvent(f_event, f_data);
    }
    else
    {
        LOG_ERROR() << "EH has not yet been assigned to component plugin.";
    }
}

}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
