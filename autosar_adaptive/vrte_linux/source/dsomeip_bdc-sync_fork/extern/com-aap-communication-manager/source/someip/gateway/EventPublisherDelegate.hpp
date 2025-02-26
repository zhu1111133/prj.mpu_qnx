/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP
#define COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP

#include "DelegateSecOCTypes.hpp"
#include "Runtime.hpp"
#include "ServiceDefinitionConfig.hpp"
#include "binding/SerializedSample.hpp"
#include "binding/SomeipHeaderGen.hpp"
#include "impl_type_verificationstatuscontainer.h"
#include "impl_type_verificationstatusresult.h"
#include "pipc/pub_sub/LoanPublisher.hpp"
#include "pipc/sd/Runtime.hpp"
#include "pipc/utils/TrivialOptional.hpp"
#include "someip/logger/someip_log.hpp"

namespace com
{
namespace someip
{
namespace internal
{
using Logger = com::someip::Logger;

/**
 * @brief Publisher delegate implementation.
 *
 * The publisher delegate acts as an event publisher on the local machine
 * and as an event subscriber on the network. By default, the Pub/Sub LoanPublisher is inserted as layer.
 */
template<typename TPipcPublisher = pipc::pub_sub::LoanPublisher<binding::SerializedSample>>
class PublisherDelegate
{
protected:
    using PipcPublisher     = TPipcPublisher;
    using SecOCVerify       = bosch::vrte::sec::secoc::SecOCVerify;
    using HasSubscribersCmd = typename PipcPublisher::HasSubscribersCmd;

public:
    /**
     * @brief Construct a new Publisher Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the event id.
     * @param eventCfg The event config obtained from the config reader.
     * @param runtime The some/ip runtime.
     */
    PublisherDelegate(const PipcProviderId& baseProviderId,
                           const EventDefinition& eventCfg,
                           Runtime& runtime,
                           SecOCVerify* secOCVerify,
                           std::mutex& secOCMutex,
                           VerificationStatus& verificationStatusSkeleton)
        : maxSampleSize_(eventCfg.serializationSize + binding::SerializedSample::GetHeaderSize()),
          pipcPublisher_(PipcProviderId{baseProviderId, static_cast<uint16_t>(eventCfg.eventId | 0x8000U)},
                         pipc::sd::Runtime::GetInstance(),
                         maxSampleSize_),
          runtime_(runtime),
          serviceId_(baseProviderId->serviceId),
          instanceId_(baseProviderId->instanceId),
          eventId_(eventCfg.eventId),
          majorVer_(baseProviderId->majorVersion),
          signalBased_(eventCfg.isSignalBased),
          secOC_(eventCfg.secOcConfig.dataID,
                 eventCfg.secOcConfig.freshnessValueId,
                 secOCMutex,
                 secOCVerify,
                 verificationStatusSkeleton)
    {
        init();
    }

    /**
     * @brief Construct a new Event Publisher Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the event id.
     * @param fieldCfg The field config obtained from the config reader.
     * @param runtime The some/ip runtime.
     */
    PublisherDelegate(const PipcProviderId& baseProviderId,
                           const FieldDefinition& fieldCfg,
                           Runtime& runtime,
                           std::mutex& secOCMutex,
                           VerificationStatus& verificationStatusSkeleton)
        : maxSampleSize_(fieldCfg.serializationSize + binding::SerializedSample::GetHeaderSize()),
          pipcPublisher_(PipcProviderId{baseProviderId, static_cast<uint16_t>(fieldCfg.fieldNotifierId | 0x8000U)},
                         pipc::sd::Runtime::GetInstance(),
                         maxSampleSize_),
          runtime_(runtime),
          serviceId_(baseProviderId->serviceId),
          instanceId_(baseProviderId->instanceId),
          eventId_(fieldCfg.fieldNotifierId),
          majorVer_(baseProviderId->majorVersion),
          secOC_(0U, 0U, secOCMutex, nullptr, verificationStatusSkeleton)
    {
        init();
    }

    /**
     * @brief Deinitialize the object.
     *
     * @remark
     * Is called during skeleton delegate destruction to trigger thread synchronization
     * and prevent double deinit.
     */
    void deinit()
    {
        Logger::GetInstance().LogVerbose()
            << "EventPublisherDelegate Deinit, serviceId_: " << serviceId_ << " instanceId_: " << instanceId_
            << " eventId_: " << eventId_ << " majorVer_: " << majorVer_;
        runtime_.unregisterEventSubscriber(serviceId_, majorVer_, instanceId_, eventId_);
        pipcPublisher_.doUnregistration();
    }

