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

#ifndef COM_BINDING_PIPC_S2SEVENT_PUBLISHER_HPP
#define COM_BINDING_PIPC_S2SEVENT_PUBLISHER_HPP

#include "binding_pipc/EventPublisherSerializedBase.hpp"
#include "s2s/s2s_translation.hpp"
#include "s2s/s2s_types.hpp"
#include "s2s/s2s_utils.hpp"
#include "serializer/IS2SSerializer.hpp"

namespace com
{
namespace binding_pipc
{
/** @brief Class for publishing and sending S2S events on Pipc.
 *  Allows configuration of E2E protection
 *  Allows configuration of s2s Serialization
 *  Allows configuration of s2s Config
 */
template<size_t N, typename SampleType>
class S2SEventPublisher : public EventPublisherSerializedBase<N, SampleType>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using ComErrc               = ara::com::ComErrc;
    using EventCfgSomeIp        = com::config::someip::Event;
    using S2SEventConfig        = com::s2s::S2SEventConfig;
    using S2SE2EProtectorConfig = s2s::S2SE2EProtectorConfig;
    using S2SSerializer         = com::serializer::IS2SSerializer<SampleType>;
    using Logger                = com::utils::Logger;
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;
    using BaseClass = EventPublisherSerializedBase<N, SampleType>;

    /** \brief Constructor for a "SOME/IP" deployment */
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Parameters 'context' and 'eventCfg' are needed by constructor of base class.
    // - Parameters 's2sCfg', 's2sSerializer' and 'e2eProtectors' are not meant to be changed, so removing from
    //   constructor parameter list and adding a setter is not a viable option.
    // RULECHECKER_comment(1, 1, check_max_parameters, "Parameters needed at instantiation time. See rationale.", true)
    S2SEventPublisher(const config::DeploymentContext& context,
                      const EventCfgSomeIp& eventCfg,
                      const S2SEventConfig& s2sCfg,
                      UniquePtr<S2SSerializer>&& s2sSerializer,
                      std::vector<com::s2s::S2SE2EProtectorConfig>&& e2eProtectors)
        : BaseClass(context, eventCfg),
          s2sCfg_(s2sCfg),
          s2sSerializer_(std::move(s2sSerializer)),
          e2eProtectorsCfg_(std::move(e2eProtectors)),
          iSignalOutBuffer_(s2sSerializer_->GetISignalOutBufferSize())
    {
    }

    /**
     * @brief Sends Event's data.
     * Calculate the sample's size with the needed headers and allocate storage for the sample.
     * Serialize the signals and put pack them in the PDU and call protect() of the configured protectors on the
     * configured parts to be protected
     * Send the sample if no error occurred in any of the previous steps
     *
     * @param data the data to be sent by the publisher
     * @return relevant ComErrc or returns void Result to represent successful Send
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    ara::core::Result<void> Send(const SampleType& data) override
    {
        if (!s2sCfg_.isConfigurationValid)
        {
            Logger::GetInstance().LogWarn()
                << this->readableComponentId_ << " S2S configuration is invalid, do not send the message";
            return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
        }

        // size of the sample (+8 [header length])
        if ((s2sCfg_.pduLength + binding::SerializedSample::GetHeaderSize()) > this->maxSampleSize_)
        {
            Logger::GetInstance().LogError() << this->readableComponentId_ << " Serialized sample of size "
                                             << s2sCfg_.pduLength + binding::SerializedSample::GetHeaderSize()
                                             << " is bigger than configured maxSampleSize of " << this->maxSampleSize_;
            return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
        }

        auto sample{this->publisher_.allocate()};
        // check if allocate() successfully reserved memory
        if (!sample)
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " Shared Memory full, cannot send message";
            return ara::core::Result<void>::FromError(ComErrc::kSampleAllocationFailure);
        }

        binding::SerializedSample* samplePtr = sample.get();

        // clang-format off
        // coverity[autosar_cpp14_m0_3_2_violation:FALSE] There is the case when the check of the size of the header is happening before attempting to resize the object. If the values are invalid, the method will return when checking the header sizes.
        samplePtr->resize(s2sCfg_.pduLength, this->maxSampleSize_ - binding::SerializedSample::GetHeaderSize());
        // clang-format on

        // initialize pdu with bit pattern before adding signals
        static_cast<void>(memset(samplePtr->data(), static_cast<int>(s2sCfg_.unusedBitPattern), samplePtr->size()));

        for (auto iSignalConfig = s2sCfg_.iSignalConfigs.begin(); iSignalConfig != s2sCfg_.iSignalConfigs.end();
             ++iSignalConfig)
        {
            bool success = s2sSerializer_->GetISignalData(iSignalOutBuffer_,
                                                          &data,
                                                          iSignalConfig->iSignalName,
                                                          iSignalConfig->length);

            if (!success)
            {
                Logger::GetInstance().LogWarn() << this->readableComponentId_ << " Error while getting signal data for "
                                                << iSignalConfig->iSignalName << ", do not send message";
                return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
            }

            com::s2s::printS2SBuffer(iSignalOutBuffer_.data(), iSignalOutBuffer_.size(), "Before packing ");

            success = com::s2s::putISignalDataToPdu(samplePtr->data(), iSignalOutBuffer_, *iSignalConfig);

            if (!success)
            {
                Logger::GetInstance().LogWarn() << this->readableComponentId_ << " Error while assembling PDU for "
                                                << iSignalConfig->iSignalName << ", do not send message";
                return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
            }
        }

        // E2E protector for SignalGroup
        // The PDU will be sent only if protect function worked ok or if there is no profile configuration
        for (auto protectorCfg = e2eProtectorsCfg_.begin(); protectorCfg != e2eProtectorsCfg_.end(); protectorCfg++)
        {
            e2e::ProtectStatus protectStatus
                = (protectorCfg->protector->protect)(samplePtr->data(protectorCfg->startPosition),
                                                     static_cast<std::size_t>(protectorCfg->length),
                                                     nullptr,
                                                     0U);
            if ((protectStatus != e2e::ProtectStatus::kOk) && (protectStatus != e2e::ProtectStatus::kProtectDisabled))
            {
                Logger::GetInstance().LogError()
                    << this->readableComponentId_ << " Protector function failed. position is "
                    << protectorCfg->startPosition << " byte";
                return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
            }
        }

        com::s2s::printS2SBuffer(samplePtr->data(), samplePtr->size(), "Sending S2S event data ");
        //  send to shared memory
        this->publisher_.send(std::move(sample));
        return ara::core::Result<void>{};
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
        // There is no ErrorCode defined for empty samples, so return OK
        return ara::core::Result<void>{};
    }

    /** @brief Offering the service if the s2s Configuration is valid.*/
    ara::core::Result<void> Offer() override
    {
        if (!s2sCfg_.isConfigurationValid)
        {
            Logger::GetInstance().LogWarn()
                << this->readableComponentId_ << " The Event's S2S configuration is invalid, do not offer";
            return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
        }
        return BaseClass::Offer();
    }

private:
    /** @brief S2S event configuration. */
    S2SEventConfig s2sCfg_;
    /** @brief Sample serializer. */
    UniquePtr<S2SSerializer> s2sSerializer_;
    /** @brief array of the signals' e2e e2eProtectors. */
    std::vector<com::s2s::S2SE2EProtectorConfig> e2eProtectorsCfg_;
    /** @brief Preallocated buffer to compose the output signal. */
    std::vector<uint8_t> iSignalOutBuffer_;
};
} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_S2SEVENT_PUBLISHER_HPP
