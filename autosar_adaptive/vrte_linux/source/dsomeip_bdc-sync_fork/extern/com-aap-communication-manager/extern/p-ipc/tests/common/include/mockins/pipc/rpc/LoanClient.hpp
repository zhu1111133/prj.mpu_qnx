/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_LOANCLIENT_HPP
#define PIPC_RPC_LOANCLIENT_HPP

#include "mocks/pipc/rpc/Mock_LoanClient.hpp"

namespace pipc
{
namespace rpc
{
template<typename TReply, typename TRequest>
using LoanClient = mock::Mock_LoanClient<TReply, TRequest>;
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANCLIENT_HPP
