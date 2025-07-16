/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_RUNTIME_HPP
#define COM_SOMEIP_RUNTIME_HPP

#include "mocks/com/someip/Mock_Runtime.hpp"

namespace com
{
namespace someip
{
namespace testing
{
static Mock_Runtime* MockRuntime;
}

inline namespace mockin_static
{
class Runtime
{
public:
    bool isValid()
    {
        return testing::MockRuntime->isValid();
    }

    void offerService(ServiceId serviceId, InstanceId instanceId)
    {
        return testing::MockRuntime->offerService(serviceId, instanceId);
    }

    void stopOfferService(ServiceId serviceId, InstanceId instanceId)
    {
        return testing::MockRuntime->stopOfferService(serviceId, instanceId);
    }

    void registerAvailabilityHandler(const AvailabilityHandler& availabilityHandler,
                                     ServiceId serviceId,
                                     InstanceId instanceId)
    {
        return testing::MockRuntime->registerAvailabilityHandler(availabilityHandler, serviceId, instanceId);
    }

    bool registerEventSubscriber(ServiceId serviceId,
                                 InstanceId instanceId,
                                 EventId eventId,
                                 const ara::core::Vector<EventGroupId>& eventGroups,
                                 const SubscriptionStateHandler& subscriptionStateHandler,
                                 const MessageHandler& messageHandler)
    {
        return testing::MockRuntime->registerEventSubscriber(serviceId,
                                                             instanceId,
                                                             eventId,
                                                             eventGroups,
                                                             subscriptionStateHandler,
                                                             messageHandler);
    }

    void registerMessageHandler(ServiceId serviceId,
                                InstanceId instanceId,
                                MethodId methodId,
                                const MessageHandler messageHandler)
    {
        testing::MockRuntime->registerMessageHandler(serviceId, instanceId, methodId, messageHandler);
    }

    void unregisterEventSubscriber(ServiceId serviceId,
                                   InstanceId instanceId,
                                   EventId eventId,
                                   const ara::core::Vector<EventGroupId>& eventGroups)
    {
        return testing::MockRuntime->unregisterEventSubscriber(serviceId, instanceId, eventId, eventGroups);
    }

    void unregisterMessageHandler(ServiceId serviceId, InstanceId instanceId, MethodId methodId)
    {
        testing::MockRuntime->unregisterMessageHandler(serviceId, instanceId, methodId);
    }

    void subscribe(ServiceId serviceId,
                   InstanceId instanceId,
                   EventId eventId,
                   const ara::core::Vector<EventGroupId>& eventGroups)
    {
        return testing::MockRuntime->subscribe(serviceId, instanceId, eventId, eventGroups);
    }

    void unsubscribe(ServiceId serviceId,
                     InstanceId instanceId,
                     EventId eventId,
                     const ara::core::Vector<EventGroupId>& eventGroups)
    {
        return testing::MockRuntime->subscribe(serviceId, instanceId, eventId, eventGroups);
    }

    void sendEvent(ServiceId serviceId,
                   InstanceId instanceId,
                   EventId eventId,
                   const utils::const_array_ref<uint8_t>& data)
    {
        return testing::MockRuntime->sendEvent(serviceId, instanceId, eventId, data);
    }

    void sendS2SEvent(ServiceId serviceId,
                      InstanceId instanceId,
                      EventId eventId,
                      const utils::const_array_ref<uint8_t>& data)
    {
        return testing::MockRuntime->sendS2SEvent(serviceId, instanceId, eventId, data);
    }

    Result<RequestId> sendMethodRequest(ServiceId serviceId,
                                        InstanceId instanceId,
                                        MethodId methodId,
                                        bool fireForget,
                                        const utils::const_array_ref<uint8_t>& data)
    {
        return testing::MockRuntime->sendMethodRequest(serviceId, instanceId, methodId, fireForget, data);
    }

    void sendMethodReply(ServiceId serviceId,
                         InstanceId instanceId,
                         MethodId methodId,
                         RequestId requestId,
                         ReturnCode code,
                         const utils::const_array_ref<uint8_t>& data)
    {
        testing::MockRuntime->sendMethodReply(serviceId, instanceId, methodId, requestId, code, data);
    }
};

} // namespace mockin_static
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_RUNTIME_HPP
