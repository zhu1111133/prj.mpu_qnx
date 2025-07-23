/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_LOANSERVERFIREANDFORGETUNTYPED_HPP
#define PIPC_RPC_LOANSERVERFIREANDFORGETUNTYPED_HPP

#include "mocks/pipc/rpc/Mock_LoanServerFireAndForgetUntyped.hpp"

namespace pipc
{
namespace rpc
{
template<size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
using LoanServerFireAndForgetUntyped = mock::Mock_LoanServerFireAndForgetUntyped<RpcRequestsQueueSize>;
}
} // namespace pipc

#endif // PIPC_RPC_LOANSERVERFIREANDFORGETUNTYPED_HPP
