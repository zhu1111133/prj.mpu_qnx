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
/// @file      extras/plugins/external_interfaces/diagnostic_conversation/diagnosticconversationproxyimpl.cpp
/// @brief     Proxy Diagnostic Conversation interface implementation functions
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "diagnosticconversationproxyimpl.hpp"

// Event Handler connection
#include "bosch/vrte/stm/eh/ieventhandler.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// Constructor for CDiagnosticConversationProxyImpl
CDiagnosticConversationProxyImpl::CDiagnosticConversationProxyImpl(CIEventHandler& f_eh)
    : m_eh(f_eh)
{
    static_cast<void>(LOG_DEBUG());
    registerCallbacks();
}

/// Destroy CDiagnosticConversationProxyImpl object
CDiagnosticConversationProxyImpl::~CDiagnosticConversationProxyImpl() = default;

/// Handle changes of 'ActivityStatus' field
void CDiagnosticConversationProxyImpl::activityStatusNotifier(ara::diag::ActivityStatusType f_activityStatus)
{
    // Send the change to eventHandler in STM, so it can reach all the other components.
    switch (f_activityStatus)
    {
    case (ara::diag::ActivityStatusType::kActive):
        m_eh.acceptEvent(EV_EH_DIAG_ACTIVITY_ACTIVE);
        LOG_DEBUG() << "DIAG ActivityStatus ACTIVE, EH informed";
        break;
    case (ara::diag::ActivityStatusType::kInactive):
        m_eh.acceptEvent(EV_EH_DIAG_ACTIVITY_INACTIVE);
        LOG_DEBUG() << "DIAG ActivityStatus INACTIVE, EH informed";
        break;

    default:
        LOG_ERROR() << "Got non-specified ActivityStatus updated value, received value is: "
                    << static_cast<uint32_t>(f_activityStatus);
        break;
    }  // end switch
}

void CDiagnosticConversationProxyImpl::registerCallbacks()
{
    static_cast<void>(LOG_DEBUG());
    // Get all the available conversations. Currently only 1 is availabale
    auto conversations = ara::diag::Conversation::GetAllConversations();
    if (!conversations.empty())
    {
        auto res = conversations.front().get().SetActivityNotifier(
            [this](ara::diag::ActivityStatusType f_activityStatus) { this->activityStatusNotifier(f_activityStatus); });
        if (!res)
        {
            ara::core::ErrorCode error = res.Error();
            LOG_ERROR() << "SetActivityNotifier failed: " << error.Message() << " [" << error.SupportData() << "]";
        }
    }
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
