//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RPC_LOANSERVERBASE_HPP
#define PIPC_RPC_LOANSERVERBASE_HPP

#include "LoanServerPtmpLayer.hpp"
#include "LoanServerPtpLayer.hpp"
#include "ReplyMsg.hpp"
#include "RequestMsg.hpp"
#include "ServerBase.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/loan/AdjustSampleSlots.hpp"
#include "pipc/loan/LoanMsg.hpp"
#include "pipc/loan/LoanedSamplePtr.hpp"
#include "pipc/loan/ServerConfiguration.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/utils/Expect.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief Base class for LoanServer.
 *
 * This base class can be used for "context-free" handling of requests.
 *
 * @todo
 * Get rid of template parameter in the LoanServerPtpLayer/Debitor class!
 */
template<size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
class LoanServerBase : public ServerBase<PIPC_MAX_SRVR_USERS, LoanServerPtpLayer<>, LoanServerPtmpLayer>
{
public:
    using BaseClass       = ServerBase<PIPC_MAX_SRVR_USERS, LoanServerPtpLayer<>, LoanServerPtmpLayer>;
    using Placeholder     = utils::Placeholder;
    using LoanId          = loan::LoanId;
    using RpcRequest      = RequestMsg<LoanId>;
    using RpcReply        = ReplyMsg<LoanId>;
    using RequestDatagram = transport::Datagram<RpcRequest>;

public:
    /** @brief constructor to initialize the ServerBase class and initialize the debitor storage. */
    // clang-format off
    // RULECHECKER_comment(2, 5, check_max_parameters, "Constructor of class LoanServerBase exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on
    LoanServerBase(const session::ProviderId& providerId,
                   rte::IRuntime& runtime,
                   size_t sampleSize,
                   size_t replyOffset,
                   size_t sampleSlots = PIPC_MAX_CONCURRENT_CLIENT_REQUESTS)
        : BaseClass(providerId, runtime), replyOffset_(replyOffset)
    {
        overrideCmdOnDisconnect(CmdDisconnect::create<decltype(&LoanServerBase::InvalidatePendingRequests),
                                                      &LoanServerBase::InvalidatePendingRequests>(*this));
        this->getAppLayer().setSampleConfiguration(sampleSize,
                                                   loan::adjustSampleSlots(sampleSlots,
                                                                           PIPC_MAX_CONCURRENT_CLIENT_REQUESTS));
    }

    /** @brief constructor to initialize the ServerBase class and initialize the debitor storage.
     *
     * Constructor with custom values for stride and no. of slots.
     */
    // clang-format off
    // RULECHECKER_comment(2, 5, check_max_parameters, "Constructor of class LoanServerBase exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on
    LoanServerBase(const session::ProviderId& providerId,
                   rte::IRuntime& runtime,
                   loan::ServerConfiguration serverConfiguration,
                   size_t replyOffset)
        : LoanServerBase(providerId,
                         runtime,
                         serverConfiguration.sampleSize,
                         replyOffset,
                         serverConfiguration.sampleSlots)
    {
    }

