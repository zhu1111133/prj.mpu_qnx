/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_RPC_MOCK_LOANSERVERBASE_HPP
#define PIPC_RPC_MOCK_LOANSERVERBASE_HPP

#include "Mock_ServerBase.hpp"
#include "pipc/rpc/ReplyMsg.hpp"
#include "pipc/loan/LoanMsg.hpp"
#include "pipc/rpc/RequestMsg.hpp"
#include "pipc/utils/Tags.hpp"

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

    Mock_LoanServerBase() = default;

    Mock_LoanServerBase(session::ProviderId, rte::IRuntime&, size_t, size_t)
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

    MOCK_METHOD2(reply, void(const RpcRequest&, bool));

    MOCK_METHOD3(reply, void(const RpcRequest&, bool, utils::NoLock));

    MOCK_METHOD2(invalidatePendingRequests, void(session::SessionId, utils::NoLock));
};

} // namespace mock
} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_MOCK_LOANSERVERBASE_HPP
