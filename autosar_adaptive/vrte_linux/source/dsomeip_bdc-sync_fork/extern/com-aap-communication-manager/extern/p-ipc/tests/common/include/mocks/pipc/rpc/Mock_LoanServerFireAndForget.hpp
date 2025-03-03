/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_MOCK_LOAN_SERVER_FIRE_AND_FORGET_HPP
#define PIPC_RPC_MOCK_LOAN_SERVER_FIRE_AND_FORGET_HPP

#include "Mock_ServerFireAndForget.hpp"

namespace pipc
{
namespace rpc
{
namespace mock
{
template<typename TRequest, size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
using Mock_LoanServerFireAndForget = Mock_ServerFireAndForget<TRequest, RpcRequestsQueueSize>;

} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_LOAN_SERVER_FIRE_AND_FORGET_HPP
