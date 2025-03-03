#ifndef SOMEIP_MOCK_SOMEIPMOCKSERVER_HPP
#define SOMEIP_MOCK_SOMEIPMOCKSERVER_HPP

#include "ClientMsgs.hpp"
#include "Defines.hpp"
#include "MessageImpl.hpp"
#include "ServerMsgs.hpp"
#include "com-someip/handler_types.h"
#include "com-someip/message.h"
#include "pipc/pimp/Socket.hpp"

#include <list>
#include <map>
#include <thread>

namespace someip_mock
{
/**
 * @brief SomeipMock used on the gateway side in order to receive triggers and send notifications to the client.
 */
class SomeipMockServer
{
public:
    using AvailabilityHandlerKey      = std::tuple<service_id_t, instance_id_t, major_version_t, minor_version_t>;
    using SubscriptionstateHandlerKey = std::tuple<service_id_t, instance_id_t, major_version_t, event_id_t>;
    using MessageHandlerKey           = std::tuple<service_id_t, instance_id_t, major_version_t, method_id_t>;

    /**
     * @brief Construct a new Someip Mock Server object
     */
    SomeipMockServer()
    {
        if (socket_.create(SOCKET_NAME) != pipc::ReturnCode::kOk)
        {
            std::cout << "Failed to create mock socket" << std::endl;
            std::abort();
        }

        thread_ = std::move(std::thread([&]() { run(); }));
    }

    /**
     * @brief Destroy the Someip Mock Server object
     */
    ~SomeipMockServer()
    {
        stopThread_ = true;
        socket_.notifySelf();
        thread_.join();
    }

    /**
     * @brief Function called by someip 'send_message'. It will send a SendMessageNotification to the client.
     */
    void sendMessageNotification(ara::com::someip::message& someipMsg)
    {
        MessageImpl* msgImpl = dynamic_cast<MessageImpl*>(&someipMsg);
        ServerMsgs::SendMessageNotification notif;
        notif.header = msgImpl->getFullHeader();
        auto payload = msgImpl->get_payload();
        for (uint16_t i = 0; i < payload.size(); i++)
        {
            notif.payload[i] = payload[i];
        }
        ServerMsg msg;
        msg.emplace(notif);
        socket_.trySend(msg);
    }

    /**
     * @brief Function called by someip 'offer_service'. It will send a OfferServiceNotification to the client.
     */
    void offerServiceNotification(service_id_t serviceId,
                                  instance_id_t instanceId,
                                  major_version_t majorVersion,
                                  minor_version_t minorVersion)
    {
        sendMsg<ServerMsgs::OfferServiceNotification>(serviceId, instanceId, majorVersion, minorVersion);
    }

    /**
     * @brief Function called by someip 'stop_offer_service'. It will send a StopOfferServiceNotification to the client.
     */
    void stopOfferServiceNotification(service_id_t serviceId,
                                      instance_id_t instanceId,
                                      major_version_t majorVersion,
                                      minor_version_t minorVersion)
    {
        sendMsg<ServerMsgs::StopOfferServiceNotification>(serviceId, instanceId, majorVersion, minorVersion);
    }

    /**
     * @brief Function called by someip 'register_availability_handler'.
     */
    void registerAvailabilityHandler(service_id_t serviceId,
                                     instance_id_t instanceId,
                                     const availability_handler_t& handler,
                                     major_version_t major,
                                     minor_version_t minor)
    {
        std::list<ClientMsgs::ServiceAvailabilityTrigger> availabilityTriggers;
        {
            std::lock_guard<std::mutex> lock(mapMutex_);
            AvailabilityHandlerKey key{serviceId, instanceId, major, minor};
            availabilityHandlers_[key] = handler;
            for (auto it = availabilityTriggers_.begin(); it != availabilityTriggers_.end();)
            {
                if (it->serviceId == serviceId && it->instanceId == instanceId && it->majorVersion == major
                    && it->minorVersion == minor)
                {
                    availabilityTriggers.push_back(*it);
                    it = availabilityTriggers_.erase(it);
                }
                else
                {
                    it++;
                }
            }
        }
        while (!availabilityTriggers.empty())
        {
            auto& frontElement = availabilityTriggers.front();
            handler(frontElement.serviceId,
                    frontElement.instanceId,
                    frontElement.majorVersion,
                    frontElement.minorVersion,
                    frontElement.availability,
                    false);
            availabilityTriggers.pop_front();
        }
    }

    /**
     * @brief Function called by someip 'unregister_availability_handler'.
     */
    void unregisterAvailabilityHandler(service_id_t serviceId,
                                       instance_id_t instanceId,
                                       major_version_t major,
                                       minor_version_t minor)
    {
        std::lock_guard<std::mutex> lock(mapMutex_);
        AvailabilityHandlerKey key{serviceId, instanceId, major, minor};
        availabilityHandlers_.erase(key);
    }

