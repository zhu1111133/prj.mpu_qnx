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
/// @file      tests/VRTE_UT/mocks/extras/plugins/external_interfaces/network_state/mock_network_state_impl.hpp
/// @brief     Mock of NetworkStateProxyImpl
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_NETWORK_STATE_IMPL_HPP_INCLUDED
#define MOCK_NETWORK_STATE_IMPL_HPP_INCLUDED

#include "bosch/vrte/stm/eh/mock_iexternalinterface.hpp"
#include "external_interfaces/network_state/network_state_impl.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
class Mock_NetworkStateProxyImpl : public Mock_CIExternalInterface
{
public:
};

Mock_NetworkStateProxyImpl* g_mockNetworkStateProxyImpl = nullptr;
CREATE_MOCK_INSTANCE(Mock_NetworkStateProxyImpl, g_mockNetworkStateProxyImpl);

NetworkStateProxyImpl::NetworkStateProxyImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg)
    : m_eh(f_eh)
    , m_ecucfg(f_ecucfg)
    , m_configStorage()
    , m_retryFindNMServiceThread("RetryFindNMService_Ref", "RetryFindNMService")
{
}

NetworkStateProxyImpl::~NetworkStateProxyImpl() {}

void NetworkStateProxyImpl::acceptEventFromEh(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    g_mockNetworkStateProxyImpl->acceptEventFromEh(f_event, f_data);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_NETWORK_STATE_IMPL_HPP_INCLUDED
