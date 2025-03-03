/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_NETWORK_PTPLAYER_HPP
#define PIPC_NETWORK_PTPLAYER_HPP

#include "Socket.hpp"
#include "pipc/Logger.hpp"
#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/protocol/Protocol.hpp"
#include "pipc/utils/Expect.hpp"

namespace pipc
{
namespace network
{
/**
 * @brief Network PTP layer.
 *
 * Encapsulates the socket we want to send to.
 * The network layer is the lowest layer we have, it also needs to provide
 * a send method.
 */
class PtpLayer : public protocol::DefaultLayer
{
public:
    /** @brief Equal operator. */
    inline bool operator==(const PtpLayer& other) const
    {
        return socket_ == other.socket_;
    }

    /** @brief Retrieve the current socket. */
    Socket* getSocket() const
    {
        return socket_;
    }

    /** @brief Send a message. */
    template<typename T>
    ReturnCode send(const T& msg)
    {
        auto ret = socket_->trySend(msg);
        if (EXPECT_UNLIKELY(ret != ReturnCode::kOk))
        {
            // Dropped PDUs are not handled, thus printing a FATAL log msg
            PIPC_LOG_FATAL() << "network::PtpLayer: Error sending to node " << static_cast<size_t>(socket_->getNodeId())
                             << ", ReturnCode " << ToString(ret) << std::endl;
            return ReturnCode::kNetworkError;
        }
        return ReturnCode::kOk;
    }

    /** @brief Initialize the socket. */
    void init(Socket& socket)
    {
        socket_ = &socket;
    }

    /**
     * @brief Receive a message.
     */
    template<size_t NLayer, typename TMsg, typename T0, typename T1, typename T2, typename T3, typename... TArgs>
    inline ReturnCode receive(PtpEndpoint<T0, T1, T2, T3>& endpoint, TMsg& msg, Socket& socket, TArgs&&... args)
    {
        // Fast path: Assume the socket is as expected; consume it and pass on.
        if (&socket == socket_)
        {
            return protocol::Forward<NLayer>(endpoint, msg, std::forward<TArgs>(args)...);
        }
        else
        {
            return ReturnCode::kNetworkError;
        }
    }

private:
    /** @brief Pointer to the socket, where messages get sent through. */
    Socket* socket_;
};

} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_PTPLAYER_HPP
