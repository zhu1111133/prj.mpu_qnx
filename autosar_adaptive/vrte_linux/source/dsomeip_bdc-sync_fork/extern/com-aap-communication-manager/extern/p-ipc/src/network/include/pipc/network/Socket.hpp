/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_NETWORK_SOCKET_HPP
#define PIPC_NETWORK_SOCKET_HPP

#include "TISocket.hpp"
#include "pipc/Config.hpp"
#include "pipc/Logger.hpp"
#include "pipc/network/NodeId.hpp"
#include "pipc/pimp/Socket.hpp"

namespace pipc
{
namespace network
{
/**
 * @brief Takeover of pimp's ConnectionMode
 */
using pimp::ConnectionMode;

namespace internal
{
/**
 * @brief Socket class for setting up a duplex connection.
 *
 * A PIMP socket consists of a pair of channels, one for sending
 * and one for receiving data. It is accessible via a path in shared memory.
 * Additionally a socket contains the information which node is available at
 * the other side of it, given through its node Id.
 *
 * Sockets are initialized via either create or open.
 * Trying to use the socket results in Undefined Behavior if the initialization routine reports an error.
 *
 * @tparam MaxPayload Maximum payload size per message.
 * @tparam N Maximum no. of pending messages the socket can hold.
 * @tparam HasNotifier Socket with or without notifier.
 */
template<size_t MaxPayload, size_t N, bool HasNotifier>
class Socket : public pimp::Socket<MaxPayload, N, HasNotifier>
{
    using BaseClass = pimp::Socket<MaxPayload, N, HasNotifier>;

public:
    /** @brief We adhere to the TISocket interface. */
    constexpr operator TISocket<Socket> &()
    {
        return *reinterpret_cast<TISocket<Socket>*>(this);
    }

    /** @brief Get the id of the node on the other side. */
    NodeId getNodeId() const
    {
        return nodeId_;
    }

    /**
     * @brief Create a socket.
     *
     * Creates a mem-mapped file with the given name and constructs a
     * Socket into the mapped memory.
     *
     * @param name The name of the socket, used as path in shared memory.
     * @param mode The access permissions for the socket.
     * @param nodeId Id for the node on the other side of the socket.
     */
    ReturnCode create(const char* name, mode_t mode = 0600U, NodeId nodeId = 0U) noexcept
    {
        auto ret = BaseClass::create(name, mode);
        if (ret == ReturnCode::kOk)
        {
            nodeId_ = nodeId;
        }
        else
        {
            PIPC_LOG_ERROR() << "Socket::create Creating the mem-mapped file failed with error: " << ToString(ret)
                             << std::endl;
        }
        return ret;
    }

    /**
     * @brief Connect to a socket.
     *
     * Opens a mem-mapped file with the given name and connects to the
     * socket's channels.
     *
     * @param name The name of the socket, used as path in shared memory.
     * @param connectionMode Which mode to use for connection.
     * @param nodeId Id for the node on the other side of the socket.
     */
    ReturnCode connect(const char* name,
                       ConnectionMode connectionMode = ConnectionMode::kStraight,
                       NodeId nodeId                 = 0U) noexcept
    {
        auto ret = BaseClass::connect(name, connectionMode);
        if (ret == ReturnCode::kOk)
        {
            nodeId_ = nodeId;
        }
        else
        {
            PIPC_LOG_ERROR() << "Socket::connect Opening the mem-mapped file failed with error: " << ToString(ret)
                             << std::endl;
        }
        return ret;
    }

    /** @brief Close the mapped memory. */
    void close()
    {
        auto ret = BaseClass::close();
        if (ret != ReturnCode::kOk)
        {
            PIPC_LOG_ERROR() << "Socket::close shm_unlink error: " << ToString(ret) << std::endl;
        }
    }

private:
    /** @brief The id of the node on the other side of the socket. */
    NodeId nodeId_;
};

} // namespace internal

/** @brief Default Socket used within the middleware. */

using Socket = internal::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, true>;

} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_SOCKET_HPP
