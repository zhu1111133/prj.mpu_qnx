/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "Runtime.hpp"

#include "binding/SomeipHeaderGen.hpp"
#include "someip/logger/someip_log.hpp"

using Logger = com::someip::Logger;

namespace com
{
namespace someip
{
static const char* kProcessId                 = "/COMSIPGATEWAY";
static constexpr uint16_t kBaseEventId        = 0x8000U;
static constexpr uint16_t kSomeIpHeaderLength = 8U;

Runtime::Runtime() : isValid_(false)
{
    // We need both configs available for the some/ip runtime to work
    auto someIpConfigPath = getenv("DSOMEIP_CONFIGURATION");
    if (someIpConfigPath == nullptr)
    {
        Logger::GetInstance().LogError() << "Envvar DSOMEIP_CONFIGURATION does not exist.";
        return;
    }

    app_ = runtimeManager_.create_application(kProcessId);
    if (app_)
    {
        isValid_ = true;
        app_->init();
        app_->start();
    }
}

Runtime::~Runtime()
{
    if (app_)
    {
        app_->stop();
        runtimeManager_.delete_application(kProcessId);
    }
}

void Runtime::offerService(ServiceId serviceId, MajorVersion majorVer, MinorVersion minorVer, InstanceId instanceId)
{
    app_->offer_service(serviceId, instanceId, majorVer, minorVer);
}

void Runtime::stopOfferService(ServiceId serviceId, MajorVersion majorVer, MinorVersion minorVer, InstanceId instanceId)
{
    app_->stop_offer_service(serviceId, instanceId, majorVer, minorVer);
}

void Runtime::registerAvailabilityHandler(const AvailabilityHandler& handler,
                                          ServiceId serviceId,
                                          MajorVersion majorVer,
                                          MinorVersion minorVer,
                                          InstanceId instanceId,
                                          bool minimumMinorVersionFlag)
{
    // Use a wrapper to remove unused parameters,
    // this makes the public API of the some/ip runtime easier to understand
    auto wrapper = [handler](ServiceId serviceId,
                             InstanceId instanceId,
                             MajorVersion majorVer,
                             MinorVersion minorVer,
                             bool available,
                             bool) { handler(serviceId, majorVer, minorVer, instanceId, available); };

    app_->register_availability_handler(serviceId, instanceId, wrapper, majorVer, minorVer, minimumMinorVersionFlag);
}

bool Runtime::registerEventSubscriber(ServiceId serviceId,
                                      MajorVersion majorVer,
                                      InstanceId instanceId,
                                      EventId eventId,
                                      const SubscriptionStateHandler& subscriptionStateHandler,
                                      const MessageHandler& messageHandler)
{
    Logger::GetInstance().LogDebug() << "SOMEIPRuntime::registerEventSubscriber: " << serviceId << ":" << instanceId
                                     << ":" << eventId;

    const ara::com::someip::event_t sipEventId = static_cast<ara::com::someip::event_t>(eventId | kBaseEventId);

    auto subscriptionStateWrapper =
        [subscriptionStateHandler](ServiceId, InstanceId, MajorVersion, EventId, bool subscribed) {
            subscriptionStateHandler(subscribed);
        };

    app_->register_subscriptionstate_handler(serviceId, instanceId, majorVer, sipEventId, subscriptionStateWrapper);

    app_->register_message_handler(serviceId, instanceId, majorVer, sipEventId, messageHandler);

    return true;
}

void Runtime::unregisterEventSubscriber(ServiceId serviceId,
                                        MajorVersion majorVer,
                                        InstanceId instanceId,
                                        EventId eventId)
{
    const ara::com::someip::event_t sipEventId = static_cast<ara::com::someip::event_t>(eventId | kBaseEventId);

    app_->unregister_subscriptionstate_handler(serviceId, instanceId, majorVer, sipEventId);

    app_->unregister_message_handler(serviceId, instanceId, majorVer, sipEventId);
}

void Runtime::registerMessageHandler(ServiceId serviceId,
                                     MajorVersion majorVer,
                                     InstanceId instanceId,
                                     MethodId methodId,
                                     const MessageHandler& messageHandler)
{
    app_->register_message_handler(serviceId, instanceId, majorVer, methodId, messageHandler);
}

void Runtime::unregisterMessageHandler(ServiceId serviceId,
                                       MajorVersion majorVer,
                                       InstanceId instanceId,
                                       MethodId methodId)
{
    app_->unregister_message_handler(serviceId, instanceId, majorVer, methodId);
}

void Runtime::subscribe(ServiceId serviceId, MajorVersion majorVer, InstanceId instanceId, EventId eventId)
{
    Logger::GetInstance().LogDebug() << "SOMEIPRuntime::Subscribe: " << serviceId << ":" << instanceId << ":"
                                     << eventId;

    const ara::com::someip::event_t sipEventId = static_cast<ara::com::someip::event_t>(eventId | kBaseEventId);

    app_->subscribe(serviceId, instanceId, majorVer, sipEventId);
}

void Runtime::unsubscribe(ServiceId serviceId, MajorVersion majorVer, InstanceId instanceId, EventId eventId)
{
    Logger::GetInstance().LogDebug() << "SOMEIPRuntime::Unsubscribe: " << serviceId << ":" << instanceId << ":"
                                     << eventId;

    const ara::com::someip::event_t sipEventId = static_cast<ara::com::someip::event_t>(eventId | kBaseEventId);

    app_->unsubscribe(serviceId, instanceId, sipEventId, majorVer);
}

void Runtime::sendEvent(ServiceId serviceId,
                        MajorVersion,
                        InstanceId instanceId,
                        EventId eventId,
                        const utils::const_array_ref<uint8_t>& data)
{
    std::shared_ptr<ara::com::someip::message> msg = runtimeManager_.create_message();
    if (msg)
    {
        auto sipEventId = static_cast<EventId>(eventId | kBaseEventId);
        msg->set_service_id(serviceId);
        msg->set_instance_id(instanceId);
        msg->set_event_id(sipEventId);
        // TODO: Do we need this?
        // msg->set_method_id(eventId);

        // Need to copy data without someip header
        // TODO: The someip lib needs a vector, so we have to copy although we don't need it
        ara::core::Vector<uint8_t> payload{data.begin() + com::binding::SomeipHeaderGen::HEADER_SIZE, data.end()};
        msg->set_length(static_cast<ara::com::someip::length_t>(data.size()));
        msg->set_payload(std::move(payload));

        ara::com::someip::client_t clientId = static_cast<uint16_t>(
            data[com::binding::SomeipHeaderGen::CLIENT_ID_INDEX_H] << 8
            | data[com::binding::SomeipHeaderGen::CLIENT_ID_INDEX_L]);
        msg->set_client_id(clientId);

        msg->set_interface_version(data[com::binding::SomeipHeaderGen::INTERFACE_INDEX]);
        msg->set_protocol_version(data[com::binding::SomeipHeaderGen::PROTOCOL_INDEX]);
        msg->set_message_type(
            static_cast<ara::com::someip::e_message_type>(data[com::binding::SomeipHeaderGen::MESSAGE_TYPE_INDEX]));
        msg->set_return_code(
            static_cast<ara::com::someip::e_return_code>(data[com::binding::SomeipHeaderGen::RETURN_CODE_INDEX]));

        ara::com::someip::session_id_t sessionId = static_cast<uint16_t>(
            data[com::binding::SomeipHeaderGen::SESSION_ID_INDEX_H] << 8
            | data[com::binding::SomeipHeaderGen::SESSION_ID_INDEX_L]);
        msg->set_session_id(sessionId);

        app_->send_message(msg);
    }
    else
    {
        Logger::GetInstance().LogError() << "SOMEIPRuntime::sendEvent: " << serviceId << ":" << instanceId << ":"
                                         << eventId << ", could not create message.";
    }
}

void Runtime::sendS2SEvent(ServiceId serviceId,
                           MajorVersion majorVer,
                           InstanceId instanceId,
                           EventId eventId,
                           const utils::const_array_ref<uint8_t>& data)
{
    std::shared_ptr<ara::com::someip::message> msg = runtimeManager_.create_message();
    if (msg)
    {
        auto sipEventId = static_cast<EventId>(eventId | kBaseEventId);
        msg->set_service_id(serviceId);
        msg->set_instance_id(instanceId);
        msg->set_event_id(sipEventId);
        msg->set_interface_version(majorVer);
        // TODO: Do we need this?
        // msg->set_method_id(eventId);

        // TODO: The someip lib needs a vector, so we have to copy although we don't need it
        ara::core::Vector<uint8_t> payload{data.begin(), data.end()};
        msg->set_length(static_cast<ara::com::someip::length_t>(data.size()));
        msg->set_payload(std::move(payload));

        app_->send_message(msg);
    }
    else
    {
        Logger::GetInstance().LogError() << "SOMEIPRuntime::sendS2SEvent: " << serviceId << ":" << instanceId << ":"
                                         << eventId << ", could not create message.";
    }
}

auto Runtime::sendMethodRequest(ServiceId serviceId,
                                MajorVersion majorVer,
                                InstanceId instanceId,
                                MethodId methodId,
                                bool fireForget,
                                const utils::const_array_ref<uint8_t>& data) -> Result<RequestId>
{
    using Result = Result<RequestId>;

    if (!app_->is_available(serviceId, instanceId, majorVer, ara::com::someip::ANY_MINOR))
    {
        return Result::FromError(ComErrc::kServiceNotAvailable);
    }

    std::shared_ptr<ara::com::someip::message> msg = runtimeManager_.create_message();
    if (msg)
    {
        msg->set_service_id(serviceId);
        msg->set_instance_id(instanceId);
        msg->set_method_id(methodId);
        msg->set_interface_version(majorVer);
        msg->set_protocol_version(static_cast<uint8_t>(COM_PROTOCOL_VERSION));
        // l_message->set_reliable(use_tcp_);
        if (fireForget)
        {
            msg->set_message_type(ara::com::someip::e_message_type::REQUEST_NO_RETURN);
        }
        else
        {
            msg->set_message_type(ara::com::someip::e_message_type::REQUEST);
        }

        msg->set_return_code(ara::com::someip::e_return_code::E_OK);

        ara::core::Vector<uint8_t> payload{data.begin(), data.end()};
        msg->set_payload(std::move(payload));

        msg->set_length(static_cast<ara::com::someip::length_t>(kSomeIpHeaderLength + data.size()));

        app_->send_message(msg);

        return msg->get_request_id();
    }
    else
    {
        Logger::GetInstance().LogError() << "SOMEIPRuntime::sendMethodRequest: " << serviceId << ":" << instanceId
                                         << ":" << methodId << ", could not create message.";
        return Result::FromError(ComErrc::kSampleAllocationFailure);
    }
}

void Runtime::sendMethodReply(ServiceId serviceId,
                              MajorVersion majorVer,
                              InstanceId instanceId,
                              MethodId methodId,
                              RequestId requestId,
                              ReturnCode code,
                              const utils::const_array_ref<uint8_t>& data)
{
    std::shared_ptr<ara::com::someip::message> msg = runtimeManager_.create_message();
    if (msg)
    {
        msg->set_service_id(serviceId);
        msg->set_instance_id(instanceId);
        msg->set_method_id(methodId);
        msg->set_interface_version(majorVer);
        msg->set_protocol_version(static_cast<uint8_t>(COM_PROTOCOL_VERSION));
        msg->set_message_type(ara::com::someip::e_message_type::RESPONSE);
        msg->set_return_code(code);
        msg->set_request_id(requestId);

        ara::core::Vector<uint8_t> payload;
        if (data.size() > 0UL)
        {
            payload = std::move(ara::core::Vector<uint8_t>{data.begin(), data.end()});
        }
        msg->set_payload(std::move(payload));
        msg->set_length(static_cast<ara::com::someip::length_t>(kSomeIpHeaderLength + data.size()));
        app_->send_message(msg);
    }
    else
    {
        Logger::GetInstance().LogError() << "SOMEIPRuntime::sendMethodReply: " << serviceId << ":" << instanceId << ":"
                                         << methodId << ", could not create message.";
        return;
    }
}

} // namespace someip
} // namespace com
