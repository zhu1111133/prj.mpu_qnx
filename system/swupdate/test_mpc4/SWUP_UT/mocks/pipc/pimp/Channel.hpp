/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PIMP_CHANNEL_HPP
#define PIPC_PIMP_CHANNEL_HPP

#include "pipc/utils/FastSemaphore.hpp"
#include "pipc/utils/Semaphore.hpp"

namespace pipc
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
 */
template<typename TQueue, bool HasNotifier = false>
struct Channel
{
    using Queue = TQueue;
    /** @brief The queue used for the channel. */
    TQueue queue;
};

/**
 * @brief Channel specialization for HasNotifier true.
 */
template<typename TQueue>
struct Channel<TQueue, true>
{
    using Queue = TQueue;

    /** @brief The queue used for the channel. */
    TQueue queue;

    /** @brief The semaphore for send notifications.*/
    utils::FastSemaphore signal{0, true};
};

} // namespace pimp
} // namespace pipc

#endif // PIPC_PIMP_CHANNEL_HPP
