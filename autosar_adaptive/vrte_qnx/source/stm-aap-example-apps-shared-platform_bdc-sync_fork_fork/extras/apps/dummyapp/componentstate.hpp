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
/// @file      componentstate.hpp
/// @brief
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//=============================================================================

#include "filewatcher.hpp"

#include "ara/sm/triggerout_componentstaterequest_proxy.h"
#include "ara/sm/triggerout_componentstatestatus_skeleton.h"

#include <memory>
#include <string>

/// @brief ComponentStateStatusProxy and ComponentStateRequestSkeleton combined
struct ComponentState
{
    using request_proxy_t    = ara::sm::proxy::TriggerOut_ComponentStateRequestProxy;
    using request_notifier_t = ara::sm::ComponentStateRequestType;
    using status_skeleton_t  = ara::sm::skeleton::TriggerOut_ComponentStateStatusSkeleton;

    ComponentState();
    ~ComponentState();

    void addComponent(const std::string& f_name, const ara::com::InstanceIdentifier& f_instance);

    struct Component
    {
        std::unique_ptr<status_skeleton_t>      skeleton;
        std::string                             name;
        ara::core::String                       state;
        ara::sm::ComponentStateClientReturnType status;
    };

    Component* getComponent(const std::string& f_name);

    std::unique_ptr<request_proxy_t> m_request_proxy;
    std::vector<Component>           m_components;
};
