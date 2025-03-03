/// @copyright : 2022 Robert Bosch GmbH & DENSO Corporation. All rights reserved.

#ifndef COM_SOMEIP_SKELETONDELEGATE_HPP
#define COM_SOMEIP_SKELETONDELEGATE_HPP

#include "EventPublisherDelegate.hpp"
#include "FieldNotifierDelegate.hpp"
#include "MethodServerDelegate.hpp"
#include "MethodServerFireForgetDelegate.hpp"
#include "MethodServerFireForgetVoidDelegate.hpp"
#include "VerificationStatusServices.hpp"

#include <list>
#include <memory>

namespace com
{
namespace someip
{
/**
 * @brief Skeleton delegate implementation.
 *
 * A skeleton delegate represents a remote skeleton instance on the local machine.
 * It contains all events & methods related to the skeleton.
 */
class SkeletonDelegate final
{
    using OverrideStatus = ara::com::secoc::OverrideStatus;

public:
    /** @brief Explicit default constructor to comply to rule of five. */
    SkeletonDelegate() = default;

    /** @brief Copy constructor not allowed. */
    SkeletonDelegate(const SkeletonDelegate&) = delete;

    /** @brief Move constructor not allowed. */
    SkeletonDelegate(SkeletonDelegate&&) = delete;

    /** @brief Destructor. */
    ~SkeletonDelegate()
    {
        for (auto& item : eventPublisherDelegates_)
        {
            item.deinit();
        }
        for (auto& item : methodServerDelegates_)
        {
            item.deinit();
        }
        for (auto& item : methodServerFireAndForgetDelegates_)
        {
            item.deinit();
        }
        for (auto& item : methodServerFireForgetVoidDelegates_)
        {
            item.deinit();
        }
        for (auto& item : fieldPublisherDelegates_)
        {
            item.deinit();
        }
        // Thread sync to ensure the components are no longer accessed in other threads
        pipc::sd::Runtime::GetInstance().threadSync();
    }

    /** @brief Copy assignment operator not allowed. */
    SkeletonDelegate& operator=(const SkeletonDelegate&) = delete;

    /** @brief Move assignment operator not allowed. */
    SkeletonDelegate& operator=(SkeletonDelegate&&) = delete;

    /**
     * @brief Create the delegate components.
     *
     * @param serviceDefinition The definition of the service instance.
     * @param runtime The some/ip runtime.
     */
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Refactoring with less parameters (e.g with a builder-pattern and named-parameter-pattern) is too much overhead
    //   here
    // RULECHECKER_comment(1, 1, check_max_parameters, "Design is best for readability here. See rationale.", true)
    void createDelegates(const ServiceDefinition& serviceDefinition,
                         Runtime& runtime,
                         VerificationStatus& verificationStatusSkeleton)
    {
        PipcProviderId baseProviderId{serviceDefinition.getServiceID(),
                                      serviceDefinition.getInstanceID(),
                                      static_cast<uint16_t>(0),
                                      serviceDefinition.getMajorVersion()};

        for (auto& event : serviceDefinition.getEventDefinitions())
        {
            eventPublisherDelegates_.emplace_back(baseProviderId, event, runtime, verificationStatusSkeleton);
        }

        for (auto& method : serviceDefinition.getMethodDefinitions())
        {
            if (method.isFireAndForget)
            {
                if (method.requestSerializationSize > 0UL)
                {
                    methodServerFireAndForgetDelegates_.emplace_back(baseProviderId,
                                                                     method.requestSerializationSize,
                                                                     method.maxSlots,
                                                                     method.methodId,
                                                                     runtime);
                }
                else
                {
                    methodServerFireForgetVoidDelegates_.emplace_back(baseProviderId, method.methodId, runtime);
                }
            }
            else
            {
                methodServerDelegates_.emplace_back(baseProviderId,
                                                    method.requestSerializationSize,
                                                    method.responseSerializationSize,
                                                    method.maxSlots,
                                                    method.methodId,
                                                    runtime);
            }
        }

        for (auto& field : serviceDefinition.getFieldDefinitions())
        {
            if (field.hasNotifier())
            {
                fieldPublisherDelegates_.emplace_back(baseProviderId, field, runtime, verificationStatusSkeleton);
            }
            if (field.hasSetter())
            {
                methodServerDelegates_.emplace_back(baseProviderId,
                                                    field.serializationSize,
                                                    field.serializationSize,
                                                    field.maxSlots,
                                                    field.fieldSetterId,
                                                    runtime);
            }
            if (field.hasGetter())
            {
                methodServerDelegates_.emplace_back(baseProviderId,
                                                    field.serializationSize,
                                                    field.serializationSize,
                                                    field.maxSlots,
                                                    field.fieldGetterId,
                                                    runtime);
            }
        }
    }

