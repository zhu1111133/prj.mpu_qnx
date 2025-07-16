/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PIMP_SOCKET_HPP
#define PIPC_PIMP_SOCKET_HPP

#include "Channel.hpp"
#include "ConnectionMode.hpp"
#include "Queue.hpp"
#include "pipc/shmem/Mapping.hpp"

#include <mutex>

namespace pipc
{
namespace pimp
{
namespace internal
{
/**
 * @brief Channel configuration for pimp sockets.
 *
 * Sockets based on pimp are configured to use custom queue implementations with
 * E2E protection of queue state and payload.
 *
 * TODO:
 * Combining the PIMP Queues with a simple semaphore mechanism will
 * lead to spurious notification faults due to the Multi Producer nature.
 * Either use a SP queue with a writer lock or accept these situations
 * at the receiver side.
 */
template<size_t MaxPayload, size_t N, bool HasNotifier>
using Channel = pimp::Channel<Queue<MaxPayload, N, e2e::E2EProtection::kInverse>, HasNotifier>;

/**
 * @brief Internal overlay structure for a channel pair.
 *
 * The channel pair overlay is used as an aid to find the
 * addresses of tx and rx channels when creating a PIMP
 * socket in shared memory.
 */
template<size_t MaxPayload, size_t N, bool HasNotifier>
struct ChannelPair
{
    internal::Channel<MaxPayload, N, HasNotifier> ch0;
    internal::Channel<MaxPayload, N, HasNotifier> ch1;
};

/**
 * @brief Socket base class.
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
 * @tparam HasNotifier Socket includes a notifier or not.
 */

template<size_t MaxPayload, size_t N, bool HasNotifier>
class SocketBase
{
public:
    using TChannel     = internal::Channel<MaxPayload, N, HasNotifier>;
    using TChannelPair = internal::ChannelPair<MaxPayload, N, HasNotifier>;

    /** @brief Storage for a slot with unknown content. */
    using SlotStorage = typename TChannel::Queue::SlotStorage;

    /**
     * @brief Return the no. of messages the socket can hold.
     *
     * @return size_t Capacity of the socket.
     */
    static constexpr size_t capacity()
    {
        return N;
    }

    /** @brief Get the underlying file descriptor. */
    int getFd()
    {
        return mapping_.getFd();
    }

    /** @brief Get the name of the socket. */
    const utils::String& getName() const
    {
        return mapping_.getName();
    }

    /** @brief Get the connection mode. */
    ConnectionMode getConnectionMode() const
    {
        return connectionMode_;
    }

    /**
     * @brief Get the overflow flag.
     *
     * The function returns the state of the overflow flag on the rx channel.
     * The overflow flag gets reset after reading.
     *
     * @param reset Whether to reset the flag to false, if it is true.
     * @return bool Whether an overflow has occurred.
     */
    bool getOverflowFlag(bool reset = false)
    {
        return rx_->queue.getOverflowFlag(reset);
    }

