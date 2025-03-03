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

#ifndef PIPC_SA_PIMP_CHANNEL_HPP
#define PIPC_SA_PIMP_CHANNEL_HPP

#include "pipc_sa/utils/FastSemaphore.hpp"
#include "pipc_sa/utils/Semaphore.hpp"

namespace pipc_sa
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
    TQueue queue{};
};

/**
 * @brief Channel specialization for HasNotifier true.
 */
template<typename TQueue>
struct Channel<TQueue, true>
{
    using Queue = TQueue;

    /** @brief The queue used for the channel. */
    TQueue queue{};

    /** @brief The semaphore for send notifications.*/
    utils::FastSemaphore signal{0, true};

    /** @brief Dirty flag of the channel. */
    std::atomic_bool dirty{false};

    /** @brief Function to reset the channel. */
    void reset()
    {
        queue.reset();
        signal.reset();
    }
};

} // namespace pimp
} // namespace pipc_sa

#endif // PIPC_SA_PIMP_CHANNEL_HPP
