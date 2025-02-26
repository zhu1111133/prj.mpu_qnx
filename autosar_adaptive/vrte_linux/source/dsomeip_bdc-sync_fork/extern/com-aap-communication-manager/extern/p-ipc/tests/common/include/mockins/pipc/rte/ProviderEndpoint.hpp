/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RTE_PROVIDERENDPOINT_HPP
#define PIPC_RTE_PROVIDERENDPOINT_HPP

#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"
#include "mocks/pipc/session/Mock_ProviderEndpoint.hpp"

namespace pipc
{
namespace session
{
template<size_t NUsers,
         typename TAppLayer     = protocol::mock::Mock_DefaultLayer,
         typename TAppPtmpLayer = protocol::mock::Mock_DefaultLayer>
using ProviderEndpoint = mock::Mock_ProviderEndpoint<NUsers, TAppLayer, TAppPtmpLayer>;

} // namespace session
} // namespace pipc

#endif // PIPC_RTE_PROVIDERENDPOINT_HPP
