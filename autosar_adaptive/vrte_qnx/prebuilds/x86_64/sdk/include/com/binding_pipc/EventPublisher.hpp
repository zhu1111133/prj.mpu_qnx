/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_EVENT_PUBLISHER_HPP
#define COM_BINDING_PIPC_EVENT_PUBLISHER_HPP

#include "ara/com/ISkeletonEvent.hpp"
#include "binding_pipc/ProviderIdGenerator.hpp"
#include "config/Service.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/loan/ServerConfiguration.hpp"
#include "pipc/pub_sub/LoanPublisher.hpp"
#include "pipc/sd/Runtime.hpp"
#include "utils/ComErrcConverter.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief Class for IPC-based event offering and sending
 *
 * Sends events over underlying transport (pipc).
 * Without E2E (not required).
 * Without serialization.
 */
template<typename SampleType>
class EventPublisher : public ara::com::ISkeletonEvent<SampleType>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using ComErrc             = ara::com::ComErrc;
    using Logger              = com::utils::Logger;
    using EventCfgIpc         = com::config::ipc::Event;
    using PipcPublisher       = pipc::pub_sub::LoanPublisher<SampleType>;
    using PipcPublisherConfig = pipc::loan::ServerConfiguration;

    /** \brief Constructor for Implicit and IPC deployment */
    template<typename EventCfgT, typename = com::config::EnableIfIpcEvent<EventCfgT>>
    EventPublisher(const config::DeploymentContext& context, const EventCfgT& eventCfg)
        : ara::com::ISkeletonEvent<SampleType>(),
          publisher_(ProviderIdGenerator::Generate(context, eventCfg),
                     pipc::sd::Runtime::GetInstance(),
                     PipcPublisherConfig{pipc::loan::calcStride<SampleType>(), eventCfg.maxPublisherSlots()})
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

    ara::core::Result<void> Offer() override
    {
        auto returnCode{publisher_.startOffer()};
        if (returnCode != pipc::ReturnCode::kOk)
        {
            return ara::core::Result<void>::FromError(ComErrc::kCommunicationStackError);
        }
        return ara::core::Result<void>::FromValue();
    }

    void StopOffer() override
    {
        publisher_.stopOffer();
    }

    ara::core::Result<ara::com::SampleAllocateePtr<SampleType>> Allocate() override
    {
        auto sample{publisher_.allocate()};

        if (!sample)
        {
            return ara::core::Result<ara::com::SampleAllocateePtr<SampleType>>::FromError(
                ComErrc::kSampleAllocationFailure);
        }

        return ara::core::Result<ara::com::SampleAllocateePtr<SampleType>>::FromValue(std::move(sample));
    }

    ara::core::Result<void> Send(const SampleType& data) override
    {
        auto result{publisher_.send(data)};

        if (result != pipc::ReturnCode::kOk)
        {
            return ara::core::Result<void>::FromError(utils::ComErrcConverter::toErrorCode(result));
        }

        return ara::core::Result<void>::FromValue();
    }

    ara::core::Result<void> Send(ara::com::SampleAllocateePtr<SampleType> data) override
    {
        if (data)
        {
            auto result{publisher_.send(std::move(data))};

            if (result != pipc::ReturnCode::kOk)
            {
                return ara::core::Result<void>::FromError(utils::ComErrcConverter::toErrorCode(result));
            }
        }

        return ara::core::Result<void>::FromValue();
    }

private:
    /** @brief The PIPC part of the publisher implementation. */
    PipcPublisher publisher_;
};
} // namespace binding_pipc
} // namespace com

#endif
