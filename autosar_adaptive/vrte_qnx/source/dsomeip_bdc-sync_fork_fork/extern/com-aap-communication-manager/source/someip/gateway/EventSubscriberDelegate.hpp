//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SOMEIP_EVENTSUBSCRIBERDELEGATE_HPP
#define COM_SOMEIP_EVENTSUBSCRIBERDELEGATE_HPP

#include "DelegateSecOCTypes.hpp"
#include "Runtime.hpp"
#include "ServiceDefinitionConfig.hpp"
#include "binding/SerializedSample.hpp"
#include "binding/SomeipHeaderGen.hpp"
#include "pipc/Config.hpp"
#include "pipc/pub_sub/LoanSubscriber.hpp"
#include "pipc/pub_sub/LoanSubscriberConfiguration.hpp"
#include "pipc/sd/Runtime.hpp"
#include "secoc/SecOCAuthenticate.hpp"
#include "someip/logger/someip_log.hpp"

#include <memory>

namespace com
{
namespace someip
{
namespace internal
{
using Logger = com::someip::Logger;

/**
 * @brief The subscriber delegate implementation.
 *
 * The subscriber delegate acts as an event subscriber on the local machine
 * and as an event publisher on the network. By default the Pub/Sub LoanPublisher is injected.
 */
template<typename TPipcSubscriber = pipc::pub_sub::LoanSubscriber<const binding::SerializedSample>>
class SubscriberDelegate
{
protected:
    using PipcSubscriber        = TPipcSubscriber;
    using PipcSubscriberConfig  = pipc::pub_sub::LoanSubscriberConfiguration;
    using SecOCAuthenticate     = bosch::vrte::sec::secoc::SecOCAuthenticate;
    using SecOCAuthenticatorCfg = bosch::vrte::sec::secoc::SecOCAuthenticatorCfg;
    using SecOCCryptoCfg        = bosch::vrte::sec::secoc::SecOCCryptoCfg;
    using AuthCfg               = bosch::vrte::sec::secoc::AuthCfg;
    using EventReceivedCmd      = typename PipcSubscriber::EventReceivedCmd;

public:
    /**
     * @brief Construct a new Event Subscriber Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the event id.
     * @param eventCfg The event config obtained from the config reader.
     * @param runtime The some/ip runtime.
     */
    SubscriberDelegate(const PipcProviderId& baseProviderId, const EventDefinition& eventCfg, Runtime& runtime)
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        : maxSampleSize_(eventCfg.serializationSize + binding::SerializedSample::GetHeaderSize()),
          // clang-format on
          pipcSubscriber_(PipcProviderId{baseProviderId, static_cast<uint16_t>(eventCfg.eventId | 0x8000U)},
                          pipc::sd::Runtime::GetInstance(),
                          PipcSubscriberConfig{maxSampleSize_, eventCfg.publisherSlots, eventCfg.subscriberSlots}),
          runtime_(runtime),
          serviceId_(baseProviderId->serviceId),
          majorVer_(baseProviderId->majorVersion),
          instanceId_(baseProviderId->instanceId),
          eventId_(eventCfg.eventId),
          signalBased_(eventCfg.isSignalBased),
          transportProtocol_(eventCfg.transportProtocol),
          maximumSegmentLength_(eventCfg.maximumSegmentLength),
          secOC_(eventCfg.secOcConfig.dataID)
    {
        if (hasSecOC(eventCfg))
        {
            createSecOCAuthenticate(eventCfg.secOcConfig);
        }
        init();
    }

