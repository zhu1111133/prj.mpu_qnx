//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_PIPC_EVENT_SUBSCRIBER_BASE_HPP
#define COM_BINDING_PIPC_EVENT_SUBSCRIBER_BASE_HPP

#include "ara/com/IProxyEvent.hpp"
#include "binding/ReadableComponentIdentifier.hpp"
#include "binding_pipc/ProviderIdGenerator.hpp"
#include "config/Service.hpp"
#include "pipc/pub_sub/LoanSubscriber.hpp"
#include "pipc/pub_sub/LoanSubscriberConfiguration.hpp"
#include "pipc/sd/Runtime.hpp"
#include "utils/CallbackDispatcher.hpp"
#include "utils/Logger.hpp"

#include <functional>

namespace com
{
namespace binding_pipc
{
/**
 * @brief Base class for EventSubscriber and EventSubscriberSerialized.
 *
 */
template<typename SampleType, typename PipcSubscriber>
class EventSubscriberBase : public ara::com::IProxyEvent<SampleType>
{
public:
    using ComErrc               = ara::com::ComErrc;
    using SubscriberPublicState = pipc::pub_sub::SubscriberPublicState;
    using PipcSubscriberConfig  = pipc::pub_sub::LoanSubscriberConfiguration;
    using E2ESMState            = ara::com::e2e::SMState;
    using PipcProviderId        = pipc::session::ProviderId;
    using EventReceivedCmd      = typename PipcSubscriber::EventReceivedCmd;
    using Dispatcher            = utils::CallbackDispatcher;
    /** \brief Constructor */
    template<typename ContextT, typename ConfigT>
    EventSubscriberBase(const ContextT& deploymentContext, const ConfigT& config)
        : ara::com::IProxyEvent<SampleType>(),
          subscriber_(ProviderIdGenerator::Generate(deploymentContext, config),
                      pipc::sd::Runtime::GetInstance(),
                      PipcSubscriberConfig{pipc::loan::calcStride<SampleType>(),
                                           config.maxPublisherSlots(),
                                           config.maxSubscriberSlots()}),
          smState_(E2ESMState::kStateMDisabled),
          dispatcher_{},
          receiveHandler_{},
          // coverity[cert_exp34_c_violation] The Adaptive Studio will check for valid configuration so conversion of config.name() to c_str cannot be nullptr in the code.
          // coverity[NULL_RETURNS] The Adaptive Studio will check for valid configuration so conversion of config.name() to c_str cannot be nullptr in the code.
          readableComponentId_({deploymentContext, config.name()->c_str()})
    {
        dispatcher_.registerCallback([this]() { this->internalReceiveHandler(); });
    }

    /** \brief Constructor with stride as input.*/
    template<typename ContextT, typename ConfigT>
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "wi 57333 - All data member are initialized in the initializer list.", false);
    EventSubscriberBase(const ContextT& deploymentContext, const ConfigT& config, size_t stride)
        : ara::com::IProxyEvent<SampleType>(),
          subscriber_(ProviderIdGenerator::Generate(deploymentContext, config),
                      pipc::sd::Runtime::GetInstance(),
                      PipcSubscriberConfig{stride, config.maxPublisherSlots(), config.maxSubscriberSlots()}),
          smState_(E2ESMState::kStateMDisabled),
          dispatcher_{},
          receiveHandler_{},
          // coverity[cert_exp34_c_violation] The Adaptive Studio will check for valid configuration so conversion of config.name() to c_str cannot be nullptr in the code.
          // coverity[NULL_RETURNS] The Adaptive Studio will check for valid configuration so conversion of config.name() to c_str cannot be nullptr in the code.
          readableComponentId_({deploymentContext, config.name()->c_str()})
    {
        dispatcher_.registerCallback([this]() { this->internalReceiveHandler(); });
    }

    /** \brief Destructor for correctly handling different proxy types. */
    ~EventSubscriberBase()
    {
        UnsetReceiveHandler();
        UnsetSubscriptionStateChangeHandler();
    }

    void init() override
    {
        subscriber_.doRegistration();
    }

    void deinit() override
    {
        // In case of IAM grant denied, the subscriber is not registered and the dispatcher not started
        if (!isGrantDenied())
        {
            subscriber_.doUnregistration();
            dispatcher_.stop();
        }
    }

    /** \brief Subscribe to the event and set the maxSampleCount to be received.*/
    ara::core::Result<void> Subscribe(std::size_t maxSampleCount) override
    {
        if (isGrantDenied())
        {
            utils::Logger::GetInstance().LogError() << readableComponentId_ << " IAM grant denied.";
            return ara::core::Result<void>::FromError(ComErrc::kGrantEnforcementError);
        }

        if (this->GetSubscriptionState() != ara::com::SubscriptionState::kNotSubscribed)
        {
            if (subscriber_.getSubscriptionMaxSampleCount() != maxSampleCount)
            {
                utils::Logger::GetInstance().LogError()
                    << readableComponentId_ << " maxSampleCout " << maxSampleCount << " differs from previous value "
                    << subscriber_.getSubscriptionMaxSampleCount();
                return ara::core::Result<void>::FromError(ComErrc::kMaxSampleCountNotRealizable);
            }

            return ara::core::Result<void>::FromValue();
        }

        subscriber_.subscribe(maxSampleCount);
        if (EXPECT_UNLIKELY(subscriber_.getSubscriptionMaxSampleCount() != maxSampleCount))
        {
            utils::Logger::GetInstance().LogWarn()
                << readableComponentId_ << " The requested maxSampleCount of " << maxSampleCount
                << " is not realizable. Max possible is " << subscriber_.getSubscriptionMaxSampleCount();
            subscriber_.unsubscribe();
            return ara::core::Result<void>::FromError(ComErrc::kMaxSampleCountNotRealizable);
        }
        return ara::core::Result<void>::FromValue();
    }

