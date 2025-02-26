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
/// @file      libs/cm/src/bosch/vrte/stm/cm/componentmanager.cpp
/// @brief     State Management subcomponent ComponentManager, main class
///            (Implementation)
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT CM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/cm/component.hpp"
#include "bosch/vrte/stm/cm/componentmanager.hpp"
#include "bosch/vrte/stm/cm/icomponentplugin.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <algorithm>
#include <functional>
#include <memory>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{

using namespace pluginmanager;

CComponentManager::CComponentManager(eh::CIEventHandler&       f_eh,
                                     CIPluginManager&          f_plugins,
                                     const std::string&        f_subsystemName,
                                     std::chrono::milliseconds f_eventLoopPushTimeout)
    : m_events(std::bind(&CComponentManager::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::STM_LOG_CONTEXT,
               "CM",
               f_eventLoopPushTimeout)
    , m_eh(f_eh)
    , m_plugins(f_plugins)
    , m_subsystemName(f_subsystemName)
{
    static_cast<void>(LOG_DEBUG());

    // Set event handler on all CM FSM plugins.
    for (auto& base : m_plugins.getAll(EServerPlugin::cm, EPluginType::stateMachine))
    {
        if (auto baseShared = base.lock())
        {
            if (auto plugin = std::dynamic_pointer_cast<CIComponentPlugin>(baseShared))
            {
                plugin->setEventHandler(&m_eh);
            }
            else
            {
                LOG_ERROR() << "Could not cast plugin to CIComponentPlugin.";
            }
        }
    }
}

CComponentManager::~CComponentManager()
{
    static_cast<void>(LOG_DEBUG());

    // Stop handling events.
    m_events.ignoreEvents();
    m_events.stop();

    std::lock_guard<std::mutex> guard(m_componentsMutex);

    // Clear components
    m_components.clear();
}

/*RULECHECKER_comment(2, 1, check_member_function_missing_static,
"This is a false positive - see PWI #34513 of VRTE Infrastructure Project", false);*/
void CComponentManager::onComponentRegistered(std::shared_ptr<CIComponent> f_component)
{
    static_cast<void>(f_component);
}

/*RULECHECKER_comment(2, 1, check_member_function_missing_static,
"This is a false positive - see PWI #34513 of VRTE Infrastructure Project", false);*/
void CComponentManager::onComponentChangedState(std::shared_ptr<CIComponent> f_component)
{
    static_cast<void>(f_component);
}

void CComponentManager::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    m_events.push(f_event, f_data);
}

void CComponentManager::run()
{
    static_cast<void>(LOG_DEBUG());
    m_events.start();
}

