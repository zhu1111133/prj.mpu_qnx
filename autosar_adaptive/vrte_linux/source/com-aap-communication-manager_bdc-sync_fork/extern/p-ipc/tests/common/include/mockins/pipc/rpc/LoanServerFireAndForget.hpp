/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_LOANSERVERFIREANDFORGET_HPP
#define PIPC_RPC_LOANSERVERFIREANDFORGET_HPP

#include "mocks/pipc/rpc/Mock_LoanServerFireAndForget.hpp"

namespace pipc
{
namespace rpc
{
template<typename TRequest, size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
using LoanServerFireAndForget = mock::Mock_LoanServerFireAndForget<TRequest, RpcRequestsQueueSize>;
}
} // namespace pipc

#endif // PIPC_RPC_LOANSERVERFIREANDFORGET_HPP
