//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      statedefaultfgproxy.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#include "genericproxy.hpp"

#include "aracomutils.hpp"

static const std::map<std::string, bosch::vrte::sm::RequestedOsmStateType> g_state2Type = {
    {"Init", bosch::vrte::sm::RequestedOsmStateType::kInit},
    {"Run", bosch::vrte::sm::RequestedOsmStateType::kRun},
    {"Update", bosch::vrte::sm::RequestedOsmStateType::kUpdate},
    {"Calibrate", bosch::vrte::sm::RequestedOsmStateType::kCalibrate},
    {"Diagnostic", bosch::vrte::sm::RequestedOsmStateType::kDiagnostic},
    {"PrepareShutdown", bosch::vrte::sm::RequestedOsmStateType::kPrepareShutdown},
    {"Shutdown", bosch::vrte::sm::RequestedOsmStateType::kShutdown}};

GenericProxy::GenericProxy(const std::string& f_name,
                           const std::string& f_fwSetOsmPath,
                           const std::string& f_fwSetCmPath)
    : m_name(f_name)
    , m_fwSetOsm(f_fwSetOsmPath)
    , m_fwSetCm(f_fwSetCmPath)
{
    LOG_INFO() << "ConnectSync<bosch::vrte::sm::proxy::TriggerIn_GenericProxy>()";
    m_proxy = ConnectSync<proxy_t>(ara::com::InstanceIdentifier::Any);

    m_fwSetOsm.start([this](const std::string& f_content) {
        auto it = g_state2Type.find(f_content);
        if (it != g_state2Type.end())
        {
            trigger_t value;
            value.requestType = bosch::vrte::sm::RequestedSubComponentType::kOsm;
            value.osmState    = it->second;
            LOG_INFO() << "Setting OSM state to " << quote(f_content);
            m_proxy->Trigger.Set(value);
        }
        else
        {
            LOG_ERROR() << "Could not map " << quote(f_content) << " to an OSM request state.";
        }
    });

    m_fwSetCm.start([this](const std::string& f_content) {
        trigger_t value;
        value.requestType            = bosch::vrte::sm::RequestedSubComponentType::kCm;
        value.cmState.componentName  = "ExampleComponent";
        value.cmState.requestedState = f_content;
        LOG_INFO() << "Setting " << quote("ExampleComponent") << " to state " << quote(f_content);
        m_proxy->Trigger.Set(value);
    });
}
