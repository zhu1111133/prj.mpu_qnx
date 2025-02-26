//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Runtime.hpp"

#include "binding/SomeipHeaderGen.hpp"
#include "someip/logger/someip_log.hpp"

namespace com
{
namespace someip
{
using Logger = com::someip::Logger;

static const char* kProcessId                  = "/COMSIPGATEWAY";
static constexpr uint16_t kBaseEventId{0x8000U};
static constexpr uint16_t kSomeipHeader1Length{8U};
static constexpr uint16_t kSomeipHeader2Length{8U};

Runtime::Runtime() : isValid_(false)
{
    // We need both configs available for the some/ip runtime to work
    auto someIpConfigPath{getenv("DSOMEIP_CONFIGURATION")};
    if (someIpConfigPath == nullptr)
    {
        Logger::GetInstance().LogFatal() << "Envvar DSOMEIP_CONFIGURATION does not exist.";
        return;
    }

    app_ = runtimeManager_.create_application(kProcessId);
    if (app_)
    {
        auto successInit{app_->init()};
        if (!successInit)
        {
            Logger::GetInstance().LogFatal() << "Runtime: could not initialize app.";
            return;
        }
        app_->start();

        isValid_ = true;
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
//clang-format off
// RULECHECKER_comment(3, 1, check_max_parameters, "Procedure  offerService() of the Runtime class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
/* RULECHECKER_comment(2, 1, check_member_function_missing_const, "the state of the object is changed", true_no_defect) */
//clang-format on
void Runtime::offerService(ServiceId serviceId, MajorVersion majorVer, MinorVersion minorVer, InstanceId instanceId)
{
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
    app_->offer_service(serviceId, static_cast<uint16_t>(instanceId), majorVer, minorVer);
    // clang-format on
}
// clang-format off
// RULECHECKER_comment(3, 1, check_max_parameters, "Procedure  stopOfferService() of the Runtime class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
/* RULECHECKER_comment(2, 1, check_member_function_missing_const, "the state of the object is changed", true_no_defect) */
// clang-format on
void Runtime::stopOfferService(ServiceId serviceId, MajorVersion majorVer, MinorVersion minorVer, InstanceId instanceId)
{
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
    app_->stop_offer_service(serviceId, static_cast<uint16_t>(instanceId), majorVer, minorVer);
    // clang-format on
}
// clang-format off
// RULECHECKER_comment(3, 6, check_max_parameters, "Procedure registerAvailabilityHandler() of the Runtime class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
/* RULECHECKER_comment(2, 6, check_member_function_missing_const, "the state of the object is changed", true_no_defect) */
// clang-format on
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
                             ara::com::someip::instance_id_t instanceId,
                             MajorVersion majorVer,
                             MinorVersion minorVer,
                             bool available,
                             bool) {
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
        handler(serviceId, majorVer, minorVer, static_cast<uint16_t>(instanceId), available);
        // clang-format on
    };

    app_->register_availability_handler(serviceId,
                                        // clang-format off
                                        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
                                        static_cast<uint16_t>(instanceId),
                                        // clang-format on
                                        wrapper,
                                        majorVer,
                                        minorVer,
                                        minimumMinorVersionFlag);
}
// clang-format off
// RULECHECKER_comment(3, 6, check_max_parameters, "Function registerEventSubscriber() of the registerEventSubscriber class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
/* RULECHECKER_comment(2, 6, check_member_function_missing_const, "the state of the object is changed", true_no_defect) */
// clang-format on
bool Runtime::registerEventSubscriber(ServiceId serviceId,
                                      MajorVersion majorVer,
                                      InstanceId instanceId,
                                      EventId eventId,
                                      const SubscriptionStateHandler& subscriptionStateHandler,
                                      const MessageHandler& messageHandler)
{
    Logger::GetInstance().LogDebug() << "SOMEIPRuntime::registerEventSubscriber: " << serviceId << ":" << instanceId
                                     << ":" << eventId;

    const ara::com::someip::event_t sipEventId{static_cast<ara::com::someip::event_t>(eventId | kBaseEventId)};

    auto subscriptionStateWrapper =
        [subscriptionStateHandler](ServiceId, ara::com::someip::instance_id_t, MajorVersion, EventId, bool subscribed) {
            subscriptionStateHandler(subscribed);
        };

    app_->register_subscriptionstate_handler(serviceId,
                                             // clang-format off
                                             // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
                                             static_cast<uint16_t>(instanceId),
                                             // clang-format on
                                             majorVer,
                                             sipEventId,
                                             subscriptionStateWrapper);

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
    app_->register_message_handler(serviceId, static_cast<uint16_t>(instanceId), majorVer, sipEventId, messageHandler);
    // clang-format on

    return true;
}
//clang-format off
// RULECHECKER_comment(3, 4, check_max_parameters, "Procedure  stopOfferService() of the Runtime class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
/* RULECHECKER_comment(2, 4, check_member_function_missing_const, "the state of the object is changed", true_no_defect) */
//clang-format on
void Runtime::unregisterEventSubscriber(ServiceId serviceId,
                                        MajorVersion majorVer,
                                        InstanceId instanceId,
                                        EventId eventId)
{
    const ara::com::someip::event_t sipEventId{static_cast<ara::com::someip::event_t>(eventId | kBaseEventId)};

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
    app_->unregister_subscriptionstate_handler(serviceId, static_cast<uint16_t>(instanceId), majorVer, sipEventId);
    // clang-format on
    
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
    app_->unregister_message_handler(serviceId, static_cast<uint16_t>(instanceId), majorVer, sipEventId);
    // clang-format on
}
// clang-format off
// RULECHECKER_comment(3, 5, check_max_parameters, "Procedure registerMessageHandler of the Runtime class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
/* RULECHECKER_comment(2, 5, check_member_function_missing_const, "the state of the object is changed", true_no_defect) */
// clang-format on
void Runtime::registerMessageHandler(ServiceId serviceId,
                                     MajorVersion majorVer,
                                     InstanceId instanceId,
                                     MethodId methodId,
                                     const MessageHandler& messageHandler)
{
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
    app_->register_message_handler(serviceId, static_cast<uint16_t>(instanceId), majorVer, methodId, messageHandler);
    // clang-format on
}
// clang-format off
// RULECHECKER_comment(3, 4, check_max_parameters, "Procedure unregisterMessageHandler of the Runtime class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
/* RULECHECKER_comment(2, 4, check_member_function_missing_const, "the state of the object is changed", true_no_defect) */
// clang-format on
void Runtime::unregisterMessageHandler(ServiceId serviceId,
                                       MajorVersion majorVer,
                                       InstanceId instanceId,
                                       MethodId methodId)
{
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
    app_->unregister_message_handler(serviceId, static_cast<uint16_t>(instanceId), majorVer, methodId);
    // clang-format on
}
//clang-format off
/* RULECHECKER_comment(3, 1, check_member_function_missing_const, "the state of the object is changed", true_no_defect) */
// RULECHECKER_comment(2, 1, check_max_parameters, "Procedure  stopOfferService() of the Runtime class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
//clang-format on
void Runtime::subscribe(ServiceId serviceId, MajorVersion majorVer, InstanceId instanceId, EventId eventId)
{
    Logger::GetInstance().LogDebug() << "SOMEIPRuntime::Subscribe: " << serviceId << ":" << instanceId << ":"
                                     << eventId;

    const ara::com::someip::event_t sipEventId{static_cast<ara::com::someip::event_t>(eventId | kBaseEventId)};

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
    app_->subscribe(serviceId, static_cast<uint16_t>(instanceId), majorVer, sipEventId);
    // clang-format on
}
// clang-format off
// RULECHECKER_comment(3, 1, check_max_parameters, "Procedure unsubscribe of the Runtime class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
/* RULECHECKER_comment(2, 1, check_member_function_missing_const, "the state of the object is changed", true_no_defect) */
// clang-format on 
void Runtime::unsubscribe(ServiceId serviceId, MajorVersion majorVer, InstanceId instanceId, EventId eventId)
{
    Logger::GetInstance().LogDebug() << "SOMEIPRuntime::Unsubscribe: " << serviceId << ":" << instanceId << ":"
                                     << eventId;

    const ara::com::someip::event_t sipEventId{static_cast<ara::com::someip::event_t>(eventId | kBaseEventId)};

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
    app_->unsubscribe(serviceId, static_cast<uint16_t>(instanceId), sipEventId, majorVer);
    // clang-format on
}

// clang-format off
// RULECHECKER_comment(3, 5, check_max_parameters, "Procedure  sendEvent() of the Runtime class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
/* RULECHECKER_comment(2, 5, check_cheap_to_copy_in_parameter, "Parameters would require more than 6 registers", true) */
// clang-format on
void Runtime::sendEvent(ServiceId serviceId,
                        MajorVersion,
                        InstanceId instanceId,
                        EventId eventId,
                        const utils::const_array_ref<uint8_t>& data)
{
    // clang-format off
    // coverity[autosar_cpp14_a18_5_8_violation] Allocated on heap due to the signature of runtime application in someip, changing this to be allocated on stack would mean refactoring someip lib
    std::shared_ptr<ara::com::someip::message> msg{runtimeManager_.create_message()};
    // clang-format on
    if (msg)
    {
        // SOMEIP header part 2 and payload
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
        ara::core::Vector<uint8_t> message(kSomeipHeader1Length + data.size());
        if(data.begin() != nullptr)
        {
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer arithmetic cannot be replaced with indexing operator, because different memory areas are operated inside memcpy.
            memcpy(message.data() + kSomeipHeader1Length, data.begin(), data.size());
            // clang-format on
        }
        msg->set_message(std::move(message));

        // SOMEIP header part 1
        EventId sipEventId{static_cast<EventId>(eventId | kBaseEventId)};
        msg->set_service_id(serviceId);
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
        msg->set_instance_id(static_cast<uint16_t>(instanceId));
        // clang-format on
        msg->set_event_id(sipEventId);

        app_->send_message(msg);
    }
    else
    {
        Logger::GetInstance().LogError() << "SOMEIPRuntime::sendEvent: " << serviceId << ":" << instanceId << ":"
                                         << eventId << ", could not create message.";
    }
}

// clang-format off
// RULECHECKER_comment(3, 5, check_max_parameters, "Procedure sendS2SEvent() of the Runtime class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
/* RULECHECKER_comment(2, 5, check_cheap_to_copy_in_parameter, "Parameters would require more than 6 registers", true) */
// clang-format on
void Runtime::sendS2SEvent(ServiceId serviceId,
                           MajorVersion major,
                           InstanceId instanceId,
                           EventId eventId,
                           const utils::const_array_ref<uint8_t>& data)
{
    // clang-format off
    // coverity[autosar_cpp14_a18_5_8_violation] Allocated on heap due to the signature of runtime application in someip, changing this to be allocated on stack would mean refactoring someip lib
    std::shared_ptr<ara::com::someip::message> msg{runtimeManager_.create_message()};
    // clang-format on
    if (msg)
    {
        msg->set_serializer(ara::com::someip::e_serializer::E_SIGNALBASED);
        // S2S payload (no SOMEIP header part 2)
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint8_t. 
        ara::core::Vector<uint8_t> message(kSomeipHeader1Length + data.size());
        if(data.begin() != nullptr)
        {
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer arithmetic cannot be replaced with indexing operator, because different memory areas are operated inside memcpy.
            memcpy(message.data() + kSomeipHeader1Length, data.begin(), data.size());
            // clang-format on
        }
        msg->set_message(std::move(message));

        // SOMEIP header part 1
        EventId sipEventId{static_cast<EventId>(eventId | kBaseEventId)};
        msg->set_service_id(serviceId);
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
        msg->set_instance_id(static_cast<uint16_t>(instanceId));
        // clang-format on
        msg->set_event_id(sipEventId);
        msg->set_interface_version(major);

        app_->send_message(msg);
    }
    else
    {
        Logger::GetInstance().LogError() << "SOMEIPRuntime::sendS2SEvent: " << serviceId << ":" << instanceId << ":"
                                         << eventId << ", could not create message.";
    }
}

// clang-format off
// RULECHECKER_comment(3, 6, check_max_parameters, "Function sendMethodRequest() of the Runtime class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
/* RULECHECKER_comment(2, 6, check_cheap_to_copy_in_parameter, "Parameters would require more than 6 registers", true) */
// clang-format on
Result<RequestId> Runtime::sendMethodRequest(ServiceId serviceId,
                                             MajorVersion majorVer,
                                             InstanceId instanceId,
                                             MethodId methodId,
                                             bool fireForget,
                                             const utils::const_array_ref<uint8_t>& data)
{
    using Result = Result<RequestId>;

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
    if (!app_->is_available(serviceId, static_cast<uint16_t>(instanceId), majorVer, ara::com::someip::ANY_MINOR))
    // clang-format on
    {
        return Result::FromError(ComErrc::kServiceNotAvailable);
    }

    std::shared_ptr<ara::com::someip::message> msg{runtimeManager_.create_message()};
    if (msg)
    {
        // SOMEIP header and payload
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is beyond the min of size_t.
        ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(kSomeipHeader1Length + kSomeipHeader2Length + data.size()));
        if(data.begin() != nullptr)
        {
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer arithmetic cannot be replaced with indexing operator, because different memory areas are operated inside memcpy, containing multiple elements in different ranges.
            memcpy(message.data() + kSomeipHeader1Length + kSomeipHeader2Length, data.begin(), data.size());
            // clang-format on
        }
        msg->set_message(std::move(message));

        // SOMEIP header part 2
        msg->set_interface_version(majorVer);
        msg->set_protocol_version(static_cast<uint8_t>(COM_PROTOCOL_VERSION));
        auto messageType = (fireForget) ? ara::com::someip::e_message_type::REQUEST_NO_RETURN
                                        : ara::com::someip::e_message_type::REQUEST;
        msg->set_message_type(messageType);

        // SOMEIP header part 1
        msg->set_service_id(serviceId);
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
        msg->set_instance_id(static_cast<uint16_t>(instanceId));
        // clang-format on
        msg->set_method_id(methodId);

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

// clang-format off
// RULECHECKER_comment(3, 8, check_max_parameters, "Procedure  sendMethodReply() of the Runtime class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
/* RULECHECKER_comment(2, 8, check_cheap_to_copy_in_parameter, "Parameters would require more than 6 registers", true) */
// clang-format on
void Runtime::sendMethodReply(ServiceId serviceId,
                              MajorVersion majorVer,
                              InstanceId instanceId,
                              MethodId methodId,
                              MessageType messageType,
                              RequestId requestId,
                              ReturnCode code,
                              const utils::const_array_ref<uint8_t>& data)
{
    // clang-format off
    // coverity[autosar_cpp14_a18_5_8_violation] Allocated on heap due to the signature of runtime application in someip, changing this to be allocated on stack would mean refactoring someip lib
    std::shared_ptr<ara::com::someip::message> msg{runtimeManager_.create_message()};
    // clang-format on
    if (msg)
    {
        // SOMEIP header and payload
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint8_t. 
        ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(kSomeipHeader1Length + kSomeipHeader2Length + data.size()));
        if (data.begin() != nullptr)
        {
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer arithmetic cannot be replaced with indexing operator, because different memory areas are operated inside memcpy.
            memcpy(message.data() + kSomeipHeader1Length + kSomeipHeader2Length, data.begin(), data.size());
            // clang-format on
        }
        msg->set_message(std::move(message));

        // SOMEIP header part 2
        msg->set_interface_version(majorVer);
        msg->set_protocol_version(static_cast<uint8_t>(COM_PROTOCOL_VERSION));
        msg->set_message_type(messageType);
        msg->set_return_code(code);
        msg->set_request_id(requestId);

        // SOMEIP header part 1
        msg->set_service_id(serviceId);
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. Even if it exceeds the limit, capping is intended in the context of the current operation.
        msg->set_instance_id(static_cast<uint16_t>(instanceId));
        // clang-format on
        msg->set_method_id(methodId);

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
