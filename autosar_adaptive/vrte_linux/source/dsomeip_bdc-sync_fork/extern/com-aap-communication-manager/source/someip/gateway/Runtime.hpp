/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_RUNTIME_HPP
#define COM_SOMEIP_RUNTIME_HPP

#include "FlatCfgReader.hpp"
#include "Types.hpp"
#include "com-someip/application.h"
#include "com-someip/runtime_manager.h"
#include "com/Types.hpp"
#include "utils/array_ref.hpp"

namespace com
{
namespace someip
{
class Runtime
{
public:
    /** @brief Constructor. */
    Runtime();

    /** @brief Destructor. */
    ~Runtime();

    bool isValid() const
    {
        return isValid_;
    }

    /**
     * @brief Start offering a service externally.
     *
     * @param serviceId
     * @param majorVer
     * @param minorVer
     * @param instanceId
     */
    void offerService(ServiceId serviceId, MajorVersion majorVer, MinorVersion minorVer, InstanceId instanceId);

    /**
     * @brief Stop offering a service externally.
     *
     * @param serviceId
     * @param majorVer
     * @param minorVer
     * @param instanceId
     */
    void stopOfferService(ServiceId serviceId, MajorVersion majorVer, MinorVersion minorVer, InstanceId instanceId);

    /**
     * @brief Register a handler for getting availability updates.
     *
     * @param handler
     * @param serviceId
     * @param majorVer
     * @param minorVer
     * @param instanceId
     * @param minimumMinorVersionFlag
     */
    void registerAvailabilityHandler(const AvailabilityHandler& handler,
                                     ServiceId serviceId,
                                     MajorVersion majorVer,
                                     MinorVersion minorVer,
                                     InstanceId instanceId,
                                     bool minimumMinorVersionFlag);

    /**
     * @brief Register an event subscriber on the network.
     *
     * @param serviceId
     * @param majorVer
     * @param instanceId
     * @param eventId
     * @param subscriptionStateHandler
     * @param messageHandler
     */
    bool registerEventSubscriber(ServiceId serviceId,
                                 MajorVersion majorVer,
                                 InstanceId instanceId,
                                 EventId eventId,
                                 const SubscriptionStateHandler& subscriptionStateHandler,
                                 const MessageHandler& messageHandler);

    /**
     * @brief Unregister an event subscriber on the network.
     *
     * @param serviceId
     * @param majorVer
     * @param instanceId
     * @param eventId
     */
    void unregisterEventSubscriber(ServiceId serviceId, MajorVersion majorVer, InstanceId instanceId, EventId eventId);

    /**
     * @brief Register a message handler on the network.
     *
     * @param serviceId
     * @param majorVer
     * @param instanceId
     * @param methodId
     * @param messageHandler
     *
     * @todo
     * Currently the interface of the some/ip message is exposed.
     * Refactor MessageHandler signature to get a payload and a requestId instead of a some/ip message.
     */
    void registerMessageHandler(ServiceId serviceId,
                                MajorVersion majorVer,
                                InstanceId instanceId,
                                MethodId methodId,
                                const MessageHandler& messageHandler);

    /**
     * @brief Unregister a message handler.
     *
     * @param serviceId
     * @param majorVer
     * @param instanceId
     * @param methodId
     */
    void unregisterMessageHandler(ServiceId serviceId, MajorVersion majorVer, InstanceId instanceId, MethodId methodId);

    /**
     * @brief Subscribe to an event on the network.
     *
     * @param serviceId
     * @param majorVer
     * @param instanceId
     * @param eventId
     */
    void subscribe(ServiceId serviceId, MajorVersion majorVer, InstanceId instanceId, EventId eventId);

    /**
     * @brief Unsubscribe from an event on the network.
     *
     * @param serviceId
     * @param majorVer
     * @param instanceId
     * @param eventId
     */
    void unsubscribe(ServiceId serviceId, MajorVersion majorVer, InstanceId instanceId, EventId eventId);

    /**
     * @brief Send an event.
     *
     * @param serviceId
     * @param majorVer
     * @param instanceId
     * @param eventId
     * @param data
     */
    void sendEvent(ServiceId serviceId,
                   MajorVersion majorVer,
                   InstanceId instanceId,
                   EventId eventId,
                   const utils::const_array_ref<uint8_t>& data);

    /**
     * @brief Send a S2S event.
     *
     * @param serviceId
     * @param majorVer
     * @param instanceId
     * @param eventId
     * @param data
     */
    void sendS2SEvent(ServiceId serviceId,
                      MajorVersion majorVer,
                      InstanceId instanceId,
                      EventId eventId,
                      const utils::const_array_ref<uint8_t>& data);

    /**
     * @brief Send a method request to the network.
     *
     * @param serviceId
     * @param majorVer
     * @param instanceId
     * @param methodId
     * @param fireForget
     * @param data
     * @return Result<RequestId>
     */
    Result<RequestId> sendMethodRequest(ServiceId serviceId,
                                        MajorVersion majorVer,
                                        InstanceId instanceId,
                                        MethodId methodId,
                                        bool fireForget,
                                        const utils::const_array_ref<uint8_t>& data);

    /**
     * @brief Take over a message of a previous method request and send a reply with the given data.
     *
     * @param serviceId
     * @param majorVer
     * @param instanceId
     * @param methodId
     * @param requestId
     * @param code
     * @param data
     */
    void sendMethodReply(ServiceId serviceId,
                         MajorVersion majorVer,
                         InstanceId instanceId,
                         MethodId methodId,
                         RequestId requestId,
                         ReturnCode code,
                         const utils::const_array_ref<uint8_t>& data);

private:
    /**
     * @brief Some/Ip runtime manager.
     *
     * Seems to be used to create one app for the gateway and then for creating messages.
     */
    ara::com::someip::runtime_manager runtimeManager_;
    /**
     * @brief Some/Ip app interface.
     *
     * Used to communicate to the some/ip lib.
     */
    std::shared_ptr<ara::com::someip::application> app_;
    /** @brief Flag to check whether the some/ip runtime is functional. */
    bool isValid_;
};

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_RUNTIME_HPP
