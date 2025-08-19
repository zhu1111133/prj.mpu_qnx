/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_LOAN_CLIENTFIREANDFORGET_HPP
#define PIPC_RPC_LOAN_CLIENTFIREANDFORGET_HPP

#include "mocks/pipc/rpc/Mock_LoanClientFireAndForget.hpp"

namespace pipc
{
namespace rpc
{
template<typename TRequest>
using LoanClientFireAndForget = mock::Mock_LoanClientFireAndForget<TRequest>;
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOAN_CLIENTFIREANDFORGET_HPP
