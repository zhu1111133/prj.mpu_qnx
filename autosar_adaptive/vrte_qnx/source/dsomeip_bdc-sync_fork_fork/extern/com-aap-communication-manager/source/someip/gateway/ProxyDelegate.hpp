/// @copyright : 2022 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#ifndef COM_SOMEIP_PROXYDELEGATE_HPP
#define COM_SOMEIP_PROXYDELEGATE_HPP

#include "EventSubscriberDelegate.hpp"
#include "FieldSubscriberDelegate.hpp"
#include "MethodClientDelegate.hpp"
#include "MethodClientFireForgetDelegate.hpp"
#include "MethodClientFireForgetVoidDelegate.hpp"

#include <list>
#include <memory>

namespace com
{
namespace someip
{
/**
 * @brief Proxy delegate implementation.
 *
 * A proxy delegate represents a remote proxy instance on the local machine.
 * It contains all events & methods related to the proxy.
 */
class ProxyDelegate final
{
public:
    /** @brief Explicit default constructor to comply to rule of five. */
    ProxyDelegate() = default;

    /** @brief Copy constructor not allowed. */
    ProxyDelegate(const ProxyDelegate&) = delete;

    /** @brief Move constructor not allowed. */
    ProxyDelegate(ProxyDelegate&&) = delete;

    /** @brief Destructor. */
    ~ProxyDelegate()
    {
        for (auto& item : eventSubscriberDelegates_)
        {
            item.deinit();
        }
        for (auto& item : methodClientDelegates_)
        {
            item.deinit();
        }
        for (auto& item : methodClientFFDelegates_)
        {
            item.deinit();
        }
        for (auto& item : methodClientFFVoidDelegates_)
        {
            item.deinit();
        }
        for (auto& item : fieldSubscriberDelegates_)
        {
            item.deinit();
        }
        // Thread sync to ensure the components are no longer accessed in other threads
        pipc::sd::Runtime::GetInstance().threadSync();
    }

    /** @brief Copy assignment operator not allowed. */
    ProxyDelegate& operator=(const ProxyDelegate&) = delete;

    /** @brief Move assignment operator not allowed. */
    ProxyDelegate& operator=(ProxyDelegate&&) = delete;

    /**
     * @brief Create the delegate components.
     *
     * @param serviceDefinition The definition of the service instance.
     * @param runtime The some/ip runtime.
     */
    void createDelegates(const ServiceDefinition& serviceDefinition, Runtime& runtime)
    {
        PipcProviderId baseProviderId{serviceDefinition.getServiceID(),
                                      serviceDefinition.getInstanceID(),
                                      static_cast<uint16_t>(0),
                                      serviceDefinition.getMajorVersion()};

        for (auto& event : serviceDefinition.getEventDefinitions())
        {
            eventSubscriberDelegates_.emplace_back(baseProviderId, event, runtime);
        }

        for (auto& method : serviceDefinition.getMethodDefinitions())
        {
            if (method.isFireAndForget)
            {
                if (method.requestSerializationSize > 0UL)
                {
                    methodClientFFDelegates_.emplace_back(baseProviderId,
                                                          method.requestSerializationSize,
                                                          method.maxSlots,
                                                          method.methodId,
                                                          runtime);
                }
                else
                {
                    methodClientFFVoidDelegates_.emplace_back(baseProviderId, method.methodId, runtime);
                }
            }
            else
            {
                methodClientDelegates_.emplace_back(baseProviderId,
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
                fieldSubscriberDelegates_.emplace_back(baseProviderId, field, runtime);
            }
            if (field.hasSetter())
            {
                methodClientDelegates_.emplace_back(baseProviderId,
                                                    field.serializationSize,
                                                    field.serializationSize,
                                                    field.maxSlots,
                                                    field.fieldSetterId,
                                                    runtime);
            }
            if (field.hasGetter())
            {
                methodClientDelegates_.emplace_back(baseProviderId,
                                                    field.serializationSize,
                                                    field.serializationSize,
                                                    field.maxSlots,
                                                    field.fieldGetterId,
                                                    runtime);
            }
        }
    }

private:
    /** @brief List of event subscriber delegates. */
    std::list<EventSubscriberDelegate> eventSubscriberDelegates_{};
    /** @brief List of method client delegates. */
    std::list<MethodClientDelegate> methodClientDelegates_{};
    /** @brief List of method client fire and forget delegates. */
    std::list<MethodClientFireForgetDelegate> methodClientFFDelegates_{};
    /** @brief List of method client fire and forget delegates with void input. */
    std::list<MethodClientFireForgetVoidDelegate> methodClientFFVoidDelegates_{};
    /** @brief List of field subscriber delegates. */
    std::list<FieldSubscriberDelegate> fieldSubscriberDelegates_{};
};

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_PROXYDELEGATE_HPP
