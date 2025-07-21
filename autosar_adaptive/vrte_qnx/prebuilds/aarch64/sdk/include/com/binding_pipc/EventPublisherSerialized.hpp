//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// Copyright © 2020-2025, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_HPP
#define COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_HPP

#include "binding_pipc/EventPublisherSerializedBase.hpp"
#include "e2e/IE2EProtector.hpp"
#include "serializer/ISerializer.hpp"
#include "utils/ComErrcConverter.hpp"

namespace com
{
namespace binding_pipc
{
/** @brief Class for publishing and sending serialized events on Pipc.
 * Sends events over underlying transport (pipc) to any subscribed receiver.
 *  This is, e.g. a gateway which puts it on the network.
 *  Allows configuration of E2E protection
 *  Allows configuration of serialization
 *
 *  @note: Even though Allocate() may succeed, Send(SampleAllocateePtr) may still fail
 *  with kSampleAllocationFailure. One scenario to reproduce this is if we use Allocate() first,
 *  then use a couple of Send(SampleType), then use Send(SampleAllocateePtr). The last Send(SampleAllocateePtr)
 *  will fail if the PIPC Loan Publisher has no more free samples available.
 */
template<size_t TMaxSampleSize,
         typename SampleType,
         typename Publisher = pipc::pub_sub::LoanPublisher<binding::SerializedSample>>
class EventPublisherSerialized : public EventPublisherSerializedBase<TMaxSampleSize, SampleType, Publisher>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using ComErrc        = ara::com::ComErrc;
    using EventCfgSomeIp = com::config::someip::Event;
    using IE2EProtector  = e2e::IE2EProtector;
    using ISerializer    = com::serializer::ISerializer<SampleType>;
    using Logger         = com::utils::Logger;
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;
    using BaseClass = EventPublisherSerializedBase<TMaxSampleSize, SampleType, Publisher>;

    /** \brief Constructor for Implicit and IPC deployment */
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Parameters 'context' and 'eventCfg' are needed by constructor of base class.
    // - Parameters 'serializer' and 'protector' are not meant to be changed, so removing them from constructor
    //   parameter list and adding a setter is not a viable option.
    // RULECHECKER_comment(2, 5, check_max_parameters, "Parameters needed at instantiation time. See rationale.", true)
    template<typename EventCfgT, typename = com::config::EnableIfIpcEvent<EventCfgT>>
    EventPublisherSerialized(const config::DeploymentContext& context,
                             const EventCfgT& eventCfg,
                             UniquePtr<ISerializer>&& serializer,
                             UniquePtr<IE2EProtector>&& protector)
        : BaseClass(context, eventCfg), serializer_(std::move(serializer)), protector_(std::move(protector))
    {
    }

    /** \brief Constructor for a "SOME/IP" deployment */
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Parameters 'context' and 'eventCfg' are needed by constructor of base class.
    // - Parameters 'serializer' and 'protector' are not meant to be changed, so removing them from constructor
    //   parameter list and adding a setter is not a viable option.
    // RULECHECKER_comment(1, 11, check_max_parameters, "Parameters needed at instantiation time. See rationale.", true)
    EventPublisherSerialized(const config::DeploymentContext& context,
                             const EventCfgSomeIp& eventCfg,
                             UniquePtr<ISerializer>&& serializer,
                             UniquePtr<IE2EProtector>&& protector)
        : BaseClass(context, eventCfg),
          ctxSomeIp_(com::binding::SomeipEventContext{context.majorVer,
                                                      eventCfg.sessionHandling(),
                                                      eventCfg.transportProtocol(),
                                                      eventCfg.segmentLength()}),
          serializer_(std::move(serializer)),
          protector_(std::move(protector))
    {
        protector_->setOffset(binding::SomeipHeaderGen::HEADER_SIZE);
    }

    /**
     * @brief sends Event's data.
     * calculate the sample's size after serialization with the needed headers
     * allocates storage for the sample. Serialize the sample and protect() it (if an e2e profile is configured)
     * send the sample if no error occurred in any of the previous steps
     *
     * @param data the data to be sent by the publisher
     * @return relevant ComErrc or returns void Result to represent successful Send
     */
    // RULECHECKER_comment(1, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true)
    ara::core::Result<void> Send(const SampleType& data) override
    {
        // Calculate sizes
        uint32_t sampleSize{serializer_->computeSerializedSize(&data)};
        size_t E2EHeaderLength{protector_->getE2EHeaderLength()};

        if ((E2EHeaderLength > std::numeric_limits<uint32_t>::max())
            || (static_cast<uint32_t>(E2EHeaderLength) > (std::numeric_limits<uint32_t>::max() - sampleSize)))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " the value of E2EHeaderLength(" << E2EHeaderLength << ") is invalid";
            return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
        }
        uint32_t sampleSerializeStart{static_cast<uint32_t>(E2EHeaderLength)};
        uint32_t totalSize{sampleSize + sampleSerializeStart}; // in Bytes

