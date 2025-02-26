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
