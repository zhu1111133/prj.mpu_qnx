/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_CLIENTFIREANDFORGET_HPP
#define PIPC_RPC_CLIENTFIREANDFORGET_HPP

#include "mocks/pipc/rpc/Mock_ClientFireAndForget.hpp"

namespace pipc
{
namespace rpc
{
template<typename TRequest>
using ClientFireAndForget = mock::Mock_ClientFireAndForget<TRequest>;
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_CLIENTFIREANDFORGET_HPP
