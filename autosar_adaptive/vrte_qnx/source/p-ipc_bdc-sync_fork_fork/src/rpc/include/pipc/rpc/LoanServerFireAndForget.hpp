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

#ifndef PIPC_RPC_LOANSERVERFIREANDFORGET_HPP
#define PIPC_RPC_LOANSERVERFIREANDFORGET_HPP

#include "LoanServer.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief A "Fire And Forget" RPC server which sends no reply.
 *
 * This class uses shared memory to receive requests.
 * This class can be used whenever the server is expecting requests without sending
 * a reply or any other kind of feedback, whether the request has been processed or not.
 *
 * @tparam TRequest The data type of the request.
 *  - void means no data is used for the request
 * @tparam RpcRequestsQueueSize the queue size of PendingRequests.
 */
template<typename TRequest, size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
using LoanServerFireAndForget = LoanServer<void, TRequest, RpcRequestsQueueSize>;

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANSERVERFIREANDFORGET_HPP
