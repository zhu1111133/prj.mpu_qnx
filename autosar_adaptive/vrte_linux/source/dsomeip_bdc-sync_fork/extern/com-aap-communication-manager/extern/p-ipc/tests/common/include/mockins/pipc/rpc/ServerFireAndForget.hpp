/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_RPC_SERVERFIREANDFORGET_HPP
#define PIPC_RPC_SERVERFIREANDFORGET_HPP

#include "mocks/pipc/rpc/Mock_ServerFireAndForget.hpp"

namespace pipc
{
namespace rpc
{
template<typename TRequest, size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
using ServerFireAndForget = mock::Mock_ServerFireAndForget<TRequest, RpcRequestsQueueSize>;
}
} // namespace pipc

#endif // PIPC_RPC_SERVERFIREANDFORGET_HPP
