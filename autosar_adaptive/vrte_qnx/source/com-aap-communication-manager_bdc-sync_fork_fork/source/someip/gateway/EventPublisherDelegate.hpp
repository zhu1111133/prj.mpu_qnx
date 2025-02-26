//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP
#define COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP

#include "DelegateSecOCTypes.hpp"
#include "Runtime.hpp"
#include "ServiceDefinitionConfig.hpp"
#include "Types.hpp"
#include "ara/com/secoc/impl_type_overridestatus.h"
#include "ara/com/secoc/impl_type_verificationstatuscontainer.h"
#include "ara/com/secoc/impl_type_verificationstatusresult.h"
#include "binding/SerializedSample.hpp"
#include "binding/SomeipHeaderGen.hpp"
#include "pipc/loan/ServerConfiguration.hpp"
#include "pipc/pub_sub/LoanPublisher.hpp"
#include "pipc/sd/Runtime.hpp"
#include "pipc/utils/Optional.hpp"
#include "secoc/SecOCVerify.hpp"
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
    using PipcPublisher               = TPipcPublisher;
    using PipcPublisherConfig         = pipc::loan::ServerConfiguration;
    using SecOCVerify                 = bosch::vrte::sec::secoc::SecOCVerify;
    using SecOCAuthenticatorCfg       = bosch::vrte::sec::secoc::SecOCAuthenticatorCfg;
    using SecOCCryptoCfg              = bosch::vrte::sec::secoc::SecOCCryptoCfg;
    using VerifyCfg                   = bosch::vrte::sec::secoc::VerifyCfg;
    using HasSubscribersCmd           = typename PipcPublisher::HasSubscribersCmd;
    using VerificationStatusContainer = ara::com::secoc::VerificationStatusContainer;
    using OverrideStatus              = ara::com::secoc::OverrideStatus;

public:
    /**
     * @brief Construct a new Publisher Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the event id.
     * @param eventCfg The event config obtained from the config reader.
     * @param runtime The some/ip runtime.
     */
    // clang-format off
    // RULECHECKER_comment(2, 4, check_max_parameters, "Constructor of the PublisherDelegate class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    PublisherDelegate(const PipcProviderId& baseProviderId,
                      const EventDefinition& eventCfg,
                      Runtime& runtime,
                      VerificationStatus& verificationStatusSkeleton)
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        : maxSampleSize_(eventCfg.serializationSize + binding::SerializedSample::GetHeaderSize()),
          // clang-format on
          pipcPublisher_(PipcProviderId{baseProviderId, static_cast<uint16_t>(eventCfg.eventId | 0x8000U)},
                         pipc::sd::Runtime::GetInstance(),
                         PipcPublisherConfig{maxSampleSize_, eventCfg.publisherSlots}),
          runtime_(runtime),
          serviceId_(baseProviderId->serviceId),
          instanceId_(baseProviderId->instanceId),
          eventId_(eventCfg.eventId),
          majorVer_(baseProviderId->majorVersion),
          signalBased_(eventCfg.isSignalBased),
          secOC_(eventCfg.secOcConfig.dataID, eventCfg.secOcConfig.freshnessValueId, verificationStatusSkeleton)
    {
        if (hasSecOC(eventCfg))
        {
            createSecOCVerify(eventCfg.secOcConfig);
        }
        init();
    }

    /**
     * @brief Construct a new Event Publisher Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the event id.
     * @param fieldCfg The field config obtained from the config reader.
     * @param runtime The some/ip runtime.
     */
    // clang-format off
    // RULECHECKER_comment(2, 4, check_max_parameters, "Constructor of the PublisherDelegate class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    PublisherDelegate(const PipcProviderId& baseProviderId,
                      const FieldDefinition& fieldCfg,
                      Runtime& runtime,
                      VerificationStatus& verificationStatusSkeleton)
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        : maxSampleSize_(fieldCfg.serializationSize + binding::SerializedSample::GetHeaderSize()),
          // clang-format on
          pipcPublisher_(PipcProviderId{baseProviderId, static_cast<uint16_t>(fieldCfg.fieldNotifierId | 0x8000U)},
                         pipc::sd::Runtime::GetInstance(),
                         PipcPublisherConfig{maxSampleSize_, fieldCfg.publisherSlots}),
          runtime_(runtime),
          serviceId_(baseProviderId->serviceId),
          instanceId_(baseProviderId->instanceId),
          eventId_(fieldCfg.fieldNotifierId),
          majorVer_(baseProviderId->majorVersion),
          signalBased_(false),
          secOC_(0U, 0U, verificationStatusSkeleton)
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
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk(secOC_.mutex_);
        // clang-format on
        secOC_.overrideStatus_             = overrideStatus;
        secOC_.numberOfMessagesToOverride_ = numberOfMessagesToOverride;
    }