    /**
     * @brief Start offering the skeleton on the local machine.
     */
    void startOffer()
    {
        // HINT:
        // Event Publisher delegates are controlled via the subscription state handlers,
        // triggered by the someip library.
        for (auto& delegate : methodServerDelegates_)
        {
            delegate.startOffer();
        }
        for (auto& delegate : methodServerFireAndForgetDelegates_)
        {
            delegate.startOffer();
        }
        for (auto& delegate : methodServerFireForgetVoidDelegates_)
        {
            delegate.startOffer();
        }
        // PIPC SD sync to reduce backpressure on the socket to the daemon
        pipc::sd::Runtime::GetInstance().sdSync(true);
    }

    /**
     * @brief Stop offering the skeleton on the local machine.
     */
    void stopOffer()
    {
        // HINT:
        // Event Publisher delegates are controlled via the subscription state handlers,
        // triggered by the someip library.
        for (auto& delegate : methodServerDelegates_)
        {
            delegate.stopOffer();
        }
        for (auto& delegate : methodServerFireAndForgetDelegates_)
        {
            delegate.stopOffer();
        }
        for (auto& delegate : methodServerFireForgetVoidDelegates_)
        {
            delegate.stopOffer();
        }
        // PIPC SD sync to reduce backpressure on the socket to the daemon
        pipc::sd::Runtime::GetInstance().sdSync(true);
    }

    /**
     * @brief SecOC override by data id.
     *
     */
    void overrideByDataId(uint16_t dataID, OverrideStatus overrideStatus, uint8_t numberOfMessagesToOverride)
    {
        for (auto i = eventPublisherDelegates_.begin(); i != eventPublisherDelegates_.end(); ++i)
        {
            if (i->getDataID() == dataID)
            {
                i->overrideStatus(overrideStatus, numberOfMessagesToOverride);
            }
        }
    }

    /**
     * @brief SecOC override by freshness id.
     *
     */
    void overrideByFreshnessId(uint16_t freshnessID, OverrideStatus overrideStatus, uint8_t numberOfMessagesToOverride)
    {
        for (auto i = eventPublisherDelegates_.begin(); i != eventPublisherDelegates_.end(); ++i)
        {
            if (i->getFreshnessID() == freshnessID)
            {
                i->overrideStatus(overrideStatus, numberOfMessagesToOverride);
            }
        }
    }

private:
    /** @brief List of event publisher delegates. */
    std::list<EventPublisherDelegate> eventPublisherDelegates_{};
    /** @brief List of method server delegates. */
    std::list<MethodServerDelegate> methodServerDelegates_{};
    /** @brief List of method server f&f delegates. */
    std::list<MethodServerFireForgetDelegate> methodServerFireAndForgetDelegates_{};
    /** @brief List of method server f&f delegates with void input. */
    std::list<MethodServerFireForgetVoidDelegate> methodServerFireForgetVoidDelegates_{};
    /** @brief List of field publisher delegates. */
    std::list<FieldNotifierDelegate> fieldPublisherDelegates_{};
};

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_SKELETONDELEGATE_HPP
