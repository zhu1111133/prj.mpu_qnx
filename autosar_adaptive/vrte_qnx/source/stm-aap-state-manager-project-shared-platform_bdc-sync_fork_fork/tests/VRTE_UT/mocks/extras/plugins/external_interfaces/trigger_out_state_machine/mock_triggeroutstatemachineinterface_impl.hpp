//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/extras/plugins/external_interfaces/trigger_out_state_machine/mock_triggeroutstatemachineinterface_impl.hpp
/// @brief     Mock of CTriggerOutServiceSkelImpl
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#ifndef MOCK_TRIGGER_OUT_INTERFACE_STATE_MACHINE_IMPL_HPP_INCLUDED
#define MOCK_TRIGGER_OUT_INTERFACE_STATE_MACHINE_IMPL_HPP_INCLUDED

#include "bosch/vrte/stm/eh/mock_iexternalinterface.hpp"
#include "extras/plugins/external_interfaces/trigger_out_state_machine/trigger_out_state_machine_interface_impl.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
CTriggerOutServiceSkelImpl::CTriggerOutServiceSkelImpl(const String& f_instanceSpecifier, const String& f_stateMachineName, const uint32_t f_instanceID)
    : TriggerOut_StateMachineSkeleton(ara::core::InstanceSpecifier(f_instanceSpecifier))
    , m_stateMachineName(f_stateMachineName)
    , m_serviceInstanceId(f_instanceID)
{}

CTriggerOutServiceSkelImpl::~CTriggerOutServiceSkelImpl()
{}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_TRIGGER_OUT_INTERFACE_STATE_MACHINE_IMPL_HPP_INCLUDED