    /**
     * @brief Function called by someip 'subscribe'. It will send a SubscribeNotification to the client.
     */
    void subscribeNotification(service_id_t serviceId,
                               instance_id_t instanceId,
                               major_version_t major,
                               event_id_t eventId)
    {
        callSubscriptionStateHandler(subscriptionTriggers_, serviceId, instanceId, major, eventId);
        sendMsg<ServerMsgs::SubscribeNotification>(serviceId, instanceId, major, eventId);
    }

    /**
     * @brief Function called by someip 'unsubscribe'. It will send a UnsubscribeNotification to the client.
     */
    void unsubscribeNotification(service_id_t serviceId,
                                 instance_id_t instanceId,
                                 event_id_t eventId,
                                 major_version_t major)
    {
        callSubscriptionStateHandler(unsubscriptionTriggers_, serviceId, instanceId, major, eventId);
        sendMsg<ServerMsgs::UnsubscribeNotification>(serviceId, instanceId, eventId, major);
    }

    /**
     * @brief Function called by someip 'register_subscriptionstate_handler'.
     */
    void registerSubscriptionstateHandler(service_id_t serviceId,
                                          instance_id_t instanceId,
                                          major_version_t major,
                                          event_id_t eventId,
                                          const sub_state_handler_t& handler)
    {
        std::lock_guard<std::mutex> lock(mapMutex_);
        SubscriptionstateHandlerKey key{serviceId, instanceId, major, eventId};
        subscriptionstateHandlers_[key] = handler;
    }

    /**
     * @brief Function called by someip 'unregister_subscriptionstate_handler'.
     */
    void unregisterSubscriptionstateHandler(service_id_t serviceId,
                                            instance_id_t instanceId,
                                            major_version_t major,
                                            event_id_t eventId)
    {
        std::lock_guard<std::mutex> lock(mapMutex_);
        SubscriptionstateHandlerKey key{serviceId, instanceId, major, eventId};
        subscriptionstateHandlers_.erase(key);
    }

    /**
     * @brief Function called by someip 'register_message_handler'.
     */
    void registerMessageHandler(service_id_t serviceId,
                                instance_id_t instanceId,
                                major_version_t major,
                                method_id_t methodId,
                                const message_handler_t& messageHandler)
    {
        std::lock_guard<std::mutex> lock(mapMutex_);
        MessageHandlerKey key{serviceId, instanceId, major, methodId};
        messageHandlers_[key] = messageHandler;
    }

    /**
     * @brief Function called by someip 'unregister_message_handler'.
     */
    void unregisterMessageHandler(service_id_t serviceId,
                                  instance_id_t instanceId,
                                  major_version_t major,
                                  method_id_t methodId)
    {
        std::lock_guard<std::mutex> lock(mapMutex_);
        MessageHandlerKey key{serviceId, instanceId, major, methodId};
        messageHandlers_.erase(key);
    }

private:
    /**
     * @brief Template function to send notifications to the client.
     */
    template<typename NotifType, typename... Args>
    void sendMsg(const Args&... args)
    {
        NotifType notif{args...};
        ServerMsg msg;
        msg.emplace(notif);
        socket_.trySend(msg);
    }

    /**
     * @brief Function that is listening for triggers from the client.
     */
    void run()
    {
        while (!stopThread_)
        {
            socket_.wait();
            ClientMsg msg;
            if (socket_.tryReceive(msg) != pipc::ReturnCode::kOk)
            {
                continue;
            }

            switch (msg.index())
            {
            case ClientMsgs::kServiceAvailabilityTrigger:
                handleServiceAvailabilityTrigger(msg);
                break;
            case ClientMsgs::kSubscriptionStateTrigger:
                handleSubscriptionStateTrigger(msg);
                break;
            case ClientMsgs::kMessageTrigger:
                handleMessageTrigger(msg);
                break;
            default:
                break;
            }
        }
    }

    /**
     * @brief Function that handles ServiceAvailabilityTrigger from the client.
     */
    void handleServiceAvailabilityTrigger(ClientMsg& msg)
    {
        auto notif = msg.get<ClientMsgs::ServiceAvailabilityTrigger>();
        AvailabilityHandlerKey key{notif.serviceId, notif.instanceId, notif.majorVersion, notif.minorVersion};
        availability_handler_t handler;
        {
            std::lock_guard<std::mutex> lock(mapMutex_);
            auto handlerIt = availabilityHandlers_.find(key);
            if (handlerIt == availabilityHandlers_.end())
            {
                availabilityTriggers_.push_back(notif);
                return;
            }
            handler = handlerIt->second;
        }
        handler(notif.serviceId, notif.instanceId, notif.majorVersion, notif.minorVersion, notif.availability, false);
    }

