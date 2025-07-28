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

#ifndef PIPC_PUB_SUB_SUBSCRIBERPUBLICSTATE_HPP
#define PIPC_PUB_SUB_SUBSCRIBERPUBLICSTATE_HPP

#include <cstdint>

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
