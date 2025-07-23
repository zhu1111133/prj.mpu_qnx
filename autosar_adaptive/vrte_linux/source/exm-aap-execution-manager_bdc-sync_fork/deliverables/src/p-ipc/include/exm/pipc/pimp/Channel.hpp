#ifndef EXM_TRANSPORT_CHANNEL_HPP
#define EXM_TRANSPORT_CHANNEL_HPP

#include "exm/pipc/utils/FastSemaphore.hpp"
#include "exm/pipc/utils/Semaphore.hpp"

namespace exmpipc
{
namespace pimp
{
/**
 * @brief Channel State.
 *
 * @remark
 * Not in use currently.
 *
 */
enum class ChannelState : uint8_t
{
    /** @brief Closed (=Inactive). */
    kClosed = 0,
    /** @brief Active channel means it is in use. */
    kActive
};

/**
 * @brief Definition of a channel
 *
 * A channel is a one-way communication medium for message transmission.
 *
 * @remark
 * The prototype concentrates only on channels with notification signal.
 */
template <typename TQueue>
struct Channel
{
    using Queue = TQueue;
    /** @brief The queue used for the channel. */
    TQueue queue;
    /**
     * @brief The signal for send notifications.
     *
     * @todo
     * Create notifier template param with:
     * - kNone      : Notifier stubbed
     * - kSemaphore : FastSemaphore, cnt with IntegralWrapper
     * - kPulse     : Use a QNX pulse if available
     */
    utils::FastSemaphore signal { 0, true };
    /**
     * @brief Flag used for overflow detection.
     *
     * The flag can be set by the sender and reset by the receiver to
     * tell the receiver, that the sender failed to send a message
     * due to a queue overflow.
     */
    std::atomic<bool> overflow { false };
};

} // namespace pimp
} // namespace exmpipc

#endif // TRANSPORT_CHANNEL_HPP
