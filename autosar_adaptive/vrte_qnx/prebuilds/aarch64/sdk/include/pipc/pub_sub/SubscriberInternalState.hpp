//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PUB_SUB_SUBSCRIBERINTERNALSTATE_HPP
#define PIPC_PUB_SUB_SUBSCRIBERINTERNALSTATE_HPP

namespace pipc
{
namespace pub_sub
{
/**
 * @brief Subscriber state of a subscriber.
 *
 * This is the "internal" state of the subscriber, the state it is actually in.
 */
enum class SubscriberInternalState : uint8_t
{
    /** @brief Subscribed with publisher's confirmation. */
    kSubscribed,
    /** @brief Subscription pending. */
    kSubscriptionPending,
    /** @brief Unsubscribed with publisher's confirmation. */
    kNotSubscribed,
    /** @brief Unsubscription pending. */
    kUnsubscriptionPending,
    /**
     * @brief Invalid, cannot subscribe (yet).
     *
     * @todo
     * This state is kind of redundant, we could also ask the lower layer for its state
     * (connected / not connected). But currently such a callback is missing
     * in the protocol API and this eliminates the need to introduce it.
     * This state would make sense if we were allowed to connect but not subscribe
     * for some use case, though..
     */
    kInvalid
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_SUBSCRIBERINTERNALSTATE_HPP
