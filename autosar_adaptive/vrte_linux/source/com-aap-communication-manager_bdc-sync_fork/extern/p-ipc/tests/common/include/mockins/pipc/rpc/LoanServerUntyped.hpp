/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_LOANSERVERUNTYPED_HPP
#define PIPC_RPC_LOANSERVERUNTYPED_HPP

#include "mocks/pipc/rpc/Mock_LoanServerUntyped.hpp"

namespace pipc
{
namespace rpc
{
template<bool VoidReply = false, bool VoidRequest = false, size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
using LoanServerUntyped = mock::Mock_LoanServerUntyped<VoidReply, VoidRequest, RpcRequestsQueueSize>;
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANSERVERUNTYPED_HPP