    /**
     * @brief Create a socket.
     *
     * Creates a mem-mapped file with the given name and constructs a
     * Socket into the mapped memory.
     *
     * @param name The name of the socket, used as path in shared memory.
     * @param mode The access permissions for the socket.
     */
    ReturnCode create(const char* name, mode_t mode = 0600U) noexcept
    {
        auto ret = mapping_.create(name, O_RDWR, mode, sizeof(TChannelPair));
        if (ret == ReturnCode::kOk)
        {
            TChannelPair* tmp = new (mapping_.get()) TChannelPair;
            tx_               = &tmp->ch0;
            rx_               = &tmp->ch1;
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
     */
    ReturnCode connect(const char* name, ConnectionMode connectionMode = ConnectionMode::kStraight) noexcept
    {
        auto ret = mapping_.open(name, O_RDWR, sizeof(TChannelPair));
        if (ret == ReturnCode::kOk)
        {
            auto* tmp = reinterpret_cast<TChannelPair*>(mapping_.get());
            switch (connectionMode)
            {
            case ConnectionMode::kStraight:
            {
                tx_ = &tmp->ch1;
                rx_ = &tmp->ch0;
                break;
            }
            case ConnectionMode::kCrossover:
            {
                tx_ = &tmp->ch0;
                rx_ = &tmp->ch1;
                break;
            }
            case ConnectionMode::kLoopBack:
            {
                tx_ = &tmp->ch0;
                rx_ = &tmp->ch0;
                break;
            }
            default:
            {
                return ReturnCode::kGeneralError;
            }
            }

            connectionMode_ = connectionMode;
        }
        return ret;
    }

    /** @brief Close the mapped memory. */
    ReturnCode close()
    {
        return mapping_.close();
    }

    /**
     * @brief Method to try to receive from a socket (non-blocking).
     */
    template<typename T>
    ReturnCode tryReceive(T& val)
    {
        return rx_->queue.try_pop(val);
    }

    /** @brief Try to peek into the receive queue. */
    template<typename T>
    ReturnCode tryPeek(T*& val)
    {
        return rx_->queue.template try_peek<T>(val);
    }

    /** @brief Pop from the receive queue without looking at the data again. */
    ReturnCode tryPop()
    {
        return rx_->queue.try_pop();
    }

protected:
    /** @brief The underlying shmem mapping. */
    shmem::Mapping mapping_;
    /** @brief Channel for sending messages. */
    TChannel* tx_;
    /** @brief Channel for receiving messages. */
    TChannel* rx_;
    /** @brief Mode of the connection*/
    ConnectionMode connectionMode_{ConnectionMode::kStraight};
};

} // namespace internal

/**
 * @brief Socket class specialization without notifier, extending SocketBase.
 *
 * @tparam MaxPayload Maximum payload size per message.
 * @tparam N Maximum no. of pending messages the socket can hold.
 * @tparam HasNotifier = false partial specialization: Socket does not include a notifier.
 */
template<size_t MaxPayload, size_t N, bool HasNotifier = false>
class Socket : public internal::SocketBase<MaxPayload, N, false>
{
public:
    /** @brief Send a message over the socket. */
    template<typename T>
    ReturnCode trySend(const T& val)
    {
        return trySendEmplace<T>(val);
    }

    /** @brief Send function with in-place construction into the queue. */
    template<typename T, typename... Args>
    ReturnCode trySendEmplace(Args&&... args)
    {
        auto ret = this->tx_->queue.template try_emplace<T>(std::forward<Args>(args)...);
        return ret;
    }
};

/**
 * @brief Socket class specialization with notifier, extending SocketBase.
 *
 * @tparam MaxPayload Maximum payload size per message.
 * @tparam N Maximum no. of pending messages the socket can hold.
 * @tparam HasNotifier = true partial specialization: Socket does include a notifier.
 */
template<size_t MaxPayload, size_t N>
class Socket<MaxPayload, N, true> : public internal::SocketBase<MaxPayload, N, true>
{
public:
    /** @brief Send a message over the socket. */
    template<typename T>
    ReturnCode trySend(const T& val)
    {
        return trySendEmplace<T>(val);
    }

    /** @brief Send function with in-place construction into the queue. */
    template<typename T, typename... Args>
    ReturnCode trySendEmplace(Args&&... args)
    {
        // With this lock we avoid that another thread completes a follow-up send
        // and notifies the receiver while we have not finished the emplace.
        std::lock_guard<std::mutex> lock(sendNotificationMutex_);
        auto ret = this->tx_->queue.template try_emplace<T>(std::forward<Args>(args)...);
        if (ret == ReturnCode::kOk)
        {
            this->tx_->signal.post();
        }
        return ret;
    }

    /** @brief Wait for a signal on the receive channel. */
    void wait()
    {
        this->rx_->signal.wait();
    }

    /** @brief Notify the own receive channel. */
    void notifySelf()
    {
        this->rx_->signal.post();
    }

private:
    /** @brief Mutex to make the send+notification operation atomic regarding other send+notification operations. */
    std::mutex sendNotificationMutex_;
};

} // namespace pimp
} // namespace pipc

#endif // PIPC_PIMP_SOCKET_HPP
