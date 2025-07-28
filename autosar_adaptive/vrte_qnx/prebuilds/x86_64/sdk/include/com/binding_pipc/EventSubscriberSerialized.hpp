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

#ifndef COM_BINDING_PIPC_EVENT_SUBSCRIBER_SERIALIZED_HPP
#define COM_BINDING_PIPC_EVENT_SUBSCRIBER_SERIALIZED_HPP

#include "binding/SerializedSample.hpp"
#include "binding/SomeipHeaderGen.hpp"
#include "binding_pipc/EventSubscriberBase.hpp"
#include "config/Service.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/SamplePtrE2E.hpp"
#include "pipc/pub_sub/LoanSubscriber.hpp"
#include "pipc/utils/Optional.hpp"
#include "serializer/IDeserializer.hpp"
#include "utils/ObjectStorage.hpp"

#include <functional>
#include <memory>
#include <utility>

namespace com
{
namespace binding_pipc
{
/**
 * @brief Class for serialized P-IPC event subscription and reception.
 *
 * Makes use of the underlying transport (pipc) to receive and subscribe to events.
 * Allows configuration of E2E protection.
 * Allows configuration of serialization.
 */
template<size_t N, typename SampleType>
class EventSubscriberSerialized
    : public EventSubscriberBase<SampleType, pipc::pub_sub::LoanSubscriber<const binding::SerializedSample>>
{
public:
    using BaseClass = EventSubscriberBase<SampleType, pipc::pub_sub::LoanSubscriber<const binding::SerializedSample>>;
    using EventCfgSomeIp = com::config::someip::Event;
    // coverity[autosar_cpp14_m3_4_1_violation] Used multiple times in this file for ease of readability and maintainability
    using e2eResult             = ara::com::e2e::Result;
    using E2ESMState            = ara::com::e2e::SMState;
    using E2EProfileCheckStatus = ara::com::e2e::ProfileCheckStatus;
    using IDeserializer         = com::serializer::IDeserializer<SampleType>;
    using IE2EChecker           = com::e2e::IE2EChecker;
    using SamplePointer         = ara::com::SamplePtr<const SampleType>;
    using SamplePointerE2E      = com::e2e::SamplePtrE2E<const SampleType>;

    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    /** \brief Constructor for Implicit and IPC deployment. */
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Parameters 'context' and 'eventCfg' are needed by constructor of base class.
    // - Parameters 'deserializer' and 'checker' are not meant to be changed, so removing them from constructor
    //   parameter list and adding a setter is not a viable option.
    // clang-format off
    // RULECHECKER_comment(3, 4, check_max_parameters, "Constructor of class EventSubscriberSerialized exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    template<typename EventCfgT, typename = com::config::EnableIfIpcEvent<EventCfgT>>
    EventSubscriberSerialized(const config::DeploymentContext& context,
                              const EventCfgT& eventCfg,
                              UniquePtr<IDeserializer>&& deserializer,
                              UniquePtr<IE2EChecker>&& checker)
        : BaseClass(context, eventCfg, eventCfg.maxSerializationSize() + binding::SerializedSample::GetHeaderSize()),
          deserializer_(std::move(deserializer)),
          checker_(std::move(checker))
    {
        this->smState_ = E2ESMState::kNoData;
    }

    /** \brief Constructor for a "SOME/IP" deployment. */
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Parameters 'context' and 'eventCfg' are needed by constructor of base class.
    // - Parameters 'deserializer' and 'checker' are not meant to be changed, so removing them from constructor
    //   parameter list and adding a setter is not a viable option.
    // clang-format off
    // RULECHECKER_comment(2, 4, check_max_parameters, "Constructor of class EventSubscriberSerialized exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    EventSubscriberSerialized(const config::DeploymentContext& context,
                              const EventCfgSomeIp& eventCfg,
                              UniquePtr<IDeserializer>&& deserializer,
                              UniquePtr<IE2EChecker>&& checker)
        : BaseClass(context, eventCfg, eventCfg.maxSerializationSize() + binding::SerializedSample::GetHeaderSize()),
          ctxSomeIp_(com::binding::SomeipEventContext{context.majorVer,
                                                      eventCfg.sessionHandling(),
                                                      eventCfg.transportProtocol(),
                                                      eventCfg.segmentLength()}),
          deserializer_(std::move(deserializer)),
          checker_(std::move(checker))
    {
        this->smState_ = E2ESMState::kNoData;
        checker_->setOffset(binding::SomeipHeaderGen::HEADER_SIZE);
    }

    ara::core::Result<void> Subscribe(std::size_t maxSampleCount) override
    {
        if (maxSampleCount > N)
        {
            utils::Logger::GetInstance().LogError()
                << this->readableComponentId_ << " maxSampleCout exceeds maximum. Limit is: " << N;
            return ara::core::Result<void>::FromError(BaseClass::ComErrc::kMaxSampleCountNotRealizable);
        }

        return BaseClass::Subscribe(maxSampleCount);
    }

    std::size_t GetFreeSampleCount() const override
    {
        if (this->isGrantDenied())
        {
            utils::Logger::GetInstance().LogError() << this->readableComponentId_ << " IAM grant denied.";
            return 0UL;
        }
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
                e2eResult checkResult{static_cast<ara::com::e2e::Result>(checker_->check(nullptr, 0UL, nullptr, 0UL))};
                this->smState_        = checkResult.smStatus;
            }
            return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(GetSampleReturnCode::kNoSample);
        }

