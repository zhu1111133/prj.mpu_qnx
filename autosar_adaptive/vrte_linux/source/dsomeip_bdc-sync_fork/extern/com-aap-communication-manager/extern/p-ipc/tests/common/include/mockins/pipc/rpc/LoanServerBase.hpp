/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_RPC_LOANSERVERBASE_HPP
#define PIPC_RPC_LOANSERVERBASE_HPP

#include "mocks/pipc/rpc/Mock_LoanServerBase.hpp"

namespace pipc
{
namespace rpc
{
inline namespace mockin
{
template<size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
using LoanServerBase = mock::Mock_LoanServerBase<RpcRequestsQueueSize>;
}
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANSERVERBASE_HPP
