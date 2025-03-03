//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RPC_CLIENT_HPP
#define PIPC_RPC_CLIENT_HPP

#include "ClientFireAndForget.hpp"
#include "ReplyMsg.hpp"
#include "RequestMsg.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/transport/Message.hpp"
#include "pipc/utils/Command.hpp"

#include <type_traits>

namespace pipc
{
namespace rpc
{
/**
 * @brief A RPC client which supports self-contained messaging.
 *
 * This client can be used for typical RPC request->reply scenarios.
 *
 * @tparam TReply The data type of the reply.
 *  - void means no real data is returned in the reply, but a reply
 *    is still sent by the server to signalize that the request has been processed
 * @tparam TRequest The data type of the request.
 *  - void means no data is used for the request
 */
template<typename TReply, typename TRequest>
class Client : public ClientBase<>
{
private:
    using BaseClass = ClientBase<>;
    template<typename T>
    using Optional      = utils::Optional<T>;
    using LayerState    = protocol::LayerState;
    using ReplyDatagram = transport::Datagram<ReplyMsg<TReply>>;
    using Socket        = network::Socket;

public:
    using ReplyReceivedCbk = utils::Command<void(utils::Placeholder&, const Optional<TReply>&, RequestId)>;
    /**
     * @brief Constructor for registering the Client with a runtime.
     *
     * @param providerId The Id used to identify the Server.
     * @param replyReceivedCbk Callback invoked whenever a reply is received.
     * @param runtime The runtime used for this Client.
     *
     * @remark
     * Note that the replyReceivedCbk has to be given as constructor parameter.
     * This makes it easier to handle connecting under the hood, as the
     * replyReceivedCbk is always valid after instantiation.
     */
    Client(const session::ProviderId& providerId,
           const ReplyReceivedCbk& replyReceivedCbk,
           rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : BaseClass(providerId, runtime), replyReceivedCbk_(replyReceivedCbk), nextRequestId(0)
    {
    }

    /**
     * @brief Do a registration at the runtime.
     */
    void doRegistration()
    {
        auto callbackReceiveReply
            = transport::MsgDispatcher::CallbackType::create<decltype(&ReceiveReply), &ReceiveReply>(*this);
        BaseClass::doRegistration(callbackReceiveReply);
    }

    /**
     * @brief Send a request to be processed by the server.
     *
     * Non-void variant.
     *
     * @param request The data of the request.
     * @param[out] requestId The Id used to map the request to a reply.
     * @return
     *  - kOk : Sending was successful
     *  - kNetworkError : There was an error sending to the socket
     *  - kNotConnected : Connection to the server is not established
     */
    template<typename T = TRequest, typename = typename std::enable_if<!std::is_void<T>::value>::type>
    ReturnCode sendRequest(const T& request, RequestId& requestId)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
        return sendRequest(request, requestId, utils::NoLock{});
    }

    /**
     * @brief Send a request to be processed by the server.
     *
     * Non-void variant without locking the mutex.
     *
     * @param request The data of the request.
     * @param[out] requestId The Id used to map the request to a reply.
     * @return
     *  - kOk : Sending was successful
     *  - kNetworkError : There was an error sending to the socket
     *  - kNotConnected : Connection to the server is not established
     */
    template<typename T = TRequest, typename = typename std::enable_if<!std::is_void<T>::value>::type>
    ReturnCode sendRequest(const T& request, RequestId& requestId, utils::NoLock)
    {
        if (this->isConnected())
        {
            requestId = nextRequestId++;
            RequestMsg<TRequest> msg;
            msg.requestId = requestId;
            msg.sessionId = this->getSessionLayer().getSessionId();
            msg.data      = request;
            return this->endpoint_.sendDatagram(msg);
        }
        else
        {
            return ReturnCode::kNotConnected;
        }
    }

    /**
     * @brief Send a request to be processed by the server.
     *
     * Void variant.
     *
     * @param[out] requestId The Id used to map the request to a reply.
     * @return
     *  - kOk : Sending was successful
     *  - kNetworkError : There was an error sending to the socket
     *  - kNotConnected : Connection to the server is not established
     */
    template<typename T = TRequest, typename = typename std::enable_if<std::is_void<T>::value>::type>
    ReturnCode sendRequest(RequestId& requestId)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{mutex_};
        // clang-format on
        return sendRequest(requestId, utils::NoLock{});
    }

    /**
     * @brief Send a request to be processed by the server.
     *
     * Void variant without locking the mutex.
     *
     * @param[out] requestId The Id used to map the request to a reply.
     * @return
     *  - kOk : Sending was successful
     *  - kNetworkError : There was an error sending to the socket
     *  - kNotConnected : Connection to the server is not established
     */
    template<typename T = TRequest, typename = typename std::enable_if<std::is_void<T>::value>::type>
    ReturnCode sendRequest(RequestId& requestId, utils::NoLock)
    {
        if (this->isConnected())
        {
            requestId = nextRequestId++;
            RequestMsg<TRequest> msg;
            msg.requestId = requestId;
            msg.sessionId = this->getSessionLayer().getSessionId();
            return this->endpoint_.sendDatagram(msg);
        }
        else
        {
            return ReturnCode::kNotConnected;
        }
    }

private:
    /** @brief Wrapper to receive a reply. */
    static void ReceiveReply(Client<TReply, TRequest>& obj, Socket& socket, ReplyDatagram& msg)
    {
        obj.receiveReply(socket, msg);
    }

    /** @brief Function for receiving a reply. */
    inline void receiveReply(Socket& socket, const ReplyDatagram& msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        // Assert for the correct identity of the server
        if (EXPECT_UNLIKELY(this->getNetworkLayer().getSocket() != &socket))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Client: Got reply msg with invalid identity." ;
            // clang-format on
            return;
        }
        // Assert we really are connected and expect replies
        // HINT: Corrupted messages could reach this function,
        // as datagrams bypass the protocol stack
        if (EXPECT_UNLIKELY(!this->isConnected()))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Rpc Client: Unexpected reply msg received." ;
            // clang-format on
            return;
        }
        replyReceivedCbk_(msg.payload().data, msg.payload().requestId);
    }

    /**
     * @brief Callback for receiving replies from the server.
     *
     * The callback is invoked whenever the client receives a reply to a previous request.
     * The reply data is wrapped in an Optional. If the Optional does not have a value,
     * this means the server was not able to process the request.
     */
    ReplyReceivedCbk replyReceivedCbk_;

    /**
     * @brief Next request Id used, when a request is sent.
     *
     * The request Id is sent together with a request and incremented after
     * each send operation.
     */
    RequestId nextRequestId;
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_CLIENT_HPP