    /** \brief unsubscribe from the event.*/
    void Unsubscribe() override
    {
        if (isGrantDenied())
        {
            utils::Logger::GetInstance().LogError() << readableComponentId_ << " IAM grant denied.";
            return;
        }

        subscriber_.unsubscribe();
    }

    /** \brief getter of the event's SubscriptionState.*/
    ara::com::SubscriptionState GetSubscriptionState() const override
    {
        if (isGrantDenied())
        {
            utils::Logger::GetInstance().LogError() << readableComponentId_ << " IAM grant denied.";
            return ara::com::SubscriptionState::kNotSubscribed;
        }

        return getAraSubscriptionState(subscriber_.getSubscriptionState());
    }

    ara::core::Result<void> SetSubscriptionStateChangeHandler(ara::com::SubscriptionStateChangeHandler handler) override
    {
        // handler_ = handler;

        // std::function<void(SubscriberPublicState)> pipcHandler
        //     = std::bind(&EventSubscriberBase::pipcSubscriptionStateChangeHandler, this, std::placeholders::_1);
        // subscriber_.setSubscriptionStateChangeHandler(pipcHandler);
        // return ara::core::Result<void>::FromValue();

        static_cast<void>(handler);
        return ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable);
    }

    void UnsetSubscriptionStateChangeHandler() override
    {
        // subscriber_.setSubscriptionStateChangeHandler(nullptr);
        // handler_ = nullptr;
    }

    ara::core::Result<void> SetReceiveHandler(ara::com::EventReceiveHandler handler) override
    {
        if (isGrantDenied())
        {
            utils::Logger::GetInstance().LogError() << readableComponentId_ << " IAM grant denied.";
            return ara::core::Result<void>::FromError(ComErrc::kGrantEnforcementError);
        }

        receiveHandler_ = handler;
        subscriber_.registerEventReceivedCbk(
            EventReceivedCmd::template create<decltype(&Dispatcher::notify), &Dispatcher::notify>(dispatcher_));
        dispatcher_.start();
        return ara::core::Result<void>::FromValue();
    }

    ara::core::Result<void> UnsetReceiveHandler() override
    {
        if (isGrantDenied())
        {
            utils::Logger::GetInstance().LogError() << readableComponentId_ << " IAM grant denied.";
            return ara::core::Result<void>::FromError(ComErrc::kGrantEnforcementError);
        }

        subscriber_.registerEventReceivedCbk({});
        dispatcher_.stop();
        return ara::core::Result<void>::FromValue();
    }

    E2ESMState GetE2EStateMachineState() const override
    {
        return smState_;
    }

protected:
    static ara::com::SubscriptionState getAraSubscriptionState(SubscriberPublicState pipcSubscriptionState)
    {
        ara::com::SubscriptionState subscriptionState{ara::com::SubscriptionState::kSubscriptionPending};
        switch (pipcSubscriptionState)
        {
        case SubscriberPublicState::kSubscribed:
            subscriptionState = ara::com::SubscriptionState::kSubscribed;
            break;
        case SubscriberPublicState::kNotSubscribed:
            subscriptionState = ara::com::SubscriptionState::kNotSubscribed;
            break;
        case SubscriberPublicState::kSubscriptionPending:
        // HINT:
        // Default means value OOB, this is UB and could mean anything
        default:
            break;
        }
        return subscriptionState;
    }

    /** @brief Call registered receive handler, if a msg is received & a handler is registered. */
    void internalReceiveHandler()
    {
        if (!this->subscriber_.getAppLayer().getMailbox().empty())
        {
            if (receiveHandler_)
            {
                receiveHandler_();
            }
        }
    }

    /** @brief Get IAM grant status. */
    bool isGrantDenied() const override
    {
        return subscriber_.isGrantDenied();
    }

    /** @brief Pipc loan subscriber. */
    PipcSubscriber subscriber_;
    /** @brief Current state of the E2E State machine. */
    E2ESMState smState_;
    /** @brief Dispatcher to control the caller thread of the receiveHandler.*/
    Dispatcher dispatcher_;
    /** @brief registered receiveHandler function.*/
    std::function<void()> receiveHandler_;
    /** @brief Identifier for human-friendly printouts. */
    const binding::ReadableComponentIdentifier readableComponentId_;
};
} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_EVENT_SUBSCRIBER_BASE_HPP
