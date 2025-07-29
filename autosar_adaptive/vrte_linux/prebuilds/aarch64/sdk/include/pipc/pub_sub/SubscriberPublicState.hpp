/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_PUB_SUB_SUBSCRIBERPUBLICSTATE_HPP
#define PIPC_PUB_SUB_SUBSCRIBERPUBLICSTATE_HPP

#include <stdint.h>

namespace pipc
{
namespace pub_sub
{
/**
 * @brief Subscription state of a subscriber.
 *
 * This is the "public" state of the subscriber, as seen from outside.
 */
enum class SubscriberPublicState : uint8_t
{
    /** @brief Subscribed with publisher's confirmation. */
    kSubscribed,
    /** @brief Unsubscribed with publisher's confirmation. */
    kNotSubscribed,
    /** @brief Subscription requested, waiting for publisher's response. */
    kSubscriptionPending
};

/** @brief Helper function for a nicer output. */
inline const char* ToString(SubscriberPublicState state)
{
    const char* str;
    switch (state)
    {
    case SubscriberPublicState::kSubscribed:
        str = "Subscribed";
        break;
    case SubscriberPublicState::kNotSubscribed:
        str = "Not subscribed";
        break;
    case SubscriberPublicState::kSubscriptionPending:
        str = "Subscription pending";
        break;
    default:
        str = "Unknown";
        break;
    }
    return str;
}

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_SUBSCRIBERPUBLICSTATE_HPP
