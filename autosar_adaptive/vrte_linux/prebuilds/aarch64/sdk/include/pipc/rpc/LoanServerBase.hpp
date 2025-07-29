/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_RPC_LOANSERVERBASE_HPP
#define PIPC_RPC_LOANSERVERBASE_HPP

#include "LoanServerPtmpLayer.hpp"
#include "LoanServerPtpLayer.hpp"
#include "ReplyMsg.hpp"
#include "RequestMsg.hpp"
#include "ServerBase.hpp"
#include "pipc/loan/LoanMsg.hpp"
#include "pipc/loan/LoanedSamplePtr.hpp"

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
    LoanServerBase(session::ProviderId providerId, rte::IRuntime& runtime, size_t sampleSize, size_t replyOffset)
        : BaseClass(providerId, runtime), replyOffset_(replyOffset)
    {
        overrideCmdOnDisconnect(&LoanServerBase::InvalidatePendingRequests, this);
        this->getAppLayer().setStride(sampleSize);
    }

    /**
     * @brief Do a registration at the runtime.
     */
    void doRegistration()
    {
        BaseClass::doRegistration(&ReceiveRequest);
    }

    /**
     * @brief Get the next pending request.
     *
     * @param request The object where the request will be written into.
     * @return ReturnCode OK or queue empty.
     */
    template<typename TRequest, typename TReply>
    ReturnCode getNextPendingRequest(RpcRequest& request, std::pair<TRequest*, TReply*>& dataPtrs)
    {
        std::lock_guard<Mutex> lock{mutex_};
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
            auto& clientEndpointEntry = this->endpoint_.getEndpointEntries()[request.sessionId];
            // Increment the entry's refCount to make sure the endpoint doesn't get overridden, while we refer to its shmem
            clientEndpointEntry.incrementRefCount();
            auto requestPtr
                = clientEndpointEntry.getEndpoint().template getLayer<protocol::kApp>().getDebitor().getRawPtr(
                    request.data);
            dataPtrs.first  = reinterpret_cast<TRequest*>(requestPtr);
            dataPtrs.second = reinterpret_cast<TReply*>(&(requestPtr[replyOffset_]));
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
    void reply(const RpcRequest& rpcRequest, bool valid)
    {
        std::lock_guard<Mutex> lock{mutex_};
        reply(rpcRequest, valid, utils::NoLock{});
    }

    /**
     * @brief Reply to the given rpc request.
     *
     * Sends the loan back to the client.
     * Variant without locking the mutex.
     *
     * @param rpcRequest The request to be replied to.
     */
    void reply(const RpcRequest& rpcRequest, bool valid, utils::NoLock)
    {
        auto& clientEndpointEntry = this->endpoint_.getEndpointEntries()[rpcRequest.sessionId];
        // Only send the reply if the endpoint entry is still valid, the client could have disconnected in the meantime
        if (clientEndpointEntry.isValid())
        {
            RpcReply reply;
            reply.requestId     = rpcRequest.requestId;
            reply.data          = rpcRequest.data;
            reply.hasValidReply = valid;
            clientEndpointEntry.getEndpoint().sendDatagram(reply);
        }
        clientEndpointEntry.decrementRefCount();
    }

private:
    /** @brief A wrapper to receive a request. */
    static void ReceiveRequest(LoanServerBase& obj, Socket& socket, RequestDatagram* msg)
    {
        obj.receiveRequest(socket, *msg);
    }

    /** @brief Function for receiving a request. */
    inline void receiveRequest(Socket& socket, const RequestDatagram& msg)
    {
        std::lock_guard<Mutex> lock{mutex_};
        PIPC_LOG_DEBUG() << "Rpc Server " << this->getSessionLayer().getProviderId().toString()
                         << ": Received a request." << std::endl;

        if (EXPECT_UNLIKELY(!this->isOffering()))
        {
            PIPC_LOG_ERROR() << "Rpc Server: Received a request while not offering." << std::endl;
            return;
        }

        auto clientEndpoint = endpoint_.get(msg.payload().sessionId);
        if (EXPECT_UNLIKELY(!clientEndpoint))
        {
            PIPC_LOG_ERROR() << "Rpc Server: Received a request with invalid sessionId." << std::endl;
            return;
        }

        if (EXPECT_UNLIKELY(clientEndpoint->getSocket() != &socket))
        {
            PIPC_LOG_ERROR() << "Rpc Server: Received a request from invalid socket." << std::endl;
            return;
        }

        loan::LoanId loanId = msg.payload().data;
        auto rawPtr         = clientEndpoint->template getLayer<protocol::kApp>().getDebitor().getRawPtr(loanId);
        if (EXPECT_UNLIKELY(!rawPtr))
        {
            PIPC_LOG_ERROR() << "Rpc Server: Got invalid loan msg." << std::endl;
            // Sending empty reply to notify the client that the request is dropped
            RpcReply reply;
            reply.requestId     = msg.payload().requestId;
            reply.data          = loanId;
            reply.hasValidReply = false;
            clientEndpoint->sendDatagram(reply);
            return;
        }

        ReturnCode ret = pendingRequests_.try_emplace(msg.payload());
        if (EXPECT_UNLIKELY(ret == ReturnCode::kQueueFull))
        {
            PIPC_LOG_ERROR() << "Rpc Server: Pending requests queue is full." << std::endl;
            // Sending empty reply to notify the client that the request is dropped
            RpcReply reply;
            reply.requestId     = msg.payload().requestId;
            reply.data          = loanId;
            reply.hasValidReply = false;
            clientEndpoint->sendDatagram(reply);
            return;
        }

        if (requestReceivedCbk_)
        {
            requestReceivedCbk_();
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
    static void InvalidatePendingRequests(LoanServerBase* obj, SessionId sessionId)
    {
        obj->invalidatePendingRequests(sessionId, utils::NoLock{});
    }

protected:
    /**
     * @brief Queue to store the pending request messages.
     *
     * @remark
     * This queue access must *always* be protected by a mutex, because we need
     * exclusive access for processing client disconnects!
     */
    SpScQueue<RpcRequest, RpcRequestsQueueSize> pendingRequests_;
    /** @brief The offset used to find the start of the reply in a sample. */
    size_t replyOffset_;
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOANSERVERBASE_HPP