private:
    /**
     * @brief Create event's SecOC Verify object.
     *
     * @param secOcConfig SecOC configuration
     */
    void createSecOCVerify(const ElementSecOcConfig& secOcConfig)
    {
        uint16_t dataId{secOcConfig.dataID};
        uint16_t authInfoTxLength{secOcConfig.authInfoTxLength};
        uint16_t freshnessValueId{secOcConfig.freshnessValueId};
        uint16_t freshnessValueLength{secOcConfig.freshnessValueLength};
        uint16_t freshnessValueTxLength{secOcConfig.freshnessValueTxLength};
        SecOCAuthenticatorCfg authCfg   = {dataId,
                                         authInfoTxLength,
                                         freshnessValueId,
                                         freshnessValueLength,
                                         freshnessValueTxLength};

        uint16_t authenticationBuildAttempts{secOcConfig.authenticationBuildAttempts};
        uint16_t verificationBuildAttempts{secOcConfig.verificationBuildAttempts};

        VerifyCfg verifyCfg = {authCfg, authenticationBuildAttempts, verificationBuildAttempts};

        secOC_.verify_ = std::make_unique<SecOCVerify>(verifyCfg,
                                                       secOcConfig.authAlgorithm,
                                                       secOcConfig.keySlotSpecifier);
    }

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
            [this](bool subscribed) -> void { onSomeIpSubscriptionStateChange(subscribed); },
            [this](const std::shared_ptr<ara::com::someip::message>& msg) -> void { onSomeIpEventReceive(msg); });

        if (!success)
        {
            Logger::GetInstance().LogError() << "SIP EventPublisherDelegate: Could not register at some/ip runtime.";
            return;
        }

        pipcPublisher_.registerHasSubscribersCbk(
            HasSubscribersCmd::template create<decltype(&PublisherDelegate::onPipcHasSubscribers),
                                               &PublisherDelegate::onPipcHasSubscribers>(*this));
        pipcPublisher_.doRegistration();

        // Make the publisher available so we know whether we have subscribers,
        // but don't acknowledge subscription requests until we are subscribed on the network.
        pipcPublisher_.stopOfferSubscription();
        auto resultStartOffer{pipcPublisher_.startOffer()};
        if (resultStartOffer != pipc::ReturnCode::kOk)
        {
            Logger::GetInstance().LogError()
                << "EventPublisherDelegate::init: Could not start offering the service. Error: "
                << ToString(resultStartOffer);
        }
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
        onPipcHasSubscribersTid_.store(pipc::utils::Optional<pid_t>(gettid()));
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
        auto onPipcHasSubscribersTid{onPipcHasSubscribersTid_.load()};
        bool synchronousCallback{(onPipcHasSubscribersTid.hasValue() && (*onPipcHasSubscribersTid == gettid()))};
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
     * @param msg The received some/ip message.
     *
     * @todo
     * Also handle SecOC differences or create another delegate class.
     */
    void onSomeIpEventReceive(const std::shared_ptr<ara::com::someip::message>& msg)
    {
        Logger::GetInstance().LogVerbose()
            << "EventPublisherDelegate::onSomeIpEventReceive [serviceId_: " << serviceId_
            << " instanceId_: " << instanceId_ << " eventId_: " << eventId_ << " majorVer_" << majorVer_ << "] START";

        auto samplePtr{pipcPublisher_.allocate()};
        if (EXPECT_UNLIKELY(!samplePtr))
        {
            Logger::GetInstance().LogError()
                << "SIP EventPublisherDelegate: Could not forward event, no more sample slots available.";
            return;
        }

        auto message{msg->get_message()};
        const uint32_t headerSize{(signalBased_) ? 8U : 16U};
        if (EXPECT_UNLIKELY(message.size() < headerSize))
        {
            Logger::GetInstance().LogError()
                << "SIP EventPublisherDelegate: Message size (" << message.size() << ") too small:";
            return;
        }
        const uint64_t payloadSize{message.size() - headerSize};
        size_t someIpHeaderOffset{signalBased_ ? 0UL : com::binding::SomeipHeaderGen::HEADER_SIZE};
        
        // rational for the rulecheckers below: if the maxSampleSize_ is less than 8, then the sample is not resized
        // (intended behavior).

        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
        if (EXPECT_UNLIKELY(!samplePtr->resize(payloadSize + someIpHeaderOffset,
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or below the min of size_t.
                                               maxSampleSize_ - binding::SerializedSample::GetHeaderSize())))
        // clang-format on
        {
            Logger::GetInstance().LogError()
                << "SIP EventPublisherDelegate: Received event is bigger than the max sample size.";
            return;
        }

        // rational for the rulechecker comment below (check_underlying_signedness_conversion): this warning is fixed
        // for numeric positive (unsigned) constants by postfixing them with an U. this is not the case here, however,
        // as the values are directly stored in unsigned_int and size_t variables. static_cast to their types does not
        // resolve the issue. the values are stored in variables for better readability of the code, and to keep the
        // informations clearly separated one of each other.

        // clang-format off
        // RULECHECKER_comment(1, 2, check_underlying_signedness_conversion, "first member is greater than the second member, both const unsigned, thus the subtraction will result in a positive value.", true)
        static_cast<void>(
            std::copy(message.begin() + headerSize - someIpHeaderOffset, message.end(), samplePtr->data()));
        // clang-format on

        if (secOC_.verify_ != nullptr)
        {
            // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] Do not need to use the variables defined by lock_guard.
            std::lock_guard<std::mutex> lk(secOC_.mutex_);
            if ((secOC_.overrideStatus_ == OverrideStatus::kSecOcOverrideDropUntilNotice)
                || ((secOC_.overrideStatus_ == OverrideStatus::kSecOcOverrideDropUntilLimit)
                    && (secOC_.numberOfMessagesToOverride_ > 0U)))
            {
                if (secOC_.numberOfMessagesToOverride_ > 0U)
                {
                    secOC_.numberOfMessagesToOverride_--;
                }
                Logger::GetInstance().LogInfo() << "SIP EventPublisherDelegate: Secoc dropping message!";

                // Send() already logs errors itself, so the return value is not considered here, as it would only
                // be logged again
                static_cast<void>(secOC_.verificationStatusSkeleton_.VerificationStatus.Send(
                    VerificationStatusContainer{secOC_.freshnessId_,
                                                VerificationStatusResult::kSecOcNoVerification,
                                                secOC_.dataId_}));
                return;
            }
            unsigned long sampleSize{payloadSize + someIpHeaderOffset};
            uint16_t verifySize{secOC_.verify_->SecOCGetAuthenticationLen()};
            if ((verifySize == 0U) || (verifySize > sampleSize))
            {
                Logger::GetInstance().LogError() << "SIP EventPublisherDelegate: SecOc verify length error.";
                return;
            }

            VerificationStatusResult verificationResult{VerificationStatusResult::kSecOcVerificationSuccess};

            if ((secOC_.overrideStatus_ == OverrideStatus::kSecOcOverrideSkipUntilNotice)
                || ((secOC_.overrideStatus_ == OverrideStatus::kSecOcOverrideSkipUntilLimit)
                    && (secOC_.numberOfMessagesToOverride_ > 0U)))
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
                VerificationStatusResult checkResult = translateSecocResult(
                    // clang-format off
                    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t
                    secOC_.verify_->SecOCVerifyMessage(samplePtr->data(), static_cast<uint32_t>(sampleSize)));
                // clang-format on
                if ((secOC_.overrideStatus_ == OverrideStatus::kSecOcOverridePassUntilNotice)
                    || ((secOC_.overrideStatus_ == OverrideStatus::kSecOcOverridePassUntilLimit)
                        && (secOC_.numberOfMessagesToOverride_ > 0U)))
                {
                    if (secOC_.numberOfMessagesToOverride_ > 0U)
                    {
                        secOC_.numberOfMessagesToOverride_--;
                    }
                    Logger::GetInstance().LogInfo() << "SIP EventPublisherDelegate: Secoc passing verification!";
                    verificationResult = checkResult != VerificationStatusResult::kSecOcVerificationSuccess
                                             ? VerificationStatusResult::kSecOcVerificationFailureOverwritten
                                             : checkResult;
                }
                else if (checkResult != VerificationStatusResult::kSecOcVerificationSuccess)
                {
                    Logger::GetInstance().LogError() << "SIP EventPublisherDelegate: SecOc verify error.";

                    // Send() already logs errors itself, so the return value is not considered here, as it would
                    // only be logged again
                    static_cast<void>(secOC_.verificationStatusSkeleton_.VerificationStatus.Send(
                        VerificationStatusContainer{secOC_.freshnessId_,
                                                    static_cast<VerificationStatusResult>(checkResult),
                                                    secOC_.dataId_}));
                    return;
                }
            }

            // Sizes have been checked earlier
            static_cast<void>(samplePtr->resize(sampleSize - verifySize));

            // Send() already logs errors itself, so the return value is not considered here, as it would only
            // be logged again
            static_cast<void>(secOC_.verificationStatusSkeleton_.VerificationStatus.Send(
                VerificationStatusContainer{secOC_.freshnessId_, verificationResult, secOC_.dataId_}));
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
    bool signalBased_;
    /**
     * @brief The current thread id of onPipcHasSubscribers, if it is running.
     *
     * @todo
     * This is a mitigation for the someip lib calling onSomeIpSubscriptionStateChange without
     * a well-defined execution context.
     * This does probably *not* ensure thread-safety in all cases, long-term we'll need a proper solution.
     */
    /*
    alignas(8) is needed because of issue on QNX. The QNX compiler is aligning this member to 4 instead of 8.
    This is a problem on ARM because a atomic store of 8 bytes at a unaligned address causes a SIGBUS crash.
    */
    alignas(8) std::atomic<pipc::utils::Optional<pid_t>> onPipcHasSubscribersTid_{};
    /** @brief Secoc configuration. */
    PublisherSecOC secOC_;
};
} // namespace internal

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
