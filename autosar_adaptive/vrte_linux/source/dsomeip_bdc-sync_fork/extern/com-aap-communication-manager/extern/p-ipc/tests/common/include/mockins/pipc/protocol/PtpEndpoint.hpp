/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_PROTOCOL_PTPENDPOINT_HPP
#define PIPC_PROTOCOL_PTPENDPOINT_HPP

#include "mocks/pipc/protocol/Mock_PtpEndpoint.hpp"

namespace pipc
{
namespace protocol
{
template<typename TNetworkLayer, typename TTransportLayer, typename TSessionLayer, typename TAppLayer>
using PtpEndpoint = mock::Mock_PtpEndpoint<TNetworkLayer, TTransportLayer, TSessionLayer, TAppLayer>;

} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_PTPENDPOINT_HPP
