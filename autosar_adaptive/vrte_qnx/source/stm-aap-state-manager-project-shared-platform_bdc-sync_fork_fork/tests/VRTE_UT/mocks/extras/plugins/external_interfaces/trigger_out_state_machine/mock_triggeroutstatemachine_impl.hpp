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
/// @file      tests/VRTE_UT/mocks/extras/plugins/external_interfaces/trigger_out_state_machine/mock_triggeroutstatemachine_impl.hpp
/// @brief     Mock of CTriggerOutStateMachineImpl
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#ifndef MOCK_TRIGGER_OUT_STATE_MACHINE_IMPL_HPP_INCLUDED
#define MOCK_TRIGGER_OUT_STATE_MACHINE_IMPL_HPP_INCLUDED

#include "bosch/vrte/stm/eh/mock_iexternalinterface.hpp"
#include "extras/plugins/external_interfaces/trigger_out_state_machine/trigger_out_state_machine_impl.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class Mock_CTriggerOutStateMachineImpl
{
public:
    MOCK_METHOD2(acceptEventFromEh, void(const uint64_t, const String&));
};

Mock_CTriggerOutStateMachineImpl* g_Mock_CTriggerOutStateMachineImplPtr = nullptr;

CREATE_MOCK_INSTANCE(Mock_CTriggerOutStateMachineImpl, g_Mock_CTriggerOutStateMachineImplPtr);

CTriggerOutStateMachineImpl::CTriggerOutStateMachineImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg)
    : m_eh(f_eh)
    , m_ecucfg(f_ecucfg)
    , m_events([](const uint64_t, const String&) {}, CLogger::Context::EH, "")
{
}

CTriggerOutStateMachineImpl::~CTriggerOutStateMachineImpl() {}

void CTriggerOutStateMachineImpl::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    g_Mock_CTriggerOutStateMachineImplPtr->acceptEventFromEh(f_event, f_data);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_TRIGGER_OUT_STATE_MACHINE_IMPL_HPP_INCLUDED
