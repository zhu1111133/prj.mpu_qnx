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

#ifndef PIPC_NETWORK_SOCKET_HPP
#define PIPC_NETWORK_SOCKET_HPP

#include "TISocket.hpp"
#include "pipc/Config.hpp"
#include "pipc/logger/Logger.hpp"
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
template<size_t MaxPayload, size_t N>
class Socket : public pimp::Socket<MaxPayload, N, true>
{
    using BaseClass = pimp::Socket<MaxPayload, N, true>;

public:
    Socket() : BaseClass()
    {
    }

    /** @brief We adhere to the TISocket interface. */
    explicit constexpr operator TISocket<Socket>&()
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The current socket object is reinterpreted as a generic socket template interface object.
        This is defined behavior since the standard socket type is set as template parameter for
        the generic socket template interface type, which reinterpreted_cast back to the original
        type before calling methods on it.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The current socket object is represented by a generic template interface socket project. See rationale.", true) */
        // clang-format on
        return *reinterpret_cast<TISocket<Socket>*>(this);
    }

    /** @brief Get the id of the node on the other side. */
    NodeId getNodeId() const
    {
        return nodeId_;
    }

    /** @brief Get the UID of the process on the other side. */
    uid_t getPeerUID() const
    {
        return peerUID_;
    }

    /** @brief Set the UID of the process on the other side. */
    void setPeerUID(uid_t peerUID)
    {
        peerUID_ = peerUID;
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
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
    ReturnCode create(const char* name, mode_t mode = 0600U, NodeId nodeId = 0U) noexcept
    {
        auto ret = BaseClass::create(name, mode);
        if (ret == ReturnCode::kOk)
        {
            nodeId_ = nodeId;
        }
        else
        {
            PIPC_LOG_ERROR() << "Socket::create Creating the mem-mapped file failed with error: " << ToString(ret);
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
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "Preserve this function signature for maintainability.", true); */
    // clang-format on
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
            PIPC_LOG_ERROR() << "Socket::connect Opening the mem-mapped file failed with error: " << ToString(ret);
        }
        return ret;
    }

    /** @brief Close the mapped memory. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    void close()
    {
        auto ret = BaseClass::close();
        if (ret != ReturnCode::kOk)
        {
            PIPC_LOG_ERROR() << "Socket::close shm_unlink error: " << ToString(ret);
        }
    }

    /** @brief Resets the TX Channel. */
    void resetTxChannel()
    {
        this->tx_->reset();
    }

    /** @brief Sets the dirty flag of the TX Channel. */
    void setTxDirtyFlag(bool dirty)
    {
        this->tx_->dirty.store(dirty, std::memory_order_relaxed);
    }

    /** @brief Returns the dirty flag of the TX Channel. */
    bool isTxDirty() const
    {
        return this->tx_->dirty.load(std::memory_order_relaxed);
    }

    /** @brief Resets the RX Channel. */
    void resetRxChannel()
    {
        this->rx_->reset();
    }

    /** @brief Sets the dirty flag of the RX Channel. */
    void setRxDirtyFlag(bool dirty)
    {
        this->rx_->dirty.store(dirty, std::memory_order_relaxed);
    }

    /** @brief Returns the dirty flag of the RX Channel. */
    bool isRxDirty() const
    {
        return this->rx_->dirty.load(std::memory_order_relaxed);
    }

private:
    /** @brief The id of the node on the other side of the socket. */
    NodeId nodeId_{0U};
    /** @brief The UID of the process on the other side of the socket. */
    uid_t peerUID_{static_cast<uid_t>(-1)};
};

} // namespace internal

/** @brief Default Socket used within the middleware. */

using Socket = internal::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE>;

} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_SOCKET_HPP
