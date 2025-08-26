/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_CLIENT_HPP
#define PIPC_RPC_CLIENT_HPP

#include "mocks/pipc/rpc/Mock_Client.hpp"

namespace pipc
{
namespace rpc
{
template<typename TResponse = void, typename TRequest = void>
using Client = mock::Mock_Client<TResponse, TRequest>;
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_CLIENT_HPP
