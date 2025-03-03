/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_EVENTSUBSCRIBERDELEGATE_HPP
#define COM_SOMEIP_EVENTSUBSCRIBERDELEGATE_HPP

#include "DelegateSecOCTypes.hpp"
#include "Runtime.hpp"
#include "ServiceDefinitionConfig.hpp"
#include "binding/SerializedSample.hpp"
#include "binding/SomeipHeaderGen.hpp"
#include "pipc/pub_sub/LoanSubscriber.hpp"
#include "pipc/sd/Runtime.hpp"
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
    using PipcSubscriber    = TPipcSubscriber;
    using SecOCAuthenticate = bosch::vrte::sec::secoc::SecOCAuthenticate;
    using EventReceivedCmd  = typename PipcSubscriber::EventReceivedCmd;

public:
    /**
     * @brief Construct a new Event Subscriber Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the event id.
     * @param eventCfg The event config obtained from the config reader.
     * @param runtime The some/ip runtime.
     */
    SubscriberDelegate(const PipcProviderId& baseProviderId,
                       const EventDefinition& eventCfg,
                       Runtime& runtime,
                       SecOCAuthenticate* secOCAuthenticate,
                       std::mutex& secOCMutex)
        : maxSampleSize_(eventCfg.serializationSize + binding::SerializedSample::GetHeaderSize()),
          pipcSubscriber_(PipcProviderId{baseProviderId, static_cast<uint16_t>(eventCfg.eventId | 0x8000U)},
                          pipc::sd::Runtime::GetInstance(),
                          maxSampleSize_),
          runtime_(runtime),
          serviceId_(baseProviderId->serviceId),
          majorVer_(baseProviderId->majorVersion),
          instanceId_(baseProviderId->instanceId),
          eventId_(eventCfg.eventId),
          signalBased_(eventCfg.isSignalBased),
          transportProtocol_(eventCfg.transportProtocol),
          maximumSegmentLength_(eventCfg.maximumSegmentLength),
          secOC_(eventCfg.secOcConfig.dataID, secOCMutex, secOCAuthenticate)
    {
        init();
    }

    /**
     * @brief Construct a new Event Subscriber Delegate object.
     *
     * @param baseProviderId The pipc provider id with everything set except the event id.
     * @param fieldCfg The field config obtained from the config reader.
     * @param runtime The some/ip runtime.
     */
    SubscriberDelegate(const PipcProviderId& baseProviderId,
                       const FieldDefinition& fieldCfg,
                       Runtime& runtime,
                       std::mutex& secOCMutex)
        : maxSampleSize_(fieldCfg.serializationSize + binding::SerializedSample::GetHeaderSize()),
          pipcSubscriber_(PipcProviderId{baseProviderId, static_cast<uint16_t>(fieldCfg.fieldNotifierId | 0x8000U)},
                          pipc::sd::Runtime::GetInstance(),
                          maxSampleSize_),
          runtime_(runtime),
          serviceId_(baseProviderId->serviceId),
          majorVer_(baseProviderId->majorVersion),
          instanceId_(baseProviderId->instanceId),
          eventId_(fieldCfg.fieldNotifierId),
          signalBased_(false),
          transportProtocol_(COMFlatBuffer::TransportLayerProtocolEnum_Udp),
          maximumSegmentLength_(1404),
          secOC_(0U, secOCMutex, nullptr)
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
     * @brief Initialize the object.
     */
    void init()
    {
        Logger::GetInstance().LogVerbose()
            << "EventSubscriberDelegate Init, serviceId_: " << serviceId_ << " instanceId_: " << instanceId_
            << " eventId_: " << eventId_ << " signalBased_: " << signalBased_;
        pipcSubscriber_.registerEventReceivedCbk(
            EventReceivedCmd::template Create<SubscriberDelegate, &SubscriberDelegate::onPipcEventReceive>(this));
        pipcSubscriber_.doRegistration();
        // TODO:
        // If the some/ip lib can give us hints whether there are subscribers on the network,
        // we can optimize to subscribing on demand
        pipcSubscriber_.subscribe();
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
        std::vector<uint8_t> authenticateData;

        if (secOC_.authenticate_)
        {
            std::lock_guard<std::mutex> lk(secOC_.mutex_);
            uint16_t authenticateSize = secOC_.authenticate_->SecOCGetAuthenticationLen(secOC_.dataId_);
            if (authenticateSize == 0U)
            {
                Logger::GetInstance().LogError() << "SIP EventSubscriberDelegate:SecOc authentication length error.";
                return;
            }

            const uint8_t* checkData = samplePtr->data();
            if ((transportProtocol_ == COMFlatBuffer::TransportLayerProtocolEnum_Udp)
                && ((samplePtr->size() - com::binding::SomeipHeaderGen::HEADER_SIZE + authenticateSize)
                    > ((maximumSegmentLength_ / 16UL) * 16UL))
                && (checkData[com::binding::SomeipHeaderGen::SESSION_ID_INDEX_H] == 0U)
                && (checkData[com::binding::SomeipHeaderGen::SESSION_ID_INDEX_L] == 0U))
            {
                Logger::GetInstance().LogError() << "SIP EventSubscriberDelegate:SecOc data length bigger than maximum "
                                                    "segment length and sessionId not set.";
                return;
            }

            authenticateData.resize(samplePtr->size() + authenticateSize);
            std::copy(samplePtr->data(), samplePtr->data() + samplePtr->size(), authenticateData.begin());

            auto verificationStatusResult = secOC_.authenticate_->SecOCAuthenticateMessage(authenticateData.data(),
                                                                                           static_cast<std::uint32_t>(
                                                                                               samplePtr->size()),
                                                                                           secOC_.dataId_);

            if (verificationStatusResult != ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess)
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
