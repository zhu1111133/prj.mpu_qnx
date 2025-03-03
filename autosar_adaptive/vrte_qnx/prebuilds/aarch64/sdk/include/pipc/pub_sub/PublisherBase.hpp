//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021, Robert Bosch GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PUB_SUB_PUBLISHERBASE_HPP
#define PIPC_PUB_SUB_PUBLISHERBASE_HPP

#include "PublisherPtmpLayer.hpp"
#include "pipc/Config.hpp"
#include "pipc/rte/Provider.hpp"

namespace pipc
{
namespace pub_sub
{
namespace internal
{
/**
 * @brief PublisherBase for type-independent implementation parts of Publisher.
 *
 * Contains the following type-independent elements:
 * - Subscription handling
 * - The subscriber list
 * - State management of the Publisher
 * - Base functions for sending data of type T
 *
 * The PTMP layer is a template parameter, since the exact handling of
 * subscription requests and sending data messages can vary depending on
 * the publisher implementation.
 *
 * @remark
 * The base class is carefully designed to minimize code duplication and
 * optimize branch prediction:
 * The ReceiveRequest callback with the subscription logic is the same for all
 * publishers, meaning the same function will be registered at the
 * MsgDispatcher.
 */
template<size_t NSubscribers = PIPC_MAX_USERS_PER_PROVIDER, typename TPublisherPtmpLayer = PublisherPtmpLayer<>, typename TPublisherPtpLayer = protocol::DefaultLayer>
class PublisherBase : public rte::Provider<NSubscribers, TPublisherPtpLayer, TPublisherPtmpLayer>
{
    static_assert(NSubscribers <= 64U, "Pub/Sub implementation currently supports max. 64 subscribers.");
    using BaseClass = rte::Provider<NSubscribers, TPublisherPtpLayer, TPublisherPtmpLayer>;

protected:
    using BaseClass::BaseClass;

public:
    using HasSubscribersCmd = utils::Command<void(utils::Placeholder&, bool)>;
    using Mutex             = typename BaseClass::Mutex;

    /**
     * @brief Function used to check if there are any active subscribers
     */
    inline bool hasSubscribers()
    {
        return this->getAppLayer().hasSubscribers();
    }

    /**
     * @brief Set a callback to be invoked when the publisher has subscribers.
     */
    inline void registerHasSubscribersCbk(HasSubscribersCmd callback)
    {
        this->getAppLayer().registerHasSubscribersCbk(callback);
    }

    /**
     * @brief Unregister the hasSubscribers callback.
     */
    inline void unregisterHasSubscribersCbk()
    {
        this->getAppLayer().unregisterHasSubscribersCbk();
    }

    /**
     * @brief Start offering subscriptions to the publisher.
     *
     * In case the subscription is offered, pending subscription
     * requests will be acknowledged.
     */
    inline void startOfferSubscription()
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        startOfferSubscription(utils::NoLock{});
    }

    /**
     * @brief Start offering subscriptions to the publisher.
     *
     * Variant without locking the mutex.
     */
    inline void startOfferSubscription(utils::NoLock)
    {
        this->getAppLayer().startOfferSubscription(this->endpoint_);
    }

    /**
     * @brief Stop offering subscriptions to the publisher.
     *
     * In case the subscription offer is stopped, all active
     * subscriptions will be reset to pending subscriptions.
     */
    inline void stopOfferSubscription()
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        stopOfferSubscription(utils::NoLock{});
    }

    /**
     * @brief Stop offering subscriptions to the publisher.
     *
     * Variant without locking the mutex.
     */
    inline void stopOfferSubscription(utils::NoLock)
    {
        this->getAppLayer().stopOfferSubscription(this->endpoint_);
    }
};

} // namespace internal

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_PUBLISHERBASE_HPP
