#ifndef SOMEIP_MOCK_SOMEIPMOCKCLIENT_HPP
#define SOMEIP_MOCK_SOMEIPMOCKCLIENT_HPP

#include "ClientMsgs.hpp"
#include "Defines.hpp"
#include "ServerMsgs.hpp"
#include "pipc/pimp/Socket.hpp"

#include "gmock/gmock.h"
#include <thread>

namespace someip_mock
{
using namespace ::testing;

using SendMessageHandler      = MockFunction<void(const SomeipHeader&, const std::array<uint8_t, 128>&)>;
using OfferServiceHandler     = MockFunction<void(service_id_t, instance_id_t, major_version_t, minor_version_t)>;
using StopOfferServiceHandler = MockFunction<void(service_id_t, instance_id_t, major_version_t, minor_version_t)>;
using SubscribeHandler        = MockFunction<void(service_id_t, instance_id_t, major_version_t, event_id_t)>;
using UnsubscribeHandler      = MockFunction<void(service_id_t, instance_id_t, major_version_t, event_id_t)>;

using namespace std::chrono_literals;

/**
 * @brief SomeipMock used on the client side in order to receive notifications and trigger handlers on the gateway side.
 */
class SomeipMockClient
{
public:
    /**
     * @brief Construct a new Someip Mock Client object.
     */
    SomeipMockClient()
    {
        uint8_t nrTries = 0;
        while (nrTries < 50)
        {
            if (socket_.connect(SOCKET_NAME) == pipc::ReturnCode::kOk)
            {
                break;
            }
            nrTries++;
            std::this_thread::sleep_for(100ms);
        }

        if (nrTries == 50)
        {
            std::cout << "Failed to connect to mock socket" << std::endl;
            std::abort();
        }

        flushSocket();

        thread_ = std::move(std::thread([&]() { run(); }));
    }

    /**
     * @brief Destroy the Someip Mock Client object
     */
    ~SomeipMockClient()
    {
        stopThread_ = true;
        socket_.notifySelf();
        thread_.join();
    }

    /**
     * @brief Sends a trigger to the gateway in order to call the availability handler.
     */
    void triggerServiceAvailabilityChange(service_id_t serviceId,
                                          instance_id_t instanceId,
                                          major_version_t majorVersion,
                                          minor_version_t minorVersion,
                                          bool availability)
    {
        ClientMsgs::ServiceAvailabilityTrigger trigger{serviceId, instanceId, majorVersion, minorVersion, availability};
        ClientMsg msg;
        msg.emplace(trigger);
        socket_.trySend(msg);
    }

    /**
     * @brief Sends a trigger to the gateway in order to call the subscription state handler.
     */
    void triggerSubscriptionStateChange(service_id_t serviceId,
                                        instance_id_t instanceId,
                                        major_version_t major,
                                        event_id_t eventId,
                                        bool subscribed)
    {
        ClientMsgs::SubscriptionStateTrigger trigger{serviceId, instanceId, major, eventId, subscribed};
        ClientMsg msg;
        msg.emplace(trigger);
        socket_.trySend(msg);
    }

    /**
     * @brief Sends a trigger to the gateway in order to call the message handler.
     */
    void triggerMessageReceive(const SomeipHeader& header, const std::array<uint8_t, 128>& payload)
    {
        ClientMsgs::MessageTrigger trigger{header, payload};
        ClientMsg msg;
        msg.emplace(trigger);
        socket_.trySend(msg);
    }

    /** @brief Handler that will be called when someip 'send_message' will be called. */
    SendMessageHandler send_message;
    /** @brief Handler that will be called when someip 'offer_service' will be called. */
    OfferServiceHandler offer_service;
    /** @brief Handler that will be called when someip 'stop_offer_service' will be called. */
    StopOfferServiceHandler stop_offer_service;
    /** @brief Handler that will be called when someip 'subscribe' will be called. */
    SubscribeHandler subscribe;
    /** @brief Handler that will be called when someip 'unsubscribe' will be called. */
    UnsubscribeHandler unsubscribe;

private:
    /**
     * @brief Function that is listening for messages from the gateway.
     */
    void run()
    {
        while (!stopThread_)
        {
            socket_.wait();
            ServerMsg msg;
            if (socket_.tryReceive(msg) != pipc::ReturnCode::kOk)
            {
                continue;
            }

            switch (msg.index())
            {
            case ServerMsgs::kSendMessageNotification:
            {
                auto notif = msg.get<ServerMsgs::SendMessageNotification>();
                send_message.Call(notif.header, notif.payload);
            }
            break;
            case ServerMsgs::kOfferServiceNotification:
            {
                auto notif = msg.get<ServerMsgs::OfferServiceNotification>();
                offer_service.Call(notif.serviceId, notif.instanceId, notif.majorVersion, notif.minorVersion);
            }
            break;
            case ServerMsgs::kStopOfferServiceNotification:
            {
                auto notif = msg.get<ServerMsgs::StopOfferServiceNotification>();
                stop_offer_service.Call(notif.serviceId, notif.instanceId, notif.majorVersion, notif.minorVersion);
            }
            break;
            case ServerMsgs::kSubscribeNotification:
            {
                auto notif = msg.get<ServerMsgs::SubscribeNotification>();
                subscribe.Call(notif.serviceId, notif.instanceId, notif.major, notif.eventId);
            }
            break;
            case ServerMsgs::kUnsubscribeNotification:
            {
                auto notif = msg.get<ServerMsgs::UnsubscribeNotification>();
                unsubscribe.Call(notif.serviceId, notif.instanceId, notif.major, notif.eventId);
            }
            break;
            default:
                break;
            }
        }
    }

    /**
     * @brief Function that cleans the socket before usage.
     */
    void flushSocket()
    {
        while (true)
        {
            ServerMsg msg;
            if (socket_.tryReceive(msg) != pipc::ReturnCode::kOk)
            {
                break;
            }
        }
    }

    /** @brief Socket used to communicate with the gateway. */
    pipc::pimp::Socket<MAX_SAMPLE_SIZE, MAX_SOCKET_MESSAGES, true> socket_;
    /** @brief Thread used to listen on the socket. */
    std::thread thread_;
    /** @brief Flag to signal thread stop. */
    std::atomic_bool stopThread_{false};
};
} // namespace someip_mock

#endif
