/// @copyright : 2020 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_EVENT_SUBSCRIBER_HPP
#define COM_BINDING_PIPC_EVENT_SUBSCRIBER_HPP

#include "binding_pipc/EventSubscriberBase.hpp"
#include "config/Service.hpp"
#include "pipc/pub_sub/LoanSubscriber.hpp"
#include "pipc/sd/Runtime.hpp"

#include <atomic>

namespace com
{
namespace binding_pipc
{
/**
 * @brief Class for IPC-based event subscribing.
 *
 * Receives events from underlying transport (pipc).
 */
template<typename SampleType>
class EventSubscriber : public EventSubscriberBase<SampleType, pipc::pub_sub::LoanSubscriber<const SampleType>>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes */
    using BaseClass     = EventSubscriberBase<SampleType, pipc::pub_sub::LoanSubscriber<const SampleType>>;
    using SamplePointer = ara::com::SamplePtr<const SampleType>;

    /** \brief Constructor for Implicit and IPC deployment */
    template<typename EventCfgT, typename = com::config::EnableIfIpcEvent<EventCfgT>>
    EventSubscriber(const config::DeploymentContext& context, const EventCfgT& eventCfg)
        : BaseClass(context, eventCfg), usedSampleSlots_(0U)
    {
    }

    std::size_t GetFreeSampleCount() const override
    {
        return (this->subscriber_.getSubscriptionMaxSampleCount() - usedSampleSlots_.load(std::memory_order_relaxed));
    }

protected:
    using typename ara::com::IProxyEvent<SampleType>::GetSampleReturnCode;

    ara::core::Result<SamplePointer, GetSampleReturnCode> GetSample(bool) override
    {
        if (usedSampleSlots_.load(std::memory_order_relaxed) < this->subscriber_.getSubscriptionMaxSampleCount())
        {
            pipc::loan::LoanedSamplePtr<const SampleType> samplePtr;
            if (this->subscriber_.tryReceive(samplePtr))
            {
                static_cast<void>(usedSampleSlots_.fetch_add(1UL, std::memory_order_release));
                std::function<void()> comSampleDeleter = std::bind(&EventSubscriber::sampleDeleter, this);
                return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromValue(std::move(samplePtr),
                                                                                        comSampleDeleter);
            }
            else
            {
                // Return a SamplePtr(nullptr) to represent NoSamplesAvailable
                return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(GetSampleReturnCode::kNoSample);
            }
        }

        // All sample slots occupied
        return ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(GetSampleReturnCode::kMaxSamplesReached);
    }

    void sampleDeleter()
    {
        static_cast<void>(usedSampleSlots_.fetch_sub(1UL, std::memory_order_release));
    }

    /** @brief Variable to keep track of the used samples. */
    std::atomic<size_t> usedSampleSlots_;
};

} // namespace binding_pipc
} // namespace com
#endif // COM_BINDING_PIPC_EVENT_SUBSCRIBER_HPP
