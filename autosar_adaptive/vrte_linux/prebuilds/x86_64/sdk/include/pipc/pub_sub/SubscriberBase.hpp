/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_PUB_SUB_SUBSCRIBERBASE_HPP
#define PIPC_PUB_SUB_SUBSCRIBERBASE_HPP

#include "SubscriberPtpLayer.hpp"
#include "pipc/rte/User.hpp"

namespace pipc
{
namespace pub_sub
{
/**
 * @brief SubscriberBase for all subscribers.
 */
template<typename TSubscriberPtpLayer = SubscriberPtpLayer>
class SubscriberBase : public rte::User<TSubscriberPtpLayer>
{
protected:
    using BaseClass = rte::User<TSubscriberPtpLayer>;
    using BaseClass::BaseClass;

public:
    using Mutex            = typename BaseClass::Mutex;
    using EventReceivedCmd = utils::Command<void*, void(void*)>;

    /** @brief Get the current subscription state. */
    SubscriberPublicState getSubscriptionState() const
    {
        return this->getAppLayer().getSubscriptionState();
    }

    /**
     * @brief Subscribe to the publisher.
     */
    void subscribe()
    {
        std::lock_guard<Mutex> lock{this->mutex_};
        subscribe(utils::NoLock{});
    }

    /**
     * @brief Subscribe to the publisher.
     *
     * Variant without locking the mutex.
     */
    void subscribe(utils::NoLock)
    {
        static_cast<void>(this->getAppLayer().template requestActivation<protocol::kApp>(this->endpoint_));
    }

    /**
     * @brief Unsubscribe from the publisher.
     */
    void unsubscribe()
    {
        std::lock_guard<Mutex> lock{this->mutex_};
        unsubscribe(utils::NoLock{});
    }

    /**
     * @brief Unsubscribe from the publisher.
     *
     * Variant without locking the mutex.
     */
    void unsubscribe(utils::NoLock)
    {
        static_cast<void>(this->getAppLayer().template requestDeactivation<protocol::kApp>(this->endpoint_));
    }

    /** @brief Set a subscription state change callback. */
    void registerSubscriptionStateChangeCbk(utils::Command<void*, void(void*, SubscriberPublicState)> callback)
    {
        this->getAppLayer().registerSubscriptionStateChangeCbk(callback);
    }

    /** @brief Set an event receive callback. */
    void registerEventReceivedCbk(EventReceivedCmd callback)
    {
        this->getAppLayer().registerEventReceivedCbk(callback);
    }
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_SUBSCRIBERBASE_HPP
