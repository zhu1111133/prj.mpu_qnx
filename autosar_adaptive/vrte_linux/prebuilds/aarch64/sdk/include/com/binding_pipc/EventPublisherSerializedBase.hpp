/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_BASE_HPP
#define COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_BASE_HPP

#include "ara/com/ISkeletonEvent.hpp"
#include "ara/com/types.h"
#include "binding/ReadableComponentIdentifier.hpp"
#include "binding/SerializedSample.hpp"
#include "binding/SomeipHeaderGen.hpp"
#include "binding_pipc/ProviderIdGenerator.hpp"
#include "config/Service.hpp"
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
template<size_t N, typename SampleType, typename Publisher = pipc::pub_sub::LoanPublisher<binding::SerializedSample>>
class EventPublisherSerializedBase : public ara::com::ISkeletonEvent<SampleType>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using ComErrc        = ara::com::ComErrc;
    using EventCfgIpc    = com::config::ipc::Event;
    using EventCfgSomeIp = com::config::someip::Event;
    using ISerializer    = com::serializer::ISerializer<SampleType>;
    using Logger         = com::utils::Logger;
    template<typename T>
    using UniquePtr     = ara::com::UniquePtr<T>;
    using PipcPublisher = Publisher;

    /** \brief Constructor for an IPC deployment */
    EventPublisherSerializedBase(const config::ipc::DeploymentContext& context, const EventCfgIpc& eventCfg)
        : maxSampleSize_(eventCfg.maxSerializationSize + binding::SerializedSample::GetHeaderSize()),
          publisher_(ProviderIdGenerator::Generate(context, eventCfg), pipc::sd::Runtime::GetInstance(), maxSampleSize_),
          objectStorage_(),
          readableComponentId_{context, eventCfg.eventName}
    {
    }

    /** \brief Constructor for a "SOME/IP" deployment */
    EventPublisherSerializedBase(const config::someip::DeploymentContext& context, const EventCfgSomeIp& eventCfg)
        : maxSampleSize_(eventCfg.maxSerializationSize + binding::SerializedSample::GetHeaderSize()),
          publisher_(ProviderIdGenerator::Generate(context, eventCfg), pipc::sd::Runtime::GetInstance(), maxSampleSize_),
          objectStorage_(),
          readableComponentId_{context, eventCfg.eventName}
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
        auto returnCode = publisher_.startOffer();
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
        auto sample = objectStorage_.getSampleAllocateePtr();

        if (!sample)
        {
            return ara::core::Result<ara::com::SampleAllocateePtr<SampleType>>::FromError(
                ComErrc::kSampleAllocationFailure);
        }

        return ara::core::Result<ara::com::SampleAllocateePtr<SampleType>>::FromValue(std::move(sample));
    }

protected:
    /** @brief The maxium size of the serialized sample. */
    const size_t maxSampleSize_;
    /** @brief The Pipc loan publisher. */
    PipcPublisher publisher_;
    /** @brief Object storage used for sample allocation. */
    com::utils::ObjectStorage<N, SampleType> objectStorage_;
    /** @brief Identifier for human-friendly printouts. */
    const binding::ReadableComponentIdentifier readableComponentId_;
};
} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_BASE_HPP
