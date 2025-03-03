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
/// @file      genericproxy.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//=============================================================================

#include "genericproxy.hpp"

#include "aracomutils.hpp"

GenericProxy::GenericProxy(const std::string& f_name, const std::string& f_fwSetCmPath)
    : m_name(f_name)
    , m_fwSetCm(f_fwSetCmPath)
{
    LOG_INFO() << "ConnectSync<bosch::vrte::sm::proxy::TriggerIn_GenericProxy>()";
    m_proxy = ConnectSync_WithRetries<proxy_t>(ara::com::InstanceIdentifier("Any"));

    m_fwSetCm.start([this](const std::string& f_content) {
        trigger_t value;
        value.requestType            = bosch::vrte::sm::RequestedSubComponentType::kCm;
        value.cmState.componentName  = "ExampleComponent";
        value.cmState.requestedState = f_content;
        LOG_INFO() << "Setting " << quote("ExampleComponent") << " to state " << quote(f_content);
        m_proxy->Trigger.Set(value).wait();
    });
}
