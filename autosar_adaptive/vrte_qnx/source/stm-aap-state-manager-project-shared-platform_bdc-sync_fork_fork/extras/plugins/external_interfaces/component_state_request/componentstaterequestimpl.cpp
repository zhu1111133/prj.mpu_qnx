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
/// @file      extras/plugins/external_interfaces/component_state_request/componentstaterequestimpl.cpp
/// @brief     ComponentStateRequest interface implementation file
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================
//
// This file implements skeleton parts of ComponentState interface

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "componentstaterequestimpl.hpp"

#include "bosch/vrte/stm/cm/component.hpp"
#include "bosch/vrte/stm/eh/aracominstanceidentifier.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// Constructor used by interfacefactory to create a new CComponentRequestSkeletonImpl object
CComponentRequestSkeletonImpl::CComponentRequestSkeletonImpl(CIEventHandler& eh)
    : ara::sm::skeleton::TriggerOut_ComponentStateRequestSkeleton(
          ara::com::InstanceIdentifier(ARACOM_INSTANCEID_TRIGGEROUT_COMPONENTSTATEREQUEST),
          ara::com::MethodCallProcessingMode::kEventSingleThread)
    , m_eh(eh)
    , m_InterfacePluginName("PLUGIN_COMPONENT_STATE_REQUEST")
    , m_events(
          std::bind(&CComponentRequestSkeletonImpl::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
          CLogger::Context::EH,
          "IF_ComponentStateRequestSkeleton")
{
    static_cast<void>(LOG_DEBUG());

    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, m_InterfacePluginName, true))
    {
        LOG_VERBOSE() << "ComponentStateRequest Interface registered at EH";
    }
    else
    {
        LOG_WARN() << "ComponentStateRequest Interface failed to register at EH";
    }

    setDefault();

    // Set handler for the GETTER in ComponentStateRequest field
    auto res =
        ComponentStateRequest.RegisterGetHandler(std::function<ara::core::Future<ara::sm::ComponentStateRequestType>()>(
            std::bind(&CComponentRequestSkeletonImpl::getStateRequestValue, this)));
    if (!res)
    {
        ara::core::ErrorCode error = res.Error();
        LOG_ERROR() << "RegisterGetHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
    }

    m_events.start();

    // Start offering the ara::com service
    LOG_INFO() << "Starting service for ComponentStateRequest interface with Instance ID "
               << ARACOM_INSTANCEID_TRIGGEROUT_COMPONENTSTATEREQUEST;
    res = OfferService();
    if (res)
    {
        LOG_DEBUG() << "OfferService successful";
    }
    else
    {
        ara::core::ErrorCode error = res.Error();
        LOG_ERROR() << "OfferService failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}

/// Destroy the CComponentRequestSkeletonImpl object
CComponentRequestSkeletonImpl::~CComponentRequestSkeletonImpl()
{
    static_cast<void>(LOG_DEBUG());

    // deregister at EH
    static_cast<void>(
        m_eh.intRemoveClientAtEventHandler(*this, m_InterfacePluginName,
                                           true));  // since we're already dead, can't do much if deregistration fails
}

/// accept events from stm context
void CComponentRequestSkeletonImpl::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    m_events.push(f_event, f_data);
}

/// Called when a client request the actual State of the ComponentStateRequest Field
ara::core::Future<ara::sm::ComponentStateRequestType> CComponentRequestSkeletonImpl::getStateRequestValue(void)
{
    LOG_DEBUG() << "GETTER of ComponentStateRequest field was called via ara::com";
    ara::core::Promise<ara::sm::ComponentStateRequestType> f_requestStatePromise;
    ara::sm::ComponentStateRequestType                     f_requestStateFieldValue_s;
    f_requestStateFieldValue_s = m_requestedStateFieldData_struct;
    f_requestStatePromise.set_value(f_requestStateFieldValue_s);
    return f_requestStatePromise.get_future();
}

void CComponentRequestSkeletonImpl::handleEvent(uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY:
    case EV_CM_REQUEST_COMPONENT_STATE_FORCED:
    {
        LOG_DEBUG() << strevent(f_event, f_data);

        auto arr = SplitString(f_data, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR);
        if (arr.size() != 2)
        {
            LOG_ERROR() << "Expected three data parts: 'component-name' and 'state' (received: " << quote(f_data)
                        << ")";
        }
        else
        {
            const auto& component = arr[0];
            const auto& state     = arr[1];
            auto mode = (EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY == f_event) ? ara::sm::StateUpdateModeType::kVoluntary
                                                                             : ara::sm::StateUpdateModeType::kForced;

            LOG_DEBUG() << "Requesting component state change (component: " << quote(component)
                        << ", state: " << quote(state) << ", mode: " << static_cast<int>(mode) << ")";
            m_requestMutex.lock();
            m_requestedStateFieldData_struct.Component = component;
            m_requestedStateFieldData_struct.State     = state;
            m_requestedStateFieldData_struct.Mode      = mode;
            auto res                                   = ComponentStateRequest.Update(m_requestedStateFieldData_struct);
            if ((!res.HasValue()) && (res.Error() != ara::com::ComErrc::kServiceNotOffered))
            {
                ara::core::ErrorCode error = res.Error();
                LOG_ERROR() << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
            }
            m_requestMutex.unlock();
        }
    }
    break;
    case EV_SH_ALIVE_TOKEN:
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_InterfacePluginName);
    }
    break;
    }
}

void CComponentRequestSkeletonImpl::setDefault()
{
    // Assign default values before starting the service, but don't make any request at the component.
    ara::sm::StateUpdateModeType req_mode      = ara::sm::StateUpdateModeType::kVoluntary;
    m_requestedStateFieldData_struct.State     = "kInit";
    m_requestedStateFieldData_struct.Component = "Dummy";
    m_requestedStateFieldData_struct.Mode      = req_mode;

    // Assign default values at the field before offering the service, this is required due to change in the com
    // framework. Without the update, the application will crash because it won't have a value in the field
    auto res = ComponentStateRequest.Update(m_requestedStateFieldData_struct);
    if ((!res.HasValue()) && (res.Error() != ara::com::ComErrc::kServiceNotOffered))
    {
        ara::core::ErrorCode error = res.Error();
        LOG_ERROR() << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