    /**
     * @brief Get the secoc DataId.
     *
     */
    uint16_t getDataID() const
    {
        return secOC_.dataId_;
    }

    /**
     * @brief Get the secoc freshnessId.
     *
     */
    uint16_t getFreshnessID() const
    {
        return secOC_.freshnessId_;
    }

    /**
     * @brief Set the secoc overwite status.
     *
     */
    void overrideStatus(OverrideStatus overrideStatus, uint8_t numberOfMessagesToOverride)
    {
        std::lock_guard<std::mutex> lk(secOC_.mutex_);
        secOC_.overrideStatus_             = overrideStatus;
        secOC_.numberOfMessagesToOverride_ = numberOfMessagesToOverride;
    }

private:
    /**
     * @brief Initialize the object.
     */
    void init()
    {
        Logger::GetInstance().LogVerbose()
            << "EventPublisherDelegate Init, serviceId_: " << serviceId_ << " instanceId_: " << instanceId_
            << " eventId_: " << eventId_ << " majorVer_: " << majorVer_ << " signalBased_: " << signalBased_;
        bool success = runtime_.registerEventSubscriber(
            serviceId_,
            majorVer_,
            instanceId_,
            eventId_,
            std::bind(&PublisherDelegate::onSomeIpSubscriptionStateChange, this, std::placeholders::_1),
            std::bind(&PublisherDelegate::onSomeIpEventReceive, this, std::placeholders::_1));

        if (!success)
        {
            Logger::GetInstance().LogError() << "SIP EventPublisherDelegate: Could not register at some/ip runtime.";
            return;
        }

        pipcPublisher_.registerHasSubscribersCbk(
            HasSubscribersCmd::template Create<PublisherDelegate, &PublisherDelegate::onPipcHasSubscribers>(this));
        pipcPublisher_.doRegistration();

        // Make the publisher available so we know whether we have subscribers,
        // but don't acknowledge subscription requests until we are subscribed on the network.
        pipcPublisher_.stopOfferSubscription();
        pipcPublisher_.startOffer();
    }

    /**
     * @brief Callback for subscriber info changes.
     *
     * This callback gets invoked whenever the no. of subscribers on the local machine
     * changes from none to some or vice versa.
     *
     * @param hasSubscribers Info whether the publisher has subscribers or not.
     */
    void onPipcHasSubscribers(bool hasSubscribers)
    {
        onPipcHasSubscribersTid_.store(gettid());
        Logger::GetInstance().LogVerbose() << "EventPublisherDelegate::onPipcHasSubscribers [serviceId_: " << serviceId_
                                           << " instanceId_: " << instanceId_ << " eventId_: " << eventId_
                                           << " majorVer_: " << majorVer_ << "] START : " << hasSubscribers;
        if (hasSubscribers)
        {
            runtime_.subscribe(serviceId_, majorVer_, instanceId_, eventId_);
        }
        else
        {
            runtime_.unsubscribe(serviceId_, majorVer_, instanceId_, eventId_);
        }
        Logger::GetInstance().LogVerbose()
            << "EventPublisherDelegate::onPipcHasSubscribers [serviceId_: " << serviceId_
            << " instanceId_: " << instanceId_ << " eventId_: " << eventId_ << " majorVer_: " << majorVer_ << "] END";
        onPipcHasSubscribersTid_.store({});
    }

    /**
     * @brief Callback for some/ip subscription state changes.
     *
     * @param subscribed Info whether the network-side subscriber is subscribed.
     */
    void onSomeIpSubscriptionStateChange(bool subscribed)
    {
        Logger::GetInstance().LogVerbose()
            << "EventPublisherDelegate::onSomeIpSubscriptionStateChange [serviceId_: " << serviceId_
            << " instanceId_: " << instanceId_ << " eventId_: " << eventId_ << " majorVer_" << majorVer_
            << "] START : " << subscribed;

        // TODO: Workaround for synchronous callbacks
        auto onPipcHasSubscribersTid = onPipcHasSubscribersTid_.load();
        bool synchronousCallback     = (onPipcHasSubscribersTid.hasValue() && (*onPipcHasSubscribersTid == gettid()));
        // Redundant calls to start-/stopOfferSubscription are handled gracefully by PIPC.
        if (subscribed)
        {
            if (!synchronousCallback)
            {
                pipcPublisher_.startOfferSubscription();
            }
            else
            {
                pipcPublisher_.startOfferSubscription(pipc::utils::NoLock{});
            }
        }
        else
        {
            if (!synchronousCallback)
            {
                pipcPublisher_.stopOfferSubscription();
            }
            else
            {
                pipcPublisher_.stopOfferSubscription(pipc::utils::NoLock{});
            }
        }
        Logger::GetInstance().LogVerbose()
            << "EventPublisherDelegate::onSomeIpSubscriptionStateChange [serviceId_: " << serviceId_
            << " instanceId_: " << instanceId_ << " eventId_: " << eventId_ << " majorVer_" << majorVer_ << "] END";
    }

