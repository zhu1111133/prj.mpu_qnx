//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/diagnostic_conversation/diagnosticconversationproxyimpl.hpp
/// @brief     Diagnostic Conversation interface implementation header file
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================
//
// Only registers and uses ActivityStatus field

#ifndef DIAGNOSTICCONVERSATIONPROXYIMPL_HPP_INCLUDED
#define DIAGNOSTICCONVERSATIONPROXYIMPL_HPP_INCLUDED

#include "ara/diag/conversation.h"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"

#include <cstdint>
#include <string>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class CIEventHandler;

class CDiagnosticConversationProxyImpl : public CIExternalInterface
{

public:
    /// @brief          CDiagnosticConversationProxyImpl constructor
    CDiagnosticConversationProxyImpl(CIEventHandler& f_eh);

    /// @brief          Method to destroy the CDiagnosticConversationProxyImpl object
    ~CDiagnosticConversationProxyImpl() override;

    /// @brief          Method to handle changes at ara::com field 'ActivityStatus' of DiagnosticConversation interface
    /// @details        The handler has to be register to be called when a change occurs at the ActivityStatus field
    ///                 In this method there is a context switch from ara::com to stm, therefore it may block when
    ///                 sending events from this interface to Eventhandler
    void activityStatusNotifier(ara::diag::ActivityStatusType f_activityStatus);

    // RULECHECKER_comment(1, 1, check_parameter_name_match, "Parameter unused. See PWI #27098", false);
    void acceptEventFromEh(const uint64_t /* f_event */, const std::string& /*f_data*/) override{};

    /// @brief   Function to start service discovery and register callback handlers
    void registerCallbacks();

private:
    CIEventHandler& m_eh;
};
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // DIAGNOSTICCONVERSATIONPROXYIMPL_HPP_INCLUDED