    /**
     * @brief Construct a new Event Subscriber Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the event id.
     * @param fieldCfg The field config obtained from the config reader.
     * @param runtime The some/ip runtime.
     */
    SubscriberDelegate(const PipcProviderId& baseProviderId, const FieldDefinition& fieldCfg, Runtime& runtime)
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        : maxSampleSize_(fieldCfg.serializationSize + binding::SerializedSample::GetHeaderSize()),
          // clang-format on
          pipcSubscriber_(PipcProviderId{baseProviderId, static_cast<uint16_t>(fieldCfg.fieldNotifierId | 0x8000U)},
                          pipc::sd::Runtime::GetInstance(),
                          PipcSubscriberConfig{maxSampleSize_, fieldCfg.publisherSlots, fieldCfg.subscriberSlots}),
          runtime_(runtime),
          serviceId_(baseProviderId->serviceId),
          majorVer_(baseProviderId->majorVersion),
          instanceId_(baseProviderId->instanceId),
          eventId_(fieldCfg.fieldNotifierId),
          signalBased_(false),
          transportProtocol_(COMFlatBuffer::TransportLayerProtocolEnum::Udp),
          maximumSegmentLength_(1404),
          secOC_(0U)
    {
        init();
    }

    /**
     * @brief Deinitialize the object.
     *
     * @remark
     * Is called during proxy delegate destruction to trigger thread synchronization
     * and prevent double deinit.
     */
    void deinit()
    {
        Logger::GetInstance().LogVerbose()
            << "EventSubscriberDelegate Deinit, serviceId_: " << serviceId_ << " instanceId_: " << instanceId_
            << " eventId_: " << eventId_ << " signalBased_: " << signalBased_;
        pipcSubscriber_.doUnregistration();
    }

private:
    /**
     * @brief Create event's SecOC Authenticate object.
     *
     * @param secOcConfig SecOC configuration
     */
    void createSecOCAuthenticate(const ElementSecOcConfig& secOcConfig)
    {
        uint16_t dataId{secOcConfig.dataID};
        uint16_t authInfoTxLength{secOcConfig.authInfoTxLength};
        uint16_t freshnessValueId{secOcConfig.freshnessValueId};
        uint16_t freshnessValueLength{secOcConfig.freshnessValueLength};
        uint16_t freshnessValueTxLength{secOcConfig.freshnessValueTxLength};
        SecOCAuthenticatorCfg authenticatorCfg = {dataId,
                                                  authInfoTxLength,
                                                  freshnessValueId,
                                                  freshnessValueLength,
                                                  freshnessValueTxLength};

        uint16_t verificationBuildAttempts{secOcConfig.verificationBuildAttempts};

        AuthCfg authCfg = {authenticatorCfg, verificationBuildAttempts};

        secOC_.authenticate_ = std::make_unique<SecOCAuthenticate>(authCfg,
                                                                   secOcConfig.authAlgorithm,
                                                                   secOcConfig.keySlotSpecifier);
    }

    /**
     * @brief Initialize the object.
     */
    void init()
    {
        Logger::GetInstance().LogVerbose()
            << "EventSubscriberDelegate Init, serviceId_: " << serviceId_ << " instanceId_: " << instanceId_
            << " eventId_: " << eventId_ << " signalBased_: " << signalBased_;
        pipcSubscriber_.registerEventReceivedCbk(
            EventReceivedCmd::template create<decltype(&SubscriberDelegate::onPipcEventReceive),
                                              &SubscriberDelegate::onPipcEventReceive>(*this));
        pipcSubscriber_.doRegistration();
        // TODO:
        // If the some/ip lib can give us hints whether there are subscribers on the network,
        // we can optimize to subscribing on demand
        pipcSubscriber_.subscribe(pipc::PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS);
    }

