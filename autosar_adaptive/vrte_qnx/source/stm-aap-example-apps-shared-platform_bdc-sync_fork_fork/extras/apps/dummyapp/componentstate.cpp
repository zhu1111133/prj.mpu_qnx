//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      componentstate.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//=============================================================================

#include "componentstate.hpp"

#include "aracomutils.hpp"

#include <cstdlib>  // std::getenv

static const std::map<ara::sm::StateUpdateModeType, std::string> g_mode2string = {
    {ara::sm::StateUpdateModeType::kInvalid, "kInvalid"},
    {ara::sm::StateUpdateModeType::kVoluntary, "kVoluntary"},
    {ara::sm::StateUpdateModeType::kForced, "kForced"},
};

ComponentState::ComponentState()
{
    LOG_INFO() << "ConnectSync<ara::sm::proxy::TriggerOut_ComponentStateRequestProxy>()";
    m_request_proxy = ConnectSync_WithRetries<request_proxy_t>(ara::com::InstanceIdentifier("Any"));

    Subscribe<ara::sm::proxy::fields::ComponentStateRequest, request_notifier_t>(
        m_request_proxy->ComponentStateRequest,
        [this](const request_notifier_t& t_value) {
            LOG_INFO() << "ComponentStateRequest received (component: " << quote(std::string(t_value.Component.c_str()))
                       << ", state: " << t_value.State << ", mode: " << g_mode2string.at(t_value.Mode) << ")";

            const char* confirm_env = std::getenv("COMPONENTSTATENOCONFIRM");
            if (confirm_env)
            {
                LOG_INFO() << "Not confirming component state request, because COMPONENTSTATENOCONFIRM is set.";
            }
            else
            {
                std::string componentName{t_value.Component.c_str()};
                if (auto* component = getComponent(componentName))
                {
                    component->state = t_value.State;
                    ara::sm::ComponentStateStatusType state{component->name, component->state, component->status};
                    component->skeleton->ComponentStateStatus.Update(state);
                }
            }
        },
        10);
}

ComponentState::~ComponentState()
{
    if (m_request_proxy)
    {
        m_request_proxy->ComponentStateRequest.Unsubscribe();
    }
}

ComponentState::Component* ComponentState::getComponent(const std::string& f_name)
{
    for (auto& component : m_components)
    {
        if (component.name == f_name)
        {
            return &component;
        }
    }
    return nullptr;
}

void ComponentState::addComponent(const std::string& f_name, const ara::com::InstanceIdentifier& f_instance)
{
    m_components.emplace_back(Component{nullptr, f_name, "kInit", ara::sm::ComponentStateClientReturnType::kSuccess});
    auto& component = m_components.back();

    component.skeleton = std::make_unique<status_skeleton_t>(f_instance);
    if (!component.skeleton)
    {
        LOG_FATAL() << "out of memory";
        std::exit(EXIT_FAILURE);
    }

    component.skeleton->ComponentStateStatus.RegisterGetHandler(
        [this, f_name]() -> ara::core::Future<ara::sm::ComponentStateStatusType> {
            ara::sm::ComponentStateStatusType state;
            state.Component = f_name;
            if (auto* component = getComponent(f_name))
            {
                state.State = component->state;

                // @todo: So far we did not need this. But just in case, the original implementation
                //        provided a file watcher for every component in order to set the return status.
                state.Status = component->status;
            }
            else
            {
                LOG_FATAL() << "Could not get component " << quote(f_name)
                            << ". The component was not correctly added to m_components.";
                state.Status = ara::sm::ComponentStateClientReturnType::kGeneralError;
            }

            ara::core::Promise<ara::sm::ComponentStateStatusType> promise;
            promise.set_value(state);
            return promise.get_future();
        });

    ara::sm::ComponentStateStatusType state{component.name, component.state, component.status};
    component.skeleton->ComponentStateStatus.Update(state);

    component.skeleton->OfferService();
}
