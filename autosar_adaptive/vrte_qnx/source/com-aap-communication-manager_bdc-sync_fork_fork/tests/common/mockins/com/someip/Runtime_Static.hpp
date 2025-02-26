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

    void offerService(ServiceId serviceId, MajorVersion majorVer, MinorVersion minorVer, InstanceId instanceId)
    {
        return testing::MockRuntime->offerService(serviceId, majorVer, minorVer, instanceId);
    }

    void stopOfferService(ServiceId serviceId, MajorVersion majorVer, MinorVersion minorVer, InstanceId instanceId)
    {
        return testing::MockRuntime->stopOfferService(serviceId, majorVer, minorVer, instanceId);
    }

    void registerAvailabilityHandler(const AvailabilityHandler& availabilityHandler,
                                     ServiceId serviceId,
                                     MajorVersion majorVer,
                                     MinorVersion minorVer,
                                     InstanceId instanceId,
                                     bool findBehavior)
    {
        return testing::MockRuntime
            ->registerAvailabilityHandler(availabilityHandler, serviceId, majorVer, minorVer, instanceId, findBehavior);
    }

    bool registerEventSubscriber(ServiceId serviceId,
                                 MajorVersion majorVer,
                                 InstanceId instanceId,
                                 EventId eventId,
                                 const SubscriptionStateHandler& subscriptionStateHandler,
                                 const MessageHandler& messageHandler)
    {
        return testing::MockRuntime->registerEventSubscriber(serviceId,
                                                             majorVer,
                                                             instanceId,
                                                             eventId,
                                                             subscriptionStateHandler,
                                                             messageHandler);
    }

    void registerMessageHandler(ServiceId serviceId,
                                MajorVersion majorVer,
                                InstanceId instanceId,
                                MethodId methodId,
                                const MessageHandler messageHandler)
    {
        testing::MockRuntime->registerMessageHandler(serviceId, majorVer, instanceId, methodId, messageHandler);
    }

    void unregisterEventSubscriber(ServiceId serviceId, MajorVersion majorVer, InstanceId instanceId, EventId eventId)
    {
        return testing::MockRuntime->unregisterEventSubscriber(serviceId, majorVer, instanceId, eventId);
    }

    void unregisterMessageHandler(ServiceId serviceId, MajorVersion majorVer, InstanceId instanceId, MethodId methodId)
    {
        testing::MockRuntime->unregisterMessageHandler(serviceId, majorVer, instanceId, methodId);
    }

    void subscribe(ServiceId serviceId, MajorVersion majorVer, InstanceId instanceId, EventId eventId)
    {
        return testing::MockRuntime->subscribe(serviceId, majorVer, instanceId, eventId);
    }

    void unsubscribe(ServiceId serviceId, MajorVersion majorVer, InstanceId instanceId, EventId eventId)
    {
        return testing::MockRuntime->subscribe(serviceId, majorVer, instanceId, eventId);
    }

    void sendEvent(ServiceId serviceId,
                   MajorVersion majorVer,
                   InstanceId instanceId,
                   EventId eventId,
                   const utils::const_array_ref<uint8_t>& data)
    {
        return testing::MockRuntime->sendEvent(serviceId, majorVer, instanceId, eventId, data);
    }

    void sendS2SEvent(ServiceId serviceId,
                      MajorVersion majorVer,
                      InstanceId instanceId,
                      EventId eventId,
                      const utils::const_array_ref<uint8_t>& data)
    {
        return testing::MockRuntime->sendS2SEvent(serviceId, majorVer, instanceId, eventId, data);
    }

    Result<RequestId> sendMethodRequest(ServiceId serviceId,
                                        MajorVersion majorVer,
                                        InstanceId instanceId,
                                        MethodId methodId,
                                        bool fireForget,
                                        const utils::const_array_ref<uint8_t>& data)
    {
        return testing::MockRuntime->sendMethodRequest(serviceId, majorVer, instanceId, methodId, fireForget, data);
    }

    void sendMethodReply(ServiceId serviceId,
                         MajorVersion majorVer,
                         InstanceId instanceId,
                         MethodId methodId,
                         MessageType messageType,
                         RequestId requestId,
                         ReturnCode code,
                         const utils::const_array_ref<uint8_t>& data)
    {
        testing::MockRuntime
            ->sendMethodReply(serviceId, majorVer, instanceId, methodId, messageType, requestId, code, data);
    }
};

} // namespace mockin_static
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_RUNTIME_HPP