    /**
     * @brief Callback for receiving an event on the local machine.
     */
    void onPipcEventReceive()
    {
        Logger::GetInstance().LogVerbose() << "EventSubscriberDelegate onPipcEventReceive, serviceId_: " << serviceId_
                                           << " instanceId_: " << instanceId_ << " eventId_: " << eventId_;

        typename PipcSubscriber::SamplePtr samplePtr;
        // The receive handler is only called upon successful push to the mailbox
        static_cast<void>(pipcSubscriber_.tryReceive(samplePtr, pipc::utils::NoLock{}));
        utils::const_array_ref<uint8_t> data;
        // clang-format off
        // coverity[autosar_cpp14_m3_4_1_violation] Moving this declaration to the inner scope will lead to failure of BT_SecOC
        std::vector<uint8_t> authenticateData;
        // clang-format on

        if (secOC_.authenticate_ != nullptr)
        {
            uint16_t authenticateSize{secOC_.authenticate_->SecOCGetAuthenticationLen()};
            if (authenticateSize == 0U)
            {
                Logger::GetInstance().LogError() << "SIP EventSubscriberDelegate:SecOc authentication length error.";
                return;
            }

            // rational for the rulechecker below: if there would be the case that the value is under the min value of
            // size_t, it would mean that the sample size added with authentication size is smaller than 8, which could
            // not happen
            
            const uint8_t* checkData = samplePtr->data();
            if ((checkData == nullptr)
                || ((transportProtocol_ == COMFlatBuffer::TransportLayerProtocolEnum::Udp)
                    // clang-format off
                    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of size_t. 
                    && ((samplePtr->size() - com::binding::SomeipHeaderGen::HEADER_SIZE + authenticateSize)
                    // clang-format on    
                        > ((maximumSegmentLength_ / 16UL) * 16UL))
                    // clang-format off
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    && (checkData[com::binding::SomeipHeaderGen::SESSION_ID_INDEX_H] == 0U)
                    // clang-format on
                    // clang-format off
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    && (checkData[com::binding::SomeipHeaderGen::SESSION_ID_INDEX_L] == 0U)))
                    // clang-format on
            {
                Logger::GetInstance().LogError() << "SIP EventSubscriberDelegate:SecOc data length bigger than maximum "
                                                    "segment length and sessionId not set.";
                return;
            }
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
            authenticateData.resize(samplePtr->size() + authenticateSize);
            // clang-format on
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here in order to facilitate the usage of std::copy, which manages the source and the destination memory areas.
            static_cast<void>(std::copy(checkData, checkData + samplePtr->size(), authenticateData.begin()));
            // clang-format on

            VerificationStatusResult verificationStatusResult = translateSecocResult(
                secOC_.authenticate_->SecOCAuthenticateMessage(
                    authenticateData.data(),
                    // clang-format off
                // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
                                                               static_cast<std::uint32_t>(samplePtr->size())));
            // clang-format on

            if (verificationStatusResult != VerificationStatusResult::kSecOcVerificationSuccess)
            {
                Logger::GetInstance().LogError() << "SIP EventSubscriberDelegate:SecOc authentication message error.";
                return;
            }
            utils::const_array_ref<uint8_t> sampleData(authenticateData.data(), authenticateData.size());
            data = sampleData;
        }
        else
        {
            utils::const_array_ref<uint8_t> sampleData{samplePtr->data(), samplePtr->size()};
            data = sampleData;
        }

        if (!signalBased_)
        {
            runtime_.sendEvent(serviceId_, majorVer_, instanceId_, eventId_, data);
        }
        else
        {
            runtime_.sendS2SEvent(serviceId_, majorVer_, instanceId_, eventId_, data);
        }
    }

    /** @brief The max. sample size configured for the event. */
    size_t maxSampleSize_;
    /** @brief The pipc event subscriber. */
    PipcSubscriber pipcSubscriber_;
    /** @brief The some/ip runtime. */
    Runtime& runtime_;
    /** @brief The some/ip service id. */
    ServiceId serviceId_;
    /** @brief The some/ip major version. */
    MajorVersion majorVer_;
    /** @brief The some/ip instance id. */
    InstanceId instanceId_;
    /** @brief The some/ip event id. */
    EventId eventId_;
    /** @brief Info whether the event is an S2S event. */
    bool signalBased_;
    /** @brief The transport protocol of the event. */
    COMFlatBuffer::TransportLayerProtocolEnum transportProtocol_;
    /** @brief The length in bytes of the SomeIP segment. */
    uint32_t maximumSegmentLength_;
    /** @brief Secoc configuration. */
    SubscriberSecOC secOC_;
};
} // namespace internal

/**
 * @brief Event subscriber delegate implementation.
 *
 * The event subscriber delegate acts as an event subscriber on the local machine
 * and as an event publisher on the network.
 */
using EventSubscriberDelegate
    = internal::SubscriberDelegate<pipc::pub_sub::LoanSubscriber<const binding::SerializedSample>>;

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_EVENTSUBSCRIBERDELEGATE_HPP
