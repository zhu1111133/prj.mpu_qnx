//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RPC_LOANSERVERUNTYPED_HPP
#define PIPC_RPC_LOANSERVERUNTYPED_HPP

#include "ExecutorSelector.hpp"
#include "LoanServerBase.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief Untyped implementation for Loan Server with synchronuous executor invocation.
 *
 * @todo
 * Get rid of template parameter in the LoanServerPtpLayer/Debitor class!
 */
template<bool VoidReply = false, bool VoidRequest = false, size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
class LoanServerUntyped : public LoanServerBase<RpcRequestsQueueSize>
{
protected:
    using BaseClass       = LoanServerBase<RpcRequestsQueueSize>;
    using Placeholder     = utils::Placeholder;
    using LoanId          = loan::LoanId;
    using RpcRequest      = RequestMsg<LoanId>;
    using RpcReply        = ReplyMsg<LoanId>;
    using RequestDatagram = transport::Datagram<RpcRequest>;

    static_assert(!(VoidReply && VoidRequest),
                  "TReply==void && TRequest==void is not a possible option (already covered by rpc::Server).");

    using Executor = typename GenericExecutorSelector<VoidReply, VoidRequest>::Executor;

public:
    /** @brief Same constructor(s) as the base class. */
    using BaseClass::BaseClass;

    /**
     * @brief Register the Executor function for the incoming requests.
     *
     * @param executor The executor function.
     * @return ReturnCode
     *   - kOk
     *   - kExecutorAlreadyRegistered
     */
    ReturnCode registerExecutor(Executor executor)
    {
        ReturnCode ret = ReturnCode::kExecutorAlreadyRegistered;
        if (!executor_)
        {
            executor_ = executor;
            ret       = ReturnCode::kOk;
        }
        return ret;
    }

    /**
     * @brief Start offering the Server.
     *
     * Checks if an executor is registered and then proceeds to to start the offer.
     *
     * @return ReturnCode kNoExecutorRegistered or returning the Provider ReturnCode for calling startOffer().
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    ReturnCode startOffer()
    {
        if (EXPECT_UNLIKELY(!executor_))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Server: Can't offer without an executor." ;
            // clang-format on
            return ReturnCode::kNoExecutorRegistered;
        }
        return BaseClass::startOffer();
    }

    /**
     * @brief Method to process the next pending request.
     *
     * Calls the matching executor for the pending request and send the back reply.
     *
     * @return boolean If there are more pending requests in the queue
     */
    bool processNextRequest()
    {
        RpcRequest request;
        std::pair<utils::Placeholder*, utils::Placeholder*> dataPtrs;

        if (this->getNextPendingRequest(request, dataPtrs) == ReturnCode::kOk)
        {
            execute(dataPtrs);
            this->reply(request, true, false);
        }

        return !this->pendingRequests_.empty();
    }

    /**
     * @brief Method to process the next pending request.
     *
     * Calls the matching executor for the pending request and send the back reply.
     * Variant without locking the mutex.
     *
     * @return boolean If there are more pending requests in the queue
     */
    bool processNextRequest(utils::NoLock)
    {
        RpcRequest request;
        std::pair<utils::Placeholder*, utils::Placeholder*> dataPtrs;

        if (this->getNextPendingRequest(request, dataPtrs, utils::NoLock{}) == ReturnCode::kOk)
        {
            execute(dataPtrs);
            this->reply(request, true, false, utils::NoLock{});
        }

        return !this->pendingRequests_.empty();
    }

private:
    /** @brief Call executor with a request & a reply. */
    template<bool VoidRep = VoidReply, bool VoidReq = VoidRequest>
    inline typename std::enable_if<!VoidRep && !VoidReq, void>::type execute(
        std::pair<utils::Placeholder*, utils::Placeholder*>& dataPtrs)
    {
        executor_(*dataPtrs.second, *dataPtrs.first);
    }

    /** @brief Call executor with a reply & a void request. */
    template<bool VoidRep = VoidReply, bool VoidReq = VoidRequest>
    inline typename std::enable_if<!VoidRep && VoidReq, void>::type execute(
        std::pair<utils::Placeholder*, utils::Placeholder*> dataPtrs)
    {
        executor_(*dataPtrs.second);
    }

    /** @brief Call executor with a request & a void reply. */
    template<bool VoidRep = VoidReply, bool VoidReq = VoidRequest>
    inline typename std::enable_if<VoidRep && !VoidReq, void>::type execute(
        std::pair<utils::Placeholder*, utils::Placeholder*> dataPtrs)
    {
        executor_(*dataPtrs.first);
    }

protected:
    /** @brief The callback function which will process the RPC request. */
    Executor executor_{};
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANSERVERUNTYPED_HPP
