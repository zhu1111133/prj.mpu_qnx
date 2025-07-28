//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RPC_SERVER_HPP
#define PIPC_RPC_SERVER_HPP

#include "ExecutorSelector.hpp"
#include "ReplyMsg.hpp"
#include "RequestMsg.hpp"
#include "ServerBase.hpp"
#include "pipc/queue/SpScQueue.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief A class for processing Remote Procedure Calls.
 *
 * This class can be used whenever the server is expecting requests and sending a reply.
 *
 * @tparam TRequest The data type of the request.
 * @tparam TReply The data type of the reply.
 *
 * Supported functionalities:
 * - Support for sync mode (immediate processing of a response by calling processNextRequest())
 * - Support for async mode (queue request for later processing through the command)
 * - API sync & async handling of requests
 */
template<typename TReply, typename TRequest, size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
class Server : public ServerBase<>
{
private:
    using BaseClass       = ServerBase<>;
    using RequestDatagram = transport::Datagram<RequestMsg<TRequest>>;
    using SessionId       = session::SessionId;
    using ProviderId      = session::ProviderId;
    using RpcRequest      = RequestMsg<TRequest>;
    using RpcReply        = ReplyMsg<TReply>;
    using IRuntime        = rte::IRuntime;
    using Socket          = network::Socket;
    using Executor        = typename ExecutorSelector<TReply, TRequest>::Executor;

public:
    /**
     * @brief Constructor for registering this class with a runtime.
     *
     * @param providerId The Id used to identify the Client.
     * @param runtime The runtime used for this Server.
     */
    inline Server(const ProviderId& providerId, IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : ServerBase(providerId, runtime)
    {
        overrideCmdOnDisconnect(
            CmdDisconnect::create<decltype(&Server::InvalidatePendingRequests), &Server::InvalidatePendingRequests>(
                *this));
    }

    /**
     * @brief a method to register the Executor function for the incoming requests.
     *
     * @param executor the executor function.
     * @return ReturnCode tells if an is already registered or passed executor is registered successfully.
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
     * Process a request with request data of type TRequest,
     * calling the executor for it and sending the reply.
     *
     * @return boolean : is there anymore pending requests in the queue
     */
    bool processNextRequest()
    {
        RpcRequest request;
        ReturnCode ret;

        // HINT:
        // The lock is only required for popping from the requests queue and manipulating the
        // client endpoint's refCount.
        // We release it in-between to enable parallel execution of requests.
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
            std::lock_guard<std::mutex> lock(this->mutex_);
            // clang-format on
            ret = pendingRequests_.try_pop(request);
            if (ret == ReturnCode::kOk)
            {
                auto& clientEndpointEntry = endpoint_.getEndpointEntries()[request.sessionId];
                clientEndpointEntry.incrementRefCount();
            }
        }

        if (ret == ReturnCode::kOk)
        {
            RpcReply reply;
            reply.requestId = request.requestId;
            reply.data.emplace();
            execute(request, reply);
            // Only send the reply if the client hasn't disconnected in the meantime
            auto& clientEndpointEntry = endpoint_.getEndpointEntries()[request.sessionId];
            if (clientEndpointEntry.isValid())
            {
                clientEndpointEntry.getEndpoint().sendDatagram(reply);
            }
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
                std::lock_guard<utils::Mutex> lock{this->mutex_};
                // clang-format on
                clientEndpointEntry.decrementRefCount();
            }
            validRequestCnt_--;
        }
        else
        {
            // only decrement if there are invalid method pendings in the method queue, otherwise processNextRequest()
            // was called when no request has been made
            if (invalidRequestCnt_ > 0)
            {
                invalidRequestCnt_--;
            }
        }

        return !pendingRequests_.empty();
    }

    /**
     * @brief Method to process the next pending request.
     *
     * Process a request with request data of type TRequest,
     * calling the executor for it and sending the reply.
     *
     * Variant without locking the mutex.
     *
     * @return boolean : is there anymore pending requests in the queue
     */
    bool processNextRequest(utils::NoLock)
    {
        RpcRequest request;
        ReturnCode ret;

        // HINT:
        // When calling this function fully under lock, we don't need any refCount
        // modifications or checks of client endpoint validities
        ret = pendingRequests_.try_pop(request);
        if (ret == ReturnCode::kOk)
        {
            RpcReply reply;
            reply.requestId = request.requestId;
            reply.data.emplace();
            execute(request, reply);
            auto& clientEndpointEntry = endpoint_.getEndpointEntries()[request.sessionId];
            clientEndpointEntry.getEndpoint().sendDatagram(reply);

            validRequestCnt_--;
        }
        else
        {
            // only decrement if there are invalid method pendings in the method queue, otherwise processNextRequest()
            // was called when no request has been made
            if (invalidRequestCnt_ > 0)
            {
                invalidRequestCnt_--;
            }
        }

        return !pendingRequests_.empty();
    }

protected:
    /**
     * @brief Do a registration at the runtime.
     */
    void doRegistration()
    {
        auto callbackReceiveRequest
            = transport::MsgDispatcher::CallbackType::create<decltype(&ReceiveRequest), &ReceiveRequest>(*this);
        BaseClass::doRegistration(callbackReceiveRequest);
    }

private:
    /** @brief Call executor with a request & a reply. */
    template<typename TRep = TReply, typename TReq = TRequest>
    inline typename std::enable_if<!std::is_void<TRep>::value && !std::is_void<TReq>::value, void>::type execute(
        RpcRequest& request,
        RpcReply& reply)
    {
        executor_(reply.data.value(), request.data);
    }

    /** @brief Call executor with a reply & a void request. */
    template<typename TRep = TReply, typename TReq = TRequest>
    inline typename std::enable_if<!std::is_void<TRep>::value && std::is_void<TReq>::value, void>::type execute(
        RpcRequest&,
        RpcReply& reply)
    {
        executor_(reply.data.value());
    }

    /** @brief Call executor with a request & a void reply. */
    template<typename TRep = TReply, typename TReq = TRequest>
    inline typename std::enable_if<std::is_void<TRep>::value && !std::is_void<TReq>::value, void>::type execute(
        RpcRequest& request,
        RpcReply&)
    {
        executor_(request.data);
    }

    /** @brief Call executor with a void request & a void reply. */
    template<typename TRep = TReply, typename TReq = TRequest>
    inline typename std::enable_if<std::is_void<TRep>::value && std::is_void<TReq>::value, void>::type execute(
        RpcRequest&,
        RpcReply&)
    {
        executor_();
    }

    /** @brief A wrapper to receive a request. */
    static void ReceiveRequest(Server& obj, Socket& socket, RequestDatagram& msg)
    {
        obj.receiveRequest(socket, msg);
    }

    /** @brief Function for receiving a request. */
    inline void receiveRequest(Socket& socket, const RequestDatagram& msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "Rpc Server: Received a request." ;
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

        if (EXPECT_UNLIKELY(validRequestCnt_ + invalidRequestCnt_ >= PIPC_MAX_PENDING_RPC_REQUESTS))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Server: The limit for the maximum number of valid and invalid pending requests has been reached." ;
            // clang-format on
            RpcReply reply;
            reply.requestId = msg.payload().requestId;
            reply.data.reset();
            clientEndpoint->sendDatagram(reply);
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
            reply.requestId = msg.payload().requestId;
            reply.data.reset();
            clientEndpoint->sendDatagram(reply);
            return;
        }

        validRequestCnt_++;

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
    static void InvalidatePendingRequests(Server& obj, SessionId sessionId)
    {
        obj.invalidatePendingRequests(sessionId, utils::NoLock{});
    }

    /**
     * @brief Invalidate pending requests of disconnected clients.
     *
     * Variant without locking the pending requests mutex.
     *
     * @param sessionId the sessionId of the disconnected client.
     */
    inline void invalidatePendingRequests(SessionId sessionId, utils::NoLock)
    {
        BaseClass::invalidatePendingRequests<RpcRequest>(pendingRequests_, sessionId, utils::NoLock{});
    }

    /** @brief the callback function which will process the RPC request */
    Executor executor_;
    /**
     * @brief Queue to store the pending request messages.
     *
     * @remark
     * This queue access must *always* be protected by a mutex, because we need
     * exclusive access for processing client disconnects!
     */
    queue::SpScQueue<RpcRequest, RpcRequestsQueueSize> pendingRequests_;
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_SERVER_HPP
