//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file
/// tests/VRTE_UT/mocks/extras/plugins/external_interfaces/state_machine_service/mock_state_machine_service_impl.hpp
/// @brief     Mock of StateMachineServiceImpl
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_STATE_MACHINE_SERVICE_IMPL_HPP_INCLUDED
#define MOCK_STATE_MACHINE_SERVICE_IMPL_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "extras/plugins/external_interfaces/state_machine_service/state_machine_service_impl.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class Mock_StateMachineServiceImpl
{
public:
    MOCK_METHOD2(acceptEventFromEh, void(const uint64_t, const String&));
};

Mock_StateMachineServiceImpl* g_Mock_StateMachineServiceImpl = nullptr;

CREATE_MOCK_INSTANCE(Mock_StateMachineServiceImpl, g_Mock_StateMachineServiceImpl);

StateMachineServiceImpl::StateMachineServiceImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg)
    : CIExternalInterface()
    , m_eh(f_eh)
    , m_ecucfg(f_ecucfg)
    , m_events([this](const uint64_t, const String&) {}, CLogger::Context::EH, "IF_StateMachineServiceImpl")
{
}

StateMachineServiceImpl::~StateMachineServiceImpl() {}

void StateMachineServiceImpl::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    g_Mock_StateMachineServiceImpl->acceptEventFromEh(f_event, f_data);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_STATE_MACHINE_SERVICE_IMPL_HPP_INCLUDED
