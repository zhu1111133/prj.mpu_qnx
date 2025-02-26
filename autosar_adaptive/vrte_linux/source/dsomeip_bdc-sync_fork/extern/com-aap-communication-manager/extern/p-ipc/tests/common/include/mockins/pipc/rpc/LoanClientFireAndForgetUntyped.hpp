/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_LOANCLIENTFIREANDFORGETUNTYPED_HPP
#define PIPC_RPC_LOANCLIENTFIREANDFORGETUNTYPED_HPP

#include "mocks/pipc/rpc/Mock_LoanClientFireAndForgetUntyped.hpp"

namespace pipc
{
namespace rpc
{
template<size_t fakeSize = 12>
using LoanClientFireAndForgetUntyped = mock::Mock_LoanClientFireAndForgetUntyped<fakeSize>;
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANCLIENTFIREANDFORGETUNTYPED_HPP
