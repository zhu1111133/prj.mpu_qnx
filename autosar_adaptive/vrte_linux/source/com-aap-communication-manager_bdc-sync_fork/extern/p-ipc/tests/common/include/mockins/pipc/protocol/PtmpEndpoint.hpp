/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_PROTOCOL_PTMPENDPOINT_HPP
#define PIPC_PROTOCOL_PTMPENDPOINT_HPP

#include "mocks/pipc/protocol/Mock_PtmpEndpoint.hpp"

namespace pipc
{
namespace protocol
{
template<size_t NEndpoints,
         typename TNetworkLayer,
         typename TTransportLayer,
         typename TSessionLayer,
         typename TAppLayer,
         typename TNetworkPtmpLayer,
         typename TTransportPtmpLayer,
         typename TSessionPtmpLayer,
         typename TAppPtmpLayer>
using PtmpEndpoint = mock::Mock_PtmpEndpoint<NEndpoints,
                                             TNetworkLayer,
                                             TTransportLayer,
                                             TSessionLayer,
                                             TAppLayer,
                                             TNetworkPtmpLayer,
                                             TTransportPtmpLayer,
                                             TSessionPtmpLayer,
                                             TAppPtmpLayer>;

} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_PTMPENDPOINT_HPP