    /**
     * @brief Do a registration at the runtime.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    void doRegistration()
    {
        auto callbackReceiveRequest
            = transport::MsgDispatcher::CallbackType::create<decltype(&ReceiveRequest), &ReceiveRequest>(*this);
        BaseClass::doRegistration(callbackReceiveRequest);
    }

    /**
     * @brief Get the next pending request.
     *
     * @param request The object where the request will be written into.
     * @return ReturnCode OK or queue empty.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_member_function_missing_const, "because std::lock_guard<> violates const correctness", false) */
    // clang-format on
    template<typename TRequest, typename TReply>
    ReturnCode getNextPendingRequest(RpcRequest& request, std::pair<TRequest*, TReply*>& dataPtrs)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
        return getNextPendingRequest(request, dataPtrs, utils::NoLock{});
    }

    /**
     * @brief Get the next pending request.
     *
     * Variant without locking the mutex.
     *
     * @param request The object where the request will be written into.
     * @return ReturnCode OK or queue empty.
     */
    template<typename TRequest, typename TReply>
    ReturnCode getNextPendingRequest(RpcRequest& request, std::pair<TRequest*, TReply*>& dataPtrs, utils::NoLock)
    {
        auto ret = this->pendingRequests_.try_pop(request);
        // Request queue could be empty
        if (ret == ReturnCode::kOk)
        {
            auto& clientEndpointEntry = this->endpoint_.getEndpointEntries()[static_cast<std::size_t>(request.sessionId)];
            // Increment the entry's refCount to make sure the endpoint doesn't get overridden, while we refer to its shmem
            clientEndpointEntry.incrementRefCount();
            auto requestPtr = clientEndpointEntry.getEndpoint().getAppLayer().getDebitor().getRawPtr(request.data);
            /*
            Rationale for RULECHECKER_comment check_reinterpret_cast below:
            Calling '...getRawPtr(request.data)' returns the address in 'sampleStorage_' for the transferred
            'request.data' (loanId). The template type 'utils::Placeholder' is set in the customer, which also saves the
            address of type 'utils::Placeholder*' in the local variable 'requestPtr'. Therefore, a reinterpret_cast on
            'TRequest*' and 'TReply*' is possible without problems as the address range is the same. With the second
            cast, the address of the index 'replyOffset_' is used for the address 'requestPtr' starting with the size
            sizeof(utils::Placeholder*), which simply corresponds to an address range.
            */
            // clang-format off
            /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The memory is reinterpreted as a TRequest upon request. See rationale.", true) */
            // clang-format on
            dataPtrs.first  = reinterpret_cast<TRequest*>(requestPtr);
            dataPtrs.second = getAs<TReply>(requestPtr, replyOffset_);
        }
        else
        {
            // only decrement if there are invalid method pendings in the method queue, otherwise
            // getNextPendingRequest() was called when no request has been made
            if (invalidRequestCnt_ > 0U)
            {
                invalidRequestCnt_--;
            }
        }

        return ret;
    }

    /**
     * @brief Invalidate pending requests of disconnected clients.
     *
     * Variant without locking the mutex.
     *
     * @param sessionId the sessionId of the disconnected client.
     */
    inline void invalidatePendingRequests(SessionId sessionId, utils::NoLock)
    {
        BaseClass::invalidatePendingRequests<RpcRequest>(pendingRequests_, sessionId, utils::NoLock{});
    }

    /**
     * @brief Reply to the given rpc request.
     *
     * Sends the loan back to the client.
     *
     * @param rpcRequest The request to be replied to.
     */
    void reply(RpcRequest rpcRequest, bool valid, bool isApError)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
        reply(rpcRequest, valid, isApError, utils::NoLock{});
    }

    /**
     * @brief Reply to the given rpc request.
     *
     * Sends the loan back to the client.
     * Variant without locking the mutex.
     *
     * @param rpcRequest The request to be replied to.
     */
    // clang-format off
    // RULECHECKER_comment(2, 1, check_max_parameters, "Procedure reply exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on
    void reply(RpcRequest rpcRequest, bool valid, bool isApError, utils::NoLock)
    {
        auto& clientEndpointEntry = this->endpoint_.getEndpointEntries()[static_cast<std::size_t>(rpcRequest.sessionId)];
        // Only send the reply if the endpoint entry is still valid, the client could have disconnected in the meantime
        if (clientEndpointEntry.isValid())
        {
            RpcReply reply;
            reply.requestId          = rpcRequest.requestId;
            reply.data               = rpcRequest.data;
            reply.hasValidReply      = valid;
            reply.isApplicationError = isApError;

            sendDatagramLogErrors(clientEndpointEntry.getEndpoint(), reply);
            validRequestCnt_--;
        }
        else
        {
            invalidRequestCnt_--;
        }
        clientEndpointEntry.decrementRefCount();
    }

