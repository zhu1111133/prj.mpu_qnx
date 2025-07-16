//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// Copyright © 2022-2025, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_PIPC_S2SEVENT_SUBSCRIBER_HPP
#define COM_BINDING_PIPC_S2SEVENT_SUBSCRIBER_HPP

#include "EventSubscriberBase.hpp"
#include "binding/SerializedSample.hpp"
#include "config/Service.hpp"
#include "e2e/SamplePtrE2E.hpp"
#include "s2s/s2s_translation.hpp"
#include "s2s/s2s_utils.hpp"
#include "serializer/IS2SDeserializer.hpp"
#include "utils/Logger.hpp"
#include "utils/ObjectStorage.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief Class for serialized P-IPC s2s event subscription and reception.
 *
 * Makes use of the underlying transport (pipc) to receive and subscribe to s2s events.
 * Allows configuration of E2E protection.
 * Allows configuration of serialization.
 */
template<uint32_t N, typename SampleType>
class S2SEventSubscriber
    : public EventSubscriberBase<SampleType, pipc::pub_sub::LoanSubscriber<const binding::SerializedSample>>
{
public:
    using BaseClass  = EventSubscriberBase<SampleType, pipc::pub_sub::LoanSubscriber<const binding::SerializedSample>>;
    using E2ESMState = ara::com::e2e::SMState;
    // coverity[autosar_cpp14_m3_4_1_violation] Used multiple times in this file for ease of readability and maintainability
    using E2EResult = ara::com::e2e::Result;
    // coverity[autosar_cpp14_m3_4_1_violation] Used multiple times in this file for ease of readability and maintainability
    using E2EProfileCheckStatus = ara::com::e2e::ProfileCheckStatus;
    using EventCfgSomeIp        = com::config::someip::Event;
    using IDeserializer         = com::serializer::IS2SDeserializer<SampleType>;
    using Logger                = com::utils::Logger;
    using S2SConfig             = com::s2s::S2SEventConfig;
    using SamplePointer         = ara::com::SamplePtr<const SampleType>;
    // coverity[autosar_cpp14_m3_4_1_violation] Used two times in this file for ease of readability and maintainability
    using SamplePointerE2E = com::e2e::SamplePtrE2E<const SampleType>;
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    /** \brief Constructor for a "SOME/IP" deployment */
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Parameters 'context' and 'eventCfg' are needed by constructor of base class.
    // - Parameters 's2sConfig', 'deserializer' and 'checkers' are not meant to be changed, so removing from
    //   constructor parameter list and adding a setter is not a viable option.
    // RULECHECKER_comment(1, 1, check_max_parameters, "Parameters needed at instantiation time. See rationale.", true)
    S2SEventSubscriber(const config::DeploymentContext& context,
                       const EventCfgSomeIp& eventCfg,
                       UniquePtr<IDeserializer>&& deserializer,
                       S2SConfig&& s2sConfig,
                       std::vector<com::s2s::S2SE2ECheckerConfig>&& checkers)
        : BaseClass(context,
                    eventCfg,
                    (eventCfg.maxSerializationSize() + binding::SerializedSample::GetTotalReserved())),
          deserializer_(std::move(deserializer)),
          s2sConfig_(std::move(s2sConfig)),
          checkers_(std::move(checkers))
    {
        this->smState_ = E2ESMState::kNoData;
        for (auto& iSignalConfig : s2sConfig_.iSignalConfigs)
        {
            signalBuffers.push_back(std::vector<uint8_t>(getByteSignalSize(iSignalConfig), 0U));
        }
    }

    ara::core::Result<void> Subscribe(std::size_t maxSampleCount) override
    {
        if (maxSampleCount > N)
        {
            return ara::core::Result<void>::FromError(BaseClass::ComErrc::kMaxSampleCountNotRealizable);
        }

        if (!s2sConfig_.isConfigurationValid)
        {
            return ara::core::Result<void>::FromError(BaseClass::ComErrc::kCommunicationStackError);
        }

        return BaseClass::Subscribe(maxSampleCount);
    }

    std::size_t GetFreeSampleCount() const override
    {
        if (objectStorage_.getUsed() > this->subscriber_.getSubscriptionMaxSampleCount())
        {
            utils::Logger::GetInstance().LogError()
                << this->readableComponentId_ << " the value of getUsed(" << objectStorage_.getUsed()
                << ") is bigger than getSubscriptionMaxSampleCount("
                << this->subscriber_.getSubscriptionMaxSampleCount() << ")";
            return 0UL;
        }
        return (this->subscriber_.getSubscriptionMaxSampleCount() - objectStorage_.getUsed());
    }

protected:
    using typename ara::com::IProxyEvent<SampleType>::GetSampleReturnCode;

    ara::core::Result<SamplePointer, GetSampleReturnCode> GetSample(bool isFirstCall) override
    {
        // First, check if we have local cache available then use subscriber_.tryReceive, so that
        // we do not discard a sample if there is no local space.
        auto objectStorageUsed{objectStorage_.getUsed()};
        if ((objectStorageUsed >= this->subscriber_.getSubscriptionMaxSampleCount()) || (objectStorageUsed >= N))
        {
            // All sample slots are occupied
            return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
                GetSampleReturnCode::kMaxSamplesReached);
        }

        pipc::loan::LoanedSamplePtr<const binding::SerializedSample> loanedPtr;
        if (!this->subscriber_.tryReceive(loanedPtr))
        {
            // No new samples available
            if (isFirstCall)
            {
                // The user expected a sample, but didn't get one.
                // This is a case for the E2E state machine.
                // For S2S, we may have multiple state machines.
                for (auto e2eChecker = checkers_.begin(); e2eChecker != checkers_.end(); e2eChecker++)
                {
                    auto checkResult{e2eChecker->checker->check(nullptr, 0UL, nullptr, 0UL)};
                    // TODO: smState_ will never have a reasonable value, it's just the state of the last signal.
                    this->smState_ = checkResult.smStatus;
                }
            }
            return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(GetSampleReturnCode::kNoSample);
        }

        auto sample{loanedPtr.get()};
        size_t sampleSize{sample->size()};
        if (sampleSize > std::numeric_limits<uint32_t>::max())
        {
            utils::Logger::GetInstance().LogError()
                << this->readableComponentId_ << "the value of sampleSize(" << sampleSize << ") is invalid";
            return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
                GetSampleReturnCode::kSerializerError);
        }
        // coverity[autosar_cpp14_a4_7_1_violation] No data loss since sample size is checked to be less then max of uint32_t.
        uint32_t length{static_cast<uint32_t>(sample->payloadSize())};
        auto data{sample->payload()};

        if (length != s2sConfig_.pduLength)
        {
            Logger::GetInstance().LogWarn() << this->readableComponentId_ << " PDU length received (" << length
                                            << ") is not the same as configured (" << s2sConfig_.pduLength << ")!";
            return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
                GetSampleReturnCode::kIpcTransportError);
        }

        // coverity[cert_exp34_c_violation] data is coming from loanedPtr.get()->data(), loanedPtr is checked in the beginning, as such if loanedPtr is different than nullptr (we received something) data can not be nullptr
        // coverity[NULL_RETURNS] data is coming from loanedPtr.get()->data(), loanedPtr is checked in the beginning, as such if loanedPtr is different than nullptr (we received something) data can not be nullptr
        com::s2s::printS2SBuffer(data, static_cast<std::size_t>(length), "Received S2S event data ");

        // E2E check for SignalGroup
        E2EResult checkResult{E2EProfileCheckStatus::kCheckDisabled, E2ESMState::kStateMDisabled};
        E2EProfileCheckStatus failProfileCheckStatus{E2EProfileCheckStatus::kOk};

        for (auto e2eChecker = checkers_.begin(); e2eChecker != checkers_.end(); e2eChecker++)
        {
            checkResult = static_cast<E2EResult>(e2eChecker->checker->check(sample->payload(e2eChecker->startPosition),
                                                                            static_cast<std::size_t>(e2eChecker->length),
                                                                            nullptr,
                                                                            0UL));
            if (checkResult.checkStatus != E2EProfileCheckStatus::kOk)
            {
                Logger::GetInstance().LogWarn()
                    << this->readableComponentId_ << " Check function failed. Start position is "
                    << e2eChecker->startPosition << " CheckStatus: " << static_cast<uint16_t>(checkResult.checkStatus);
                // When multiple E2E errors occur, there is no AUTOSAR specification that which E2E error is
                // returned to application. So, we return first E2E error as implementation specification.
                if (failProfileCheckStatus == E2EProfileCheckStatus::kOk)
                {
                    failProfileCheckStatus = checkResult.checkStatus;
                }
            }
        }

        // TODO: smState_ will never have a reasonable value, it's just the state of the last signal.
        this->smState_ = checkResult.smStatus;

        // [TPS_MANI_03614] No translation of not OK E2E protected data out of several sources
        if (failProfileCheckStatus != E2EProfileCheckStatus::kOk)
        {
            // As intended in the AUTOSAR standard, we return a sample anyway, but with the ProfileCheckStatus set.
            SamplePointerE2E samplePtr;
            samplePtr.SetProfileCheckStatus(failProfileCheckStatus);
            return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromValue(std::move(samplePtr));
        }

        // Rationale: It cannot happen that storagePtr is nullptr. Further up in this method it is checked if there
        // are more sample-storage available. In case there is no sample-storage left, a
        // "GetSampleReturnCode::kMaxSamplesReached" error is returned.
        // coverity[cert_exp34_c_violation:FALSE] storagePtr cannot be nullptr here. See rational above.
        auto storagePtr{objectStorage_.getLoanedPtr()};

        for (size_t i = 0UL; i < s2sConfig_.iSignalConfigs.size(); ++i)
        {
            auto& iSignalConfig                   = s2sConfig_.iSignalConfigs[i];
            std::vector<uint8_t>& iSignalInBuffer = signalBuffers[i];
            // coverity[cert_exp34_c_violation] data is coming from loanedPtr.get()->data(), loanedPtr is checked in the beginning, as such if loanedPtr is different than nullptr (we received something) data can not be nullptr
            // coverity[NULL_RETURNS] data is coming from loanedPtr.get()->data(), loanedPtr is checked in the beginning, as such if loanedPtr is different than nullptr (we received something) data can not be nullptr
            bool correct{getISignalDataFromPdu(data, iSignalInBuffer, iSignalConfig)};

            com::s2s::printS2SBuffer(iSignalInBuffer.data(),
                                     static_cast<std::size_t>(iSignalInBuffer.size()),
                                     "After unpacking ");

            if (correct)
            {
                correct = deserializer_->SetISignalData(iSignalInBuffer,
                                                        storagePtr.get(),
                                                        iSignalConfig.iSignalHash,
                                                        iSignalConfig.length);
            }

            if (!correct)
            {
                Logger::GetInstance().LogWarn()
                    << this->readableComponentId_
                    << " Error retrieving signal data from PDU or error deserializing signal data for "
                    << iSignalConfig.iSignalName << "!";
                return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
                    GetSampleReturnCode::kSerializerError);
            }
        }
        SamplePointerE2E samplePtr(std::move(storagePtr));

        // When reaching this line, E2E check was either disabled or kOk.
        samplePtr.SetProfileCheckStatus(checkResult.checkStatus);
        return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromValue(std::move(samplePtr));
    }

private:
    /** @brief Sample deserializer. */
    std::unique_ptr<IDeserializer> deserializer_;
    /** @brief S2S configuration. */
    S2SConfig s2sConfig_;
    /** @brief S2S buffers used for data deserialization. */
    std::vector<std::vector<uint8_t>> signalBuffers{};
    /** @brief Object storage used to store deserialized samples.*/
    com::utils::ObjectStorage<N, SampleType> objectStorage_{};
    /** @brief E2E Checkers. */
    std::vector<com::s2s::S2SE2ECheckerConfig> checkers_;
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_S2SEVENT_SUBSCRIBER_HPP
