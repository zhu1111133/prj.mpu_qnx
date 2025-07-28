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

#ifndef PIPC_RPC_MOCK_LOANSERVERBASE_HPP
#define PIPC_RPC_MOCK_LOANSERVERBASE_HPP

#include "Mock_ServerBase.hpp"
#include "pipc/rpc/ReplyMsg.hpp"
#include "pipc/loan/LoanMsg.hpp"
#include "pipc/rpc/RequestMsg.hpp"
#include "pipc/utils/Tags.hpp"
#include "pipc/loan/ServerConfiguration.hpp"

namespace pipc
{
namespace rpc
{
namespace mock
{
template<size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
class Mock_LoanServerBase : public Mock_ServerBase<>
{
public:
    using LoanId      = loan::LoanId;
    using Placeholder = utils::Placeholder;
    using RpcRequest  = RequestMsg<LoanId>;
    using PipcServerConfig = pipc::loan::ServerConfiguration;

    Mock_LoanServerBase() = default;

    Mock_LoanServerBase(session::ProviderId, rte::IRuntime&, const PipcServerConfig&, size_t)
    {
    }

    template<typename TRequest, typename TReply>
    ReturnCode getNextPendingRequest(RpcRequest& request, std::pair<TRequest*, TReply*>& dataPtrs)
    {
        auto& tmp = *reinterpret_cast<std::pair<Placeholder*, Placeholder*>*>(&dataPtrs);
        return getNextPendingRequest(request, tmp);
    }
    MOCK_METHOD2(getNextPendingRequest, ReturnCode(RpcRequest&, std::pair<Placeholder*, Placeholder*>&));

    template<typename TRequest, typename TReply>
    ReturnCode getNextPendingRequest(RpcRequest& request, std::pair<TRequest*, TReply*>& dataPtrs, utils::NoLock)
    {
        auto& tmp = *reinterpret_cast<std::pair<Placeholder*, Placeholder*>*>(&dataPtrs);
        return getNextPendingRequest(request, tmp, utils::NoLock{});
    }
    MOCK_METHOD3(getNextPendingRequest, ReturnCode(RpcRequest&, std::pair<Placeholder*, Placeholder*>&, utils::NoLock));

    MOCK_METHOD3(reply, void(const RpcRequest&, bool, bool));

    MOCK_METHOD4(reply, void(const RpcRequest&, bool, bool, utils::NoLock));

    MOCK_METHOD2(invalidatePendingRequests, void(session::SessionId, utils::NoLock));
};

} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_LOANSERVERBASE_HPP