    /**
     * @brief Callback for receiving an event message from the network.
     *
     * @param message The received some/ip message.
     *
     * @todo
     * Also handle SecOC differences or create another delegate class.
     */
    void onSomeIpEventReceive(const std::shared_ptr<ara::com::someip::message>& message)
    {
        Logger::GetInstance().LogVerbose()
            << "EventPublisherDelegate::onSomeIpEventReceive [serviceId_: " << serviceId_
            << " instanceId_: " << instanceId_ << " eventId_: " << eventId_ << " majorVer_" << majorVer_ << "] START";

        auto samplePtr = pipcPublisher_.allocate();
        if (EXPECT_UNLIKELY(!samplePtr))
        {
            Logger::GetInstance().LogError()
                << "SIP EventPublisherDelegate: Could not forward event, no more sample slots available.";
            return;
        }

        auto payload              = message->get_payload();
        size_t someIpHeaderOffset = signalBased_ ? 0UL : com::binding::SomeipHeaderGen::HEADER_SIZE;
        if (EXPECT_UNLIKELY(!samplePtr->resize(payload.size() + someIpHeaderOffset,
                                               maxSampleSize_ - binding::SerializedSample::GetHeaderSize())))
        {
            Logger::GetInstance().LogError()
                << "SIP EventPublisherDelegate: Received event is bigger than the max sample size.";
            return;
        }

        if (!signalBased_)
        {
            uint16_t clientId  = message->get_client_id();
            uint16_t sessionId = message->get_session_id();
            uint8_t* dst       = samplePtr->data();

            dst[com::binding::SomeipHeaderGen::CLIENT_ID_INDEX_H]  = static_cast<uint8_t>(clientId >> 8);
            dst[com::binding::SomeipHeaderGen::CLIENT_ID_INDEX_L]  = static_cast<uint8_t>(clientId & 0xFFU);
            dst[com::binding::SomeipHeaderGen::SESSION_ID_INDEX_H] = static_cast<uint8_t>(sessionId >> 8);
            dst[com::binding::SomeipHeaderGen::SESSION_ID_INDEX_L] = static_cast<uint8_t>(sessionId & 0xFFU);
            dst[com::binding::SomeipHeaderGen::PROTOCOL_INDEX]  = static_cast<uint8_t>(message->get_protocol_version());
            dst[com::binding::SomeipHeaderGen::INTERFACE_INDEX] = static_cast<uint8_t>(message->get_interface_version());
            dst[com::binding::SomeipHeaderGen::MESSAGE_TYPE_INDEX] = static_cast<uint8_t>(message->get_message_type());
            dst[com::binding::SomeipHeaderGen::RETURN_CODE_INDEX]  = static_cast<uint8_t>(message->get_return_code());
        }

        std::copy(payload.begin(), payload.end(), samplePtr->data() + someIpHeaderOffset);

        if (secOC_.verify_)
        {
            std::lock_guard<std::mutex> lk(secOC_.mutex_);
            if ((secOC_.overrideStatus_ == OverrideStatus::kSecOcOverrideDropUntilNotice)
                || (secOC_.overrideStatus_ == OverrideStatus::kSecOcOverrideDropUntilLimit
                    && secOC_.numberOfMessagesToOverride_ > 0U))
            {
                if (secOC_.numberOfMessagesToOverride_ > 0U)
                {
                    secOC_.numberOfMessagesToOverride_--;
                }
                Logger::GetInstance().LogInfo() << "SIP EventPublisherDelegate: Secoc dropping message!";
                secOC_.verificationStatusSkeleton_.VerificationStatus.Send(
                    VerificationStatusContainer{secOC_.freshnessId_,
                                                VerificationStatusResult::kSecOcNoVerification,
                                                secOC_.dataId_});
                return;
            }
            auto sampleSize     = payload.size() + someIpHeaderOffset;
            uint16_t verifySize = secOC_.verify_->SecOCGetAuthenticationLen(secOC_.dataId_);
            if (verifySize == 0U || verifySize > sampleSize)
            {
                Logger::GetInstance().LogError() << "SIP EventPublisherDelegate: SecOc verify length error.";
                return;
            }

            VerificationStatusResult verificationResult = VerificationStatusResult::kSecOcVerificationSuccess;

            if (secOC_.overrideStatus_ == OverrideStatus::kSecOcOverrideSkipUntilNotice
                || (secOC_.overrideStatus_ == OverrideStatus::kSecOcOverrideSkipUntilLimit
                    && secOC_.numberOfMessagesToOverride_ > 0U))
            {
                if (secOC_.numberOfMessagesToOverride_ > 0U)
                {
                    secOC_.numberOfMessagesToOverride_--;
                }
                Logger::GetInstance().LogInfo() << "SIP EventPublisherDelegate: Secoc skipping verification!";
                verificationResult = VerificationStatusResult::kSecOcNoVerification;
            }
            else
            {
                auto checkResult = secOC_.verify_->SecOCVerifyMessage(secOC_.dataId_,
                                                                      samplePtr->data(),
                                                                      static_cast<uint32_t>(sampleSize));

                if ((secOC_.overrideStatus_ == OverrideStatus::kSecOcOverridePassUntilNotice)
                    || (secOC_.overrideStatus_ == OverrideStatus::kSecOcOverridePassUntilLimit
                        && secOC_.numberOfMessagesToOverride_ > 0U))
                {
                    if (secOC_.numberOfMessagesToOverride_ > 0U)
                    {
                        secOC_.numberOfMessagesToOverride_--;
                    }
                    Logger::GetInstance().LogInfo() << "SIP EventPublisherDelegate: Secoc passing verification!";
                    verificationResult = checkResult
                                                 != ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess
                                             ? VerificationStatusResult::kSecOcVerificationFailureOverwritten
                                             : static_cast<VerificationStatusResult>(checkResult);
                }
                else if (checkResult != ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess)
                {
                    Logger::GetInstance().LogError() << "SIP EventPublisherDelegate: SecOc verify error.";
                    secOC_.verificationStatusSkeleton_.VerificationStatus.Send(
                        VerificationStatusContainer{secOC_.freshnessId_,
                                                    static_cast<VerificationStatusResult>(checkResult),
                                                    secOC_.dataId_});
                    return;
                }
            }
            samplePtr->resize(sampleSize - verifySize);

            secOC_.verificationStatusSkeleton_.VerificationStatus.Send(
                VerificationStatusContainer{secOC_.freshnessId_, verificationResult, secOC_.dataId_});
        }

        pipcPublisher_.send(std::move(samplePtr));
        Logger::GetInstance().LogVerbose()
            << "EventPublisherDelegate::onSomeIpEventReceive [serviceId_: " << serviceId_
            << " instanceId_: " << instanceId_ << " eventId_: " << eventId_ << " majorVer_" << majorVer_ << "] END";
    }

