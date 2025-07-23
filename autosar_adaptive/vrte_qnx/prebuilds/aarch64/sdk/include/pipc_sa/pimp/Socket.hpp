//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_PIMP_SOCKET_HPP
#define PIPC_SA_PIMP_SOCKET_HPP

#include "Channel.hpp"
#include "ConnectionMode.hpp"
#include "Queue.hpp"
#include "pipc_sa/shmem/Mapping.hpp"

#include <mutex>

namespace pipc_sa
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
template<size_t MaxPayload, size_t N, size_t SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD, bool HasNotifier>
using Channel
    = pimp::Channel<Queue<MaxPayload, N, SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD, e2e::E2EProtection::kInverse>,
                    HasNotifier>;

/**
 * @brief Internal overlay structure for a channel pair.
 *
 * The channel pair overlay is used as an aid to find the
 * addresses of tx and rx channels when creating a PIMP
 * socket in shared memory. Additionally, a dirty flag
 * is kept in case a reset of channels is required.
 */
template<size_t MaxPayload, size_t N, size_t SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD, bool HasNotifier>
struct ChannelPair
{
    internal::Channel<MaxPayload, N, SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD, HasNotifier> ch0{};
    internal::Channel<MaxPayload, N, SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD, HasNotifier> ch1{};
    std::atomic_bool dirty{false};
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
 * @tparam SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD the default threshold for PIMP sockets
 */

template<size_t MaxPayload,
         size_t N,
         bool HasNotifier,
         size_t SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD = PIPC_SA_DEFAULT_SOCKET_CAPACITY>
class SocketBase
{
public:
    using TChannel = internal::Channel<MaxPayload, N, SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD, HasNotifier>;
    using TChannelPair = internal::ChannelPair<MaxPayload, N, SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD, HasNotifier>;

    /** @brief Storage for a slot with unknown content. */
    using SlotStorage = typename TChannel::Queue::SlotStorage;

    /**
     * @brief Return the no. of messages the socket can hold.
     *
     * @return size_t Capacity of the socket.
     */
    static constexpr size_t capacity() noexcept
    {
        return N;
    }

    /** @brief Get the underlying file descriptor. */
    int getFd() const noexcept
    {
        return mapping_.getFd();
    }

    /** @brief Get the name of the socket. */
    utils::StringView getName() const noexcept
    {
        return mapping_.getName();
    }

    /** @brief Get the connection mode. */
    ConnectionMode getConnectionMode() const noexcept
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
    bool getOverflowFlag(bool reset = false) noexcept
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
            dirty_            = &tmp->dirty;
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
            /*
            Rationale for RULECHECKER_comment check_reinterpret_cast below:
            The member variables mapping_ contain a shared memory object whose memory is reserved by an mmap call. By
            default, 4096 bytes are reserved. The method 'get()' returns the initial address 'addre_' of the split
            memory. The mmap function ensures a (page-aligned) in the memory. Therefore, the following reinterpret-cast
            is well defined.
            */

            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "A mapping pointer(void*) is converted into a ChannelPair pointer. See rationale.", true)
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
                ret = ReturnCode::kGeneralError;
                break;
            }
            }
            dirty_ = &tmp->dirty;
            if (ret == ReturnCode::kOk)
            {
                connectionMode_ = connectionMode;
            }
        }
        return ret;
    }

    /** @brief Close the mapped memory. */
    ReturnCode close() noexcept
    {
        return mapping_.close();
    }

    /**
     * @brief Method to try to receive from a socket (non-blocking).
     */
    template<typename T>
    ReturnCode tryReceive(T& val) noexcept
    {
        return rx_->queue.try_pop(val);
    }

    /** @brief Try to peek into the receive queue. */
    template<typename T>
    ReturnCode tryPeek(T*& val) noexcept
    {
        return rx_->queue.template try_peek<T>(val);
    }

    /** @brief Pop from the receive queue without looking at the data again. */
    ReturnCode tryPop() noexcept
    {
        return rx_->queue.try_pop();
    }

    /** @brief Returns an approximation of the TX Channel fill level. */
    bool isHalfFull() const noexcept
    {
        return tx_->queue.isHalfFull();
    }

protected:
    /** @brief The underlying shmem mapping. */
    shmem::Mapping mapping_{};
    /** @brief Channel for sending messages. */
    TChannel* tx_{};
    /** @brief Channel for receiving messages. */
    TChannel* rx_{};
    /** @brief Dirty flag of the channel pair. */
    std::atomic_bool* dirty_{};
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
 * @tparam SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD the default threshold for PIMP sockets
 */
template<size_t MaxPayload,
         size_t N,
         bool HasNotifier                                    = false,
         size_t SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD = PIPC_SA_DEFAULT_SOCKET_CAPACITY>
class Socket : public internal::SocketBase<MaxPayload, N, false, SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD>
{
public:
    /** @brief Send a message over the socket. */
    template<typename T>
    ReturnCode trySend(const T& val) noexcept
    {
        return trySendEmplace<T>(val);
    }

    /** @brief Send function with in-place construction into the queue. */
    template<typename T, typename... Args>
    ReturnCode trySendEmplace(Args&&... args) noexcept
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
 * @tparam SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD the default threshold for PIMP sockets
 */
template<size_t MaxPayload, size_t N, size_t SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD>
class Socket<MaxPayload, N, true, SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD>
    : public internal::SocketBase<MaxPayload, N, true, SOCKET_CAPACITY_PERCENTAGE_WARNING_THRESHOLD>
{
public:
    /** @brief Send a message over the socket. */
    template<typename T>
    ReturnCode trySend(const T& val) noexcept
    {
        return trySendEmplace<T>(val);
    }

    /** @brief Send function with in-place construction into the queue. */
    template<typename T, typename... Args>
    ReturnCode trySendEmplace(Args&&... args) noexcept
    {
        // With this lock we avoid that another thread completes a follow-up send
        // and notifies the receiver while we have not finished the emplace.
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lock(sendNotificationMutex_);
        auto ret = this->tx_->queue.template try_emplace<T>(std::forward<Args>(args)...);

        if ((ret == ReturnCode::kOk) || (ret == ReturnCode::kQueueAlmostFull))
        {
            this->tx_->signal.post();
        }

        return ret;
    }

    /** @brief Wait for a signal on the receive channel. */
    void wait() noexcept
    {
        this->rx_->signal.wait();
    }

    /** @brief Notify the own receive channel. */
    void notifySelf() noexcept
    {
        this->rx_->signal.post();
    }

private:
    /** @brief Mutex to make the send+notification operation atomic regarding other send+notification operations. */
    std::mutex sendNotificationMutex_{};
};

} // namespace pimp
} // namespace pipc_sa

#endif // PIPC_SA_PIMP_SOCKET_HPP
