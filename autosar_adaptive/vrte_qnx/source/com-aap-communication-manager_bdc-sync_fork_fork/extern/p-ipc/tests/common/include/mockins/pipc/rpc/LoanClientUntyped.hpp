//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
