//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
template<typename TSubscriberPtpLayer = SubscriberPtpLayer<>>
class SubscriberBase : public rte::User<TSubscriberPtpLayer>
{
protected:
    using BaseClass = rte::User<TSubscriberPtpLayer>;
    using BaseClass::BaseClass;

public:
    using Mutex            = typename BaseClass::Mutex;
    using EventReceivedCmd = utils::Command<void(utils::Placeholder&)>;

    /** @brief Get the current subscription state. */
    SubscriberPublicState getSubscriptionState() const
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        return getSubscriptionState(utils::NoLock{});
    }

    /**
     * @brief Get the current subscription state.
     *
     * Variant without locking the mutex.
     */
    SubscriberPublicState getSubscriptionState(utils::NoLock) const
    {
        return this->getAppLayer().getSubscriptionState();
    }

    /**
     * @brief Unsubscribe from the publisher.
     */
    void unsubscribe()
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        unsubscribe(utils::NoLock{});
    }

    /**
     * @brief Unsubscribe from the publisher.
     *
     * Variant without locking the mutex.
     */
    void unsubscribe(utils::NoLock)
    {
        static_cast<void>(
            this->getAppLayer().template requestDeactivation<static_cast<size_t>(protocol::LayerType::kApp)>(
                this->endpoint_));
    }

    /** @brief Set a subscription state change callback. */
    void registerSubscriptionStateChangeCbk(utils::Command<void(utils::Placeholder&, SubscriberPublicState)> callback)
    {
        this->getAppLayer().registerSubscriptionStateChangeCbk(callback);
    }

    /** @brief Set an event receive callback. */
    void registerEventReceivedCbk(EventReceivedCmd callback)
    {
        this->getAppLayer().registerEventReceivedCbk(callback);
    }

protected:
    /**
     * @brief Subscribe to the publisher.
     */
    void subscribe()
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        subscribe(utils::NoLock{});
    }

    /**
     * @brief Subscribe to the publisher.
     *
     * Variant without locking the mutex.
     */
    void subscribe(utils::NoLock)
    {
        static_cast<void>(this->getAppLayer().template requestActivation<static_cast<size_t>(protocol::LayerType::kApp)>(
            this->endpoint_));
    }
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_SUBSCRIBERBASE_HPP