    /** @brief The max. sample size configured for the event. */
    size_t maxSampleSize_;
    /** @brief The pipc event publisher. */
    PipcPublisher pipcPublisher_;
    /** @brief The some/ip runtime. */
    Runtime& runtime_;
    /** @brief The some/ip service id. */
    ServiceId serviceId_;
    /** @brief The some/ip instance id. */
    InstanceId instanceId_;
    /** @brief The some/ip event id. */
    EventId eventId_;
    /** @brief The some/ip major version. */
    MajorVersion majorVer_;
    /** @brief Info whether the event is an S2S event. */
    bool signalBased_{false};
    /**
     * @brief The current thread id of onPipcHasSubscribers, if it is running.
     *
     * @todo
     * This is a mitigation for the someip lib calling onSomeIpSubscriptionStateChange without
     * a well-defined execution context.
     * This does probably *not* ensure thread-safety in all cases, long-term we'll need a proper solution.
     */
    std::atomic<pipc::utils::TrivialOptional<pid_t>> onPipcHasSubscribersTid_;
    /** @brief Secoc configuration. */
    PublisherSecOC secOC_;
};
}

/**
 * @brief Event publisher delegate implementation.
 *
 * The Event publisher delegate acts as an Event publisher on the local machine
 * and as an Event subscriber on the network.
 */
using EventPublisherDelegate = internal::PublisherDelegate<pipc::pub_sub::LoanPublisher<binding::SerializedSample>>;
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP
