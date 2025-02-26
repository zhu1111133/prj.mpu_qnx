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

#ifndef PIPC_RPC_SERVERFIREANDFORGET_HPP
#define PIPC_RPC_SERVERFIREANDFORGET_HPP

#include "ExecutorSelector.hpp"
#include "RequestMsg.hpp"
#include "ServerBase.hpp"
#include "pipc/queue/SpScQueue.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief A "Fire And Forget" RPC server which sends no reply.
 *
 * This class can be used whenever the server is expecting requests without sending
 * a reply or any other kind of feedback, whether the request has been processed or not.
 *
 * @tparam TRequest The data type of the request.
 *  - void means no data is used for the request
 */
template<typename TRequest, size_t RpcRequestsQueueSize = PIPC_MAX_PENDING_RPC_REQUESTS>
class ServerFireAndForget : public ServerBase<>
{
private:
    using BaseClass       = ServerBase<>;
    using RequestDatagram = transport::Datagram<RequestMsg<TRequest>>;
    using SessionId       = session::SessionId;
    using RpcRequest      = RequestMsg<TRequest>;
    using Executor        = typename ExecutorSelector<void, TRequest>::Executor;

public:
    /**
     * @brief Constructor for registering this class with a runtime.
     *
     * @param providerId The Id used to identify the ClientFireAndForget.
     * @param replyReceivedCbk Callback invoked whenever a request is received.
     * @param runtime The runtime used for this ServerFireAndForget.
     */
    ServerFireAndForget(const session::ProviderId& providerId,
                        rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : ServerBase(providerId, runtime)
    {
        overrideCmdOnDisconnect(CmdDisconnect::create<decltype(&ServerFireAndForget::InvalidatePendingRequests),
                                                      &ServerFireAndForget::InvalidatePendingRequests>(*this));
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

    /** @brief a method to register the Executor function for the incoming requests.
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
     * @brief Method to process the next pending request.
     *
     * Process a request with request data of type TRequest,
     * calling the executor for it.
     *
     * @return boolean : is there anymore pending requests in the queue
     */
    bool processNextRequest()
    {
        RpcRequest request;
        ReturnCode ret;

        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
            std::lock_guard<std::mutex> lock(this->mutex_);
            // clang-format on
            ret = pendingRequests_.try_pop(request);
        }
        if (ret == ReturnCode::kOk)
        {
            execute(request);
            validRequestCnt_--;
        }
        else
        {
            // only decrement if there are invalid method pendings in the method queue, otherwise processNextRequest()
            // was called when no request has been made
            if (invalidRequestCnt_ > 0U)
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
     * calling the executor for it.
     *
     * Variant without locking the mutex.
     *
     * @return boolean : is there anymore pending requests in the queue
     */
    bool processNextRequest(utils::NoLock)
    {
        RpcRequest request;
        ReturnCode ret;

        ret = pendingRequests_.try_pop(request);
        if (ret == ReturnCode::kOk)
        {
            execute(request);
            validRequestCnt_--;
        }
        else
        {
            // only decrement if there are invalid method pendings in the method queue, otherwise processNextRequest()
            // was called when no request has been made
            if (invalidRequestCnt_ > 0U)
            {
                invalidRequestCnt_--;
            }
        }

        return !pendingRequests_.empty();
    }

    /**
     * @brief calls the Provider startOffer() (only if an executor is registered).
     *
     * @return ReturnCode tells if NoExecutorRegistered or reuturning the Provider ReturnCode for calling startOffer().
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

private:
    /** @brief Call executor with a request & a void reply. */
    template<typename TReq = TRequest>
    inline typename std::enable_if<!std::is_void<TReq>::value, void>::type execute(RpcRequest& request)
    {
        executor_(request.data);
    }

    /** @brief Call executor with a void request & a void reply. */
    template<typename TReq = TRequest>
    inline typename std::enable_if<std::is_void<TReq>::value, void>::type execute(RpcRequest&)
    {
        executor_();
    }

    /** @brief A wrapper to receive a request. */
    static void ReceiveRequest(ServerFireAndForget& obj, Socket& socket, RequestDatagram& msg)
    {
        obj.receiveRequest(socket, msg);
    }

    /** @brief Function for receiving a request. */
    inline void receiveRequest(Socket& socket, const RequestDatagram& msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        auto clientEndpoint = endpoint_.get(msg.payload().sessionId);
        if (EXPECT_UNLIKELY(!clientEndpoint))
        {
            return;
        }

        if (EXPECT_UNLIKELY(clientEndpoint->getNetworkLayer().getSocket() != &socket))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Server: SessionId doesn't match." ;
            // clang-format on
            return;
        }

        if (EXPECT_UNLIKELY(!this->isOffering()))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Server: Unexpected Request msg received." ;
            // clang-format on
            return;
        }
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        if (EXPECT_UNLIKELY(validRequestCnt_ + invalidRequestCnt_ >= PIPC_MAX_PENDING_RPC_REQUESTS))
        // clang-format on
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Server: The limit for the maximum number of valid and invalid pending requests has been reached." ;
            // clang-format on
            return;
        }

        ReturnCode ret = pendingRequests_.try_emplace(msg.payload());
        if (EXPECT_UNLIKELY(ret == ReturnCode::kQueueFull))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_INFO() << "Rpc Server: pending requests Queue is full." ;
            // clang-format on
            return;
        }

        validRequestCnt_++;

        if (static_cast<bool>(requestReceivedCbk_))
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
    static void InvalidatePendingRequests(ServerFireAndForget& obj, SessionId sessionId)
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
    Executor executor_{};
    /**
     * @brief Queue to store the pending request messages.
     *
     * @remark
     * This queue access must *always* be protected by a mutex, because we need
     * exclusive access for processing client disconnects!
     */
    queue::SpScQueue<RpcRequest, RpcRequestsQueueSize> pendingRequests_{};
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_SERVERFIREANDFORGET_HPP