private:
    /** @brief A wrapper to receive a request. */
    static void ReceiveRequest(LoanServerBase& obj, Socket& socket, RequestDatagram& msg)
    {
        obj.receiveRequest(socket, msg);
    }

    /** @brief Function for receiving a request. */
    inline void receiveRequest(Socket& socket, RequestDatagram msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "Rpc Server " << this->getSessionLayer().getProviderId().toString()
                         << ": Received a request." ;
        // clang-format on

        if (EXPECT_UNLIKELY(!this->isOffering()))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Server: Received a request while not offering." ;
            // clang-format on
            return;
        }

        auto clientEndpoint = endpoint_.get(msg.payload().sessionId);
        if (EXPECT_UNLIKELY(!clientEndpoint))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Server: Received a request with invalid sessionId." ;
            // clang-format on
            return;
        }

        if (EXPECT_UNLIKELY(clientEndpoint->getNetworkLayer().getSocket() != &socket))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Server: Received a request from invalid socket." ;
            // clang-format on
            return;
        }

        loan::LoanId loanId = msg.payload().data;
        auto rawPtr         = clientEndpoint->getAppLayer().getDebitor().getRawPtr(loanId);
        if (EXPECT_UNLIKELY(!rawPtr))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Server: Got invalid loan msg." ;
            // clang-format on
            // Sending empty reply to notify the client that the request is dropped
            RpcReply reply;
            reply.requestId     = msg.payload().requestId;
            reply.data          = loanId;
            reply.hasValidReply = false;

            sendDatagramLogErrors(*clientEndpoint, reply);
            return;
        }

        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        if (EXPECT_UNLIKELY(validRequestCnt_ + invalidRequestCnt_ >= PIPC_MAX_PENDING_RPC_REQUESTS))
        // clang-format on
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Server: Total method requests queue is full." ;
            // clang-format on
            RpcReply reply;
            reply.requestId     = msg.payload().requestId;
            reply.data          = loanId;
            reply.hasValidReply = false;

            sendDatagramLogErrors(*clientEndpoint, reply);
            return;
        }

        ReturnCode ret = pendingRequests_.try_emplace(msg.payload());
        if (EXPECT_UNLIKELY(ret == ReturnCode::kQueueFull))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Server: Pending requests queue is full." ;
            // clang-format on
            // Sending empty reply to notify the client that the request is dropped
            RpcReply reply;
            reply.requestId     = msg.payload().requestId;
            reply.data          = loanId;
            reply.hasValidReply = false;

            sendDatagramLogErrors(*clientEndpoint, reply);
            return;
        }

        validRequestCnt_++;

        if (static_cast<bool>(requestReceivedCbk_))
        {
            requestReceivedCbk_();
        }
    }

    /** @brief A wrapper for sending Datagram and logging errors in case sending was not ok. */
    static inline void sendDatagramLogErrors(Endpoint::PtpEndpoint& clientEndpointEntry, RpcReply reply)
    {
        auto sendResult = clientEndpointEntry.sendDatagram(reply);
        if (EXPECT_UNLIKELY(sendResult != ReturnCode::kOk))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Failed to send reply: " << ToString(sendResult) ;
            // clang-format on
        }
    }

    /**
     * @brief Wrapper to invalidatePendingRequests.
     *
     * @remark
     * The wrapper calls the NoLock variant of invalidatePendingRequests,
     * because this function is a callback either invoked during stopOffer
     * or the reception of a disconnect of a client.
     *
     * @param obj Pointer to the Server object.
     * @param sessionId Session id of the disconnected client.
     */
    static void InvalidatePendingRequests(LoanServerBase& obj, SessionId sessionId)
    {
        obj.invalidatePendingRequests(sessionId, utils::NoLock{});
    }

    template<typename T1, typename T2>
    static T1* getAs(T2 obj[], size_t from)
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The reinterpret_cast on 'T1*' is possible without problems as the address range is the same. See callers of getAs() for the rationale.", true) */
        // clang-format on
        return reinterpret_cast<T1*>(&(obj[from]));
    }

protected:
    /**
     * @brief Queue to store the pending request messages.
     *
     * @remark
     * This queue access must *always* be protected by a mutex, because we need
     * exclusive access for processing client disconnects!
     */
    queue::SpScQueue<RpcRequest, RpcRequestsQueueSize> pendingRequests_{};
    /** @brief The offset used to find the start of the reply in a sample. */
    size_t replyOffset_;
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANSERVERBASE_HPP
