//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
