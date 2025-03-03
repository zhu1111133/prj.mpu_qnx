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

#ifndef COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_BASE_HPP
#define COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_BASE_HPP

#include "ara/com/ISkeletonEvent.hpp"
#include "ara/com/types.h"
#include "binding/ReadableComponentIdentifier.hpp"
#include "binding/SerializedSample.hpp"
#include "binding/SomeipHeaderGen.hpp"
#include "binding_pipc/ProviderIdGenerator.hpp"
#include "config/Service.hpp"
#include "pipc/loan/ServerConfiguration.hpp"
#include "pipc/pub_sub/LoanPublisher.hpp"
#include "pipc/sd/Runtime.hpp"
#include "pipc/utils/Optional.hpp"
#include "serializer/ISerializer.hpp"
#include "utils/Logger.hpp"
#include "utils/ObjectStorage.hpp"

namespace com
{
namespace binding_pipc
{
/** @brief Class for publishing and sending serialized events on Pipc.
 * Sends events over underlying transport (pipc) to any subscribed receiver.
 *  This is, e.g. a gateway which puts it on the network.
 *  Allows configuration of E2E protection
 *  Allows configuration of serialization
 */
template<size_t TMaxSampleSize,
         typename SampleType,
         typename Publisher = pipc::pub_sub::LoanPublisher<binding::SerializedSample>>
class EventPublisherSerializedBase : public ara::com::ISkeletonEvent<SampleType>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using ComErrc     = ara::com::ComErrc;
    using ISerializer = com::serializer::ISerializer<SampleType>;
    using Logger      = com::utils::Logger;
    template<typename T>
    using UniquePtr           = ara::com::UniquePtr<T>;
    using PipcPublisher       = Publisher;
    using PipcPublisherConfig = pipc::loan::ServerConfiguration;

    /** \brief Constructor for all deployments. */
    template<typename EventCfgT>
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "After discussions, It was decided that a rule checker is sufficient for this rule when it applies to structs/unions.", true); */
    // clang-format on
    EventPublisherSerializedBase(const config::DeploymentContext& context, const EventCfgT& eventCfg)
        : ara::com::ISkeletonEvent<SampleType>(),
          maxSampleSize_(eventCfg.maxSerializationSize() + binding::SerializedSample::GetHeaderSize()),
          publisher_(ProviderIdGenerator::Generate(context, eventCfg),
                     pipc::sd::Runtime::GetInstance(),
                     PipcPublisherConfig{maxSampleSize_, eventCfg.maxPublisherSlots()}),
          objectStorage_{},
          // clang-format off
          // coverity[cert_exp34_c_violation] The Adaptive Studio will check for valid configuration so conversion of eventCfg.name() to c_str cannot be nullptr in the code.
          // coverity[NULL_RETURNS] The Adaptive Studio will check for valid configuration so conversion of eventCfg.name() to c_str cannot be nullptr in the code.
          readableComponentId_{context, eventCfg.name()->c_str()}
          // clang-format on
    {
    }

    void init() override
    {
        publisher_.doRegistration();
    }

    void deinit() override
    {
        publisher_.doUnregistration();
    }

    /**
     * @brief Offers the publisher's event.
     *
     * @return kCommunicationStackError if the publisher's startOffer() was not OK, otherwise returns void Result
     */
    ara::core::Result<void> Offer() override
    {
        auto returnCode{publisher_.startOffer()};
        if (returnCode != pipc::ReturnCode::kOk)
        {
            Logger::GetInstance().LogError()
                << readableComponentId_ << " Offer failed with internal error code: " << pipc::ToString(returnCode);
            return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
        }
        return ara::core::Result<void>::FromValue();
    }

    /** @brief stops offering the publisher's event. */
    void StopOffer() override
    {
        publisher_.stopOffer();
    }

    /**
     * @brief allocates the sample.
     *
     * @return SampleAllocateePtr if successful, kSampleAllocationFailure if couldn't allocate
     */
    ara::core::Result<ara::com::SampleAllocateePtr<SampleType>> Allocate() override
    {
        auto sample{objectStorage_.getSampleAllocateePtr()};

        if (!sample)
        {
            return ara::core::Result<ara::com::SampleAllocateePtr<SampleType>>::FromError(
                ComErrc::kSampleAllocationFailure);
        }

        return ara::core::Result<ara::com::SampleAllocateePtr<SampleType>>::FromValue(std::move(sample));
    }

protected:
    /** @brief The maximum size of the serialized sample. */
    const size_t maxSampleSize_;
    /** @brief The Pipc loan publisher. */
    PipcPublisher publisher_;
    /** @brief Object storage used for sample allocation. */
    com::utils::ObjectStorage<TMaxSampleSize, SampleType> objectStorage_;
    /** @brief Identifier for human-friendly printouts. */
    const binding::ReadableComponentIdentifier readableComponentId_;
};
} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_BASE_HPP