        if (ctxSomeIp_)
        {
            if (sampleSerializeStart > (std::numeric_limits<uint32_t>::max() - binding::SomeipHeaderGen::HEADER_SIZE))
            {
                Logger::GetInstance().LogError() << this->readableComponentId_ << " the value of sampleSerializeStart("
                                                 << sampleSerializeStart << ") is invalid";
                return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
            }
            else if (totalSize > (std::numeric_limits<uint32_t>::max() - binding::SomeipHeaderGen::HEADER_SIZE))
            {
                Logger::GetInstance().LogError()
                    << this->readableComponentId_ << " the value of totalSize(" << totalSize << ") is invalid";
                return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
            }
            else
            {
                sampleSerializeStart += binding::SomeipHeaderGen::HEADER_SIZE;
                totalSize += binding::SomeipHeaderGen::HEADER_SIZE;
            }
        }

        if ((totalSize + binding::SerializedSample::GetHeaderSize()) > this->maxSampleSize_)
        {
            Logger::GetInstance().LogError() << this->readableComponentId_ << " Serialized sample of size "
                                             << totalSize + binding::SerializedSample::GetHeaderSize()
                                             << " is bigger than configured maxSampleSize of " << this->maxSampleSize_;
            return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
        }

        auto sample{this->publisher_.allocate()};

        if (!sample)
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " Shared Memory full, cannot send message";
            return ara::core::Result<void>::FromError(ComErrc::kSampleAllocationFailure);
        }

        // size has been checked before
        static_cast<void>(sample.get()->resize(static_cast<std::size_t>(totalSize)));

        auto sampleData{sample.get()->data()};

        if (ctxSomeIp_)
        {
            // coverity[cert_exp34_c_violation] sample is already checked, so sampleData cannot be nullptr
            if (!binding::SomeipHeaderGen::addHeader(sampleData, totalSize, *ctxSomeIp_))
            {
                Logger::GetInstance().LogError()
                    << this->readableComponentId_ << " Could not add Application Someip header";
                return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
            }
        }

        // Serialize data
        // The serializer must successfully serialize within the amount of requested bytes,
        // checked within the serializer
        bool success{serializer_->serialize(sample.get()->data(sampleSerializeStart), sampleSize, &data)};
        if (success == false)
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " Serializer didn't serialize the message correctly";
            return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
        }

        // The event will be sent only if protect function worked ok or if there is no profile configuration
        e2e::ProtectStatus protectStatus = protector_->protect(sampleData,
                                                               static_cast<std::size_t>(totalSize),
                                                               nullptr,
                                                               0UL);
        if ((protectStatus == e2e::ProtectStatus::kOk) || (protectStatus == e2e::ProtectStatus::kProtectDisabled))
        {
            // send to shared memory
            auto result{this->publisher_.send(std::move(sample))};

            if (result != pipc::ReturnCode::kOk)
            {
                return ara::core::Result<void>::FromError(utils::ComErrcConverter::toErrorCode(result));
            }
            else
            {
                return ::ara::core::Result<void>{};
            }
        }
        else
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Protect function for event failed (protectStatus :" << static_cast<uint16_t>(protectStatus) << ")";
            return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
        }
    }

    /**
     * @brief sends Event's data.
     * checks the passed SamplePtr, if not null then call the Send() on the sample's data.
     *
     * @param data the SamplePtr of the data to be sent by the publisher
     * @return void Result (no error) if 'data' is a nullptr, otherwise call Send() and return its result
     */
    ara::core::Result<void> Send(ara::com::SampleAllocateePtr<SampleType> data) override
    {
        // Check if the pointer really contains a sample
        if (data)
        {
            return Send(*(data.get()));
        }

        Logger::GetInstance().LogWarn() << this->readableComponentId_ << " Send called with a nullptr!";

        // There is no ErrorCode defined for empty samples, so return OK
        return ara::core::Result<void>{};
    }

private:
    /** @brief Someip event configuration. */
    pipc::utils::Optional<com::binding::SomeipEventContext> ctxSomeIp_{};
    /** @brief Sample serializer. */
    UniquePtr<ISerializer> serializer_;
    /** @brief Sample e2e protector. */
    UniquePtr<IE2EProtector> protector_;
};
} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_HPP
