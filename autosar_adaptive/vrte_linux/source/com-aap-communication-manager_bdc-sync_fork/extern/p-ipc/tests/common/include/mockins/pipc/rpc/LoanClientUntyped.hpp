/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_LOANCLIENTUNTYPED_HPP
#define PIPC_RPC_LOANCLIENTUNTYPED_HPP

#include "mocks/pipc/rpc/Mock_LoanClientUntyped.hpp"

namespace pipc
{
namespace rpc
{
inline namespace mockin
{
template<bool VoidReply = false>
using LoanClientUntyped = mock::Mock_LoanClientUntyped<VoidReply>;

} // namespace mockin
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANCLIENTUNTYPED_HPP