    /**
     * @brief Function that handles SubscriptionStateTrigger from the client.
     */
    void handleSubscriptionStateTrigger(ClientMsg& msg)
    {
        auto notif = msg.get<ClientMsgs::SubscriptionStateTrigger>();
        SubscriptionstateHandlerKey key{notif.serviceId, notif.instanceId, notif.major, notif.eventId};
        sub_state_handler_t handler;
        {
            std::lock_guard<std::mutex> lock(mapMutex_);
            auto handlerIt = subscriptionstateHandlers_.find(key);
            if (handlerIt == subscriptionstateHandlers_.end())
            {
                if (notif.subscribed)
                {
                    subscriptionTriggers_.push_back(notif);
                }
                else
                {
                    unsubscriptionTriggers_.push_back(notif);
                }
                return;
            }
            handler = handlerIt->second;
        }
        handler(notif.serviceId, notif.instanceId, notif.major, notif.eventId, notif.subscribed);
    }

    /**
     * @brief Function that handles MessageTrigger from the client.
     */
    void handleMessageTrigger(ClientMsg& msg)
    {
        auto notif   = msg.get<ClientMsgs::MessageTrigger>();
        auto header  = notif.header;
        auto payload = notif.payload;
        MessageHandlerKey key{header.serviceId, header.instanceId, header.interfaceVersion, header.methodId};
        message_handler_t handler;
        {
            std::lock_guard<std::mutex> lock(mapMutex_);
            auto handlerIt = messageHandlers_.find(key);
            if (handlerIt == messageHandlers_.end())
            {
                return;
            }
            handler = handlerIt->second;
        }

        auto message = std::make_shared<MessageImpl>();
        message->set_service_id(header.serviceId);
        message->set_instance_id(header.instanceId);
        message->set_method_id(header.methodId);
        message->set_interface_version(header.interfaceVersion);
        message->set_protocol_version(header.protocolVersion);
        message->set_message_type(header.messageType);
        message->set_return_code(header.returnCode);
        message->set_length(header.length);
        message->set_payload(std::vector<uint8_t>{payload.begin(), payload.begin() + header.length});

        handler(message);
    }

    /**
     * @brief Helper function to call the subscriptionStateHandler on .subscribe() or .unsubscribe().
     */
    void callSubscriptionStateHandler(std::list<ClientMsgs::SubscriptionStateTrigger>& subscriptionStateTriggers,
                                      service_id_t serviceId,
                                      instance_id_t instanceId,
                                      major_version_t major,
                                      event_id_t eventId)
    {
        std::list<ClientMsgs::SubscriptionStateTrigger> subscriptionTriggers;
        SubscriptionstateHandlerKey key{serviceId, instanceId, major, eventId};
        sub_state_handler_t handler;
        {
            std::lock_guard<std::mutex> lock(mapMutex_);
            auto handlerIt = subscriptionstateHandlers_.find(key);
            if (handlerIt == subscriptionstateHandlers_.end())
            {
                return;
            }
            for (auto it = subscriptionStateTriggers.begin(); it != subscriptionStateTriggers.end();)
            {
                if (it->serviceId == serviceId && it->instanceId == instanceId && it->major == major
                    && it->eventId == eventId)
                {
                    subscriptionTriggers.push_back(*it);
                    it = subscriptionStateTriggers.erase(it);
                }
                else
                {
                    it++;
                }
            }
            handler = handlerIt->second;
        }
        while (!subscriptionTriggers.empty())
        {
            auto& frontElement = subscriptionTriggers.front();
            handler(frontElement.serviceId,
                    frontElement.instanceId,
                    frontElement.major,
                    frontElement.eventId,
                    frontElement.subscribed);
            subscriptionTriggers.pop_front();
        }
    }

    /** @brief Socket used to communicate with the client. */
    pipc::pimp::Socket<MAX_SAMPLE_SIZE, MAX_SOCKET_MESSAGES, true> socket_;
    /** @brief Mutex used to protect map access. */
    std::mutex mapMutex_;
    /** @brief Map that contains the availability handlers. */
    std::map<AvailabilityHandlerKey, availability_handler_t> availabilityHandlers_;
    /** @brief Map that contains the subscription state handlers. */
    std::map<SubscriptionstateHandlerKey, sub_state_handler_t> subscriptionstateHandlers_;
    /** @brief Map that contains the message handlers. */
    std::map<MessageHandlerKey, message_handler_t> messageHandlers_;
    /** @brief List of availability triggers. */
    std::list<ClientMsgs::ServiceAvailabilityTrigger> availabilityTriggers_;
    /** @brief List of subscription triggers. */
    std::list<ClientMsgs::SubscriptionStateTrigger> subscriptionTriggers_;
    /** @brief List of unsubscription triggers. */
    std::list<ClientMsgs::SubscriptionStateTrigger> unsubscriptionTriggers_;
    /** @brief Thread used to listen on the socket. */
    std::thread thread_;
    /** @brief Flag to signal thread stop. */
    std::atomic_bool stopThread_{false};
};
} // namespace someip_mock

#endif