void CComponentManager::handleEvent(uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_EH_REQUEST_COMPONENT_STATE_SUCCESS:
    case EV_EH_REQUEST_COMPONENT_STATE_GENERAL_ERROR:
    case EV_EH_REQUEST_COMPONENT_STATE_PENDING:
    case EV_EH_REQUEST_COMPONENT_STATE_INVALID:
    case EV_EH_REQUEST_COMPONENT_STATE_ABORTED:
    case EV_EH_REQUEST_COMPONENT_STATE_REJECTED:
    case EV_EH_REQUEST_COMPONENT_STATE_UNCHANGED:
    {
        LOG_VERBOSE() << m_eh.getEventInfo(f_event, f_data);

        auto data = SplitString(f_data, COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR);

        if (data.size() != 3)
        {
            LOG_ERROR() << "Unexpected data for state change response: " << quote(f_data);
            break;
        }

        const auto&  componentName = data[0];
        const auto&  state         = data[1];
        connection_t connectionId;
        if (!ToUint16(data[2], connectionId))
        {
            LOG_ERROR() << "Could not convert " << quote(data[2]) << " to uint16_t.";
            break;
        }

        std::lock_guard<std::mutex> componentsGuard(m_componentsMutex);
        auto                        component = m_components.find(connectionId);
        if (component == m_components.end())
        {
            LOG_INFO() << "New component connected (name: " << quote(componentName) << ", state: " << quote(state)
                       << ", id:" << connectionId << ").";

            auto plugin = getPlugin(componentName);
            if (plugin.expired())
            {
                LOG_ERROR() << "No plugin found for component " << quote(componentName)
                            << ". Component will not be serviced.";
            }
            else
            {
                auto newComponent = std::make_shared<CComponent>(*this, m_eh, componentName, plugin);
                static_cast<void>(m_components.insert({connectionId, newComponent}));

                // Register callback for new plugins.
                m_plugins.registerCallback(pluginmanager::EServerPlugin::cm, componentName,
                                           static_cast<pluginmanager::CIPluginManager::callback_t>(std::bind(
                                               &CComponent::onPluginLoaded, newComponent, std::placeholders::_1)));

                // Request last state change
                onComponentRegistered(std::static_pointer_cast<CIComponent>(newComponent));
            }
        }
        else
        {
            LOG_INFO() << "Component state changed (name: " << quote(componentName) << ", state: " << quote(state)
                       << ", status: " << strevent(f_event) << ").";

            component->second->onStateChanged(state, f_event);

            if (EV_EH_REQUEST_COMPONENT_STATE_SUCCESS == f_event)
            {
                onComponentChangedState(std::static_pointer_cast<CIComponent>(component->second));
            }
        }
    }
    break;

    case EV_EH_COMPONENT_DISCONNECTED:
    {
        LOG_VERBOSE() << m_eh.getEventInfo(f_event, f_data);

        uint16_t connectionId;
        if (!ToUint16(f_data, connectionId))
        {
            LOG_ERROR() << "Could not convert " << quote(f_data) << " to uint16_t";
        }
        else
        {
            LOG_INFO() << "Component disconnected (id: " << connectionId << ")";

            std::lock_guard<std::mutex> guard(m_componentsMutex);
            static_cast<void>(m_components.erase(connectionId));
        }
    }
    break;

    case EV_SH_ALIVE_TOKEN:
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_subsystemName);
    }
    break;

    default:
    {
        uint8_t  sender       = GetEventSender(f_event);
        uint16_t stateMachine = GetEventStateMachine(f_event);

        // Handle events coming from plugins.
        if ((EV_ID_CM == sender) && (stateMachine != EV_ID_CM_STATEMACHINE_CORE))
        {
            forwardToPlugins(f_event, f_data);
            m_eh.acceptEvent(f_event);
        }

        // Handle external events.
        if (EV_ID_CM != sender)
        {
            forwardToPlugins(f_event, f_data);
        }
    }
    break;
    }
}

std::vector<CComponentManager::ComponentDebugInfo> CComponentManager::getComponentDebugInfos()
{
    std::vector<ComponentDebugInfo> ret;
    std::lock_guard<std::mutex>     guard(m_componentsMutex);

    for (const auto& component : m_components)
    {
        auto usageP = component.second->getPlugin().lock();
        if (usageP != nullptr)
        {
            ret.push_back({component.second->getName(), component.second->getState(), usageP->getName()});
        }
    }

    return ret;
}

void CComponentManager::forwardToPlugins(uint64_t f_event, const std::string& f_data)
{
    for (auto& base : m_plugins.getAll(EServerPlugin::cm, EPluginType::stateMachine))
    {
        if (auto baseShared = base.lock())
        {
            if (auto plugin = std::dynamic_pointer_cast<CIComponentPlugin>(baseShared))
            {
                plugin->acceptEvent(f_event, f_data);
            }
            else
            {
                LOG_ERROR() << "Could not cast plugin to CIComponentPlugin.";
            }
        }
    }
}

std::weak_ptr<CIComponentPlugin> CComponentManager::getPlugin(const std::string& f_name)
{
    std::weak_ptr<CIComponentPlugin> ret;

    // Try to find plugin with matching name first.
    std::weak_ptr<CIComponentPlugin> plugin;
    std::weak_ptr<CIPlugin>          baseWeak   = m_plugins.get(EServerPlugin::cm, f_name);
    std::shared_ptr<CIPlugin>        baseShared = baseWeak.lock();
    if (baseShared)
    {
        plugin = std::dynamic_pointer_cast<CIComponentPlugin>(baseShared);
    }
    else
    {
        LOG_ERROR() << "Plugin not found.";
    }

    if (baseWeak.expired())
    {
        // No plugin with matching name found.
        // Try to find default state machine instead.
        baseWeak = m_plugins.get(pluginmanager::EServerPlugin::cm, std::string(CM_COMP_NAME_DEFAULT));
    }

    if (auto baseShared = baseWeak.lock())
    {
        ret = std::dynamic_pointer_cast<CIComponentPlugin>(baseShared);
    }
    else
    {
        LOG_WARN() << "No default state machine (named " << quote(std::string(CM_COMP_NAME_DEFAULT)) << ") found.";
    }

    return ret;
}

}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