        auto sample{loanedPtr.get()};
        size_t sampleSize{sample->size()};
        if (sampleSize > std::numeric_limits<uint32_t>::max())
        {
            utils::Logger::GetInstance().LogError()
                << this->readableComponentId_ << " the value of sampleSize(" << sampleSize << ") is invalid";
            return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
                GetSampleReturnCode::kSerializerError);
        }
        uint32_t length{static_cast<uint32_t>(sampleSize)};
        auto data{sample->data()};

        size_t sampleSerializeStart{checker_->getE2EHeaderLength()};
        e2eResult checkResult{static_cast<ara::com::e2e::Result>(checker_->check(data, length, nullptr, 0UL))};
        this->smState_ = checkResult.smStatus;

        if (ctxSomeIp_)
        {
            if (sampleSerializeStart > (std::numeric_limits<uint32_t>::max() - binding::SomeipHeaderGen::HEADER_SIZE))
            {
                utils::Logger::GetInstance().LogError()
                    << this->readableComponentId_ << " the value of sampleSerializeStart(" << sampleSerializeStart
                    << ") is invalid";
                return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
                    GetSampleReturnCode::kSerializerError);
            }
            sampleSerializeStart += binding::SomeipHeaderGen::HEADER_SIZE;
            // clang-format off
            // coverity[cert_exp34_c_violation] data is coming from loanedPtr.get()->data(), loanedPtr is checked in the beginning, as such if loanedPtr is different than nullptr (we received something) data can not be nullptr
            // coverity[NULL_RETURNS] data is coming from loanedPtr.get()->data(), loanedPtr is checked in the beginning, as such if loanedPtr is different than nullptr (we received something) data can not be nullptr
            if (binding::SomeipHeaderGen::checkHeader(data, length, *ctxSomeIp_) != true)
            // clang-format on
            {
                // Invalid SOME/IP header
                utils::Logger::GetInstance().LogError()
                    << this->readableComponentId_ << " Received SOME/IP header is broken.";
                return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
                    GetSampleReturnCode::kSomeIpHeaderBroken);
            }
        }

        SamplePointerE2E samplePtr{};

        if (CheckE2eValid(checkResult.checkStatus))
        {
            // Rationale: It cannot happen that storagePtr is nullptr. Further up in this method it is checked if there
            // are more sample-storage available. In case there is no sample-storage left, a
            // "GetSampleReturnCode::kMaxSamplesReached" error is returned.
            // coverity[cert_exp34_c_violation:FALSE] storagePtr cannot be nullptr here. See rational above.
            auto storagePtr{objectStorage_.getLoanedPtr()};
            uint32_t readBytes{0U};
            if (sampleSerializeStart > length)
            {
                utils::Logger::GetInstance().LogError()
                    << this->readableComponentId_ << " the value of sampleSerializeStart(" << sampleSerializeStart
                    << ") is bigger than length(" << length << ")";
                return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
                    GetSampleReturnCode::kSerializerError);
            }
            uint32_t bufferSize{length - static_cast<uint32_t>(sampleSerializeStart)};
            bool deserializationSuccessful{
                deserializer_->deserialize(sample->data(sampleSerializeStart), bufferSize, storagePtr.get(), readBytes)};
            if (!deserializationSuccessful)
            {
                utils::Logger::GetInstance().LogError()
                    << this->readableComponentId_ << " Deserialization of sample failed.";
                return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
                    GetSampleReturnCode::kSerializerError);
            }
            pipc::loan::LoanedSamplePtr<const SampleType> constSample{storagePtr.get(), storagePtr.get_deleter()};
            // clang-format off
            // coverity[resource_leak] This is an intentional API specification to transfer the ownership of the storage to the return value of GetSample(). The ownership of storage moves from storagePtr to constSample, from constSample to samplePtr and from samplePtr to retrun value. Therefore, in the caller side of GetSample(), the storage is automatically released by the destructor of the smart pointer when the return value received is out of scope or when the deleter is called.
            static_cast<void>(storagePtr.release());
            // clang-format on
            samplePtr = std::move(constSample);
        }
        else
        {
            utils::Logger::GetInstance().LogError() << this->readableComponentId_ << " E2E check of sample failed.";
            return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(GetSampleReturnCode::kE2EError);
        }

        samplePtr.SetProfileCheckStatus(checkResult.checkStatus);
        return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromValue(std::move(samplePtr));
    }

private:
    /** \brief Check E2E status for valid result.
     *  Even though we return a sample to the user in any case, we do not try to deserialize a broken sample.
     */
    static inline bool CheckE2eValid(E2EProfileCheckStatus status)
    {
        bool valid{false};

        if ((status == E2EProfileCheckStatus::kOk) || (status == E2EProfileCheckStatus::kRepeated)
            || (status == E2EProfileCheckStatus::kWrongSequence) || (status == E2EProfileCheckStatus::kCheckDisabled))
        {
            valid = true;
        }

        return valid;
    }

    /** @brief Someip event configuration. */
    pipc::utils::Optional<com::binding::SomeipEventContext> ctxSomeIp_{};
    /** @brief Sample deserializer. */
    UniquePtr<IDeserializer> deserializer_;
    /** @brief Sample e2e checker. */
    UniquePtr<e2e::IE2EChecker> checker_;
    /** @brief Object storage used to store deserialized samples.*/
    com::utils::ObjectStorage<N, SampleType> objectStorage_{};
};

} // namespace binding_pipc
} // namespace com
#endif // COM_BINDING_PIPC_EVENT_SUBSCRIBER_SERIALIZED_HPP
