/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_TYPES_HPP
#define COM_SOMEIP_TYPES_HPP

#include "ara/core/map.h"
#include "binding_pipc/ProviderId.hpp"
#include "com-someip/constants.h"
#include "com-someip/enumeration_types.h"
#include "com-someip/handler_types.h"

namespace com
{
namespace someip
{
using ServiceId    = ara::com::someip::service_t;
using InstanceId   = uint32_t;
using EventId      = ara::com::someip::event_t;
using EventGroupId = ara::com::someip::eventgroup_id_t;
using MethodId     = ara::com::someip::method_t;
using MessageType  = ara::com::someip::e_message_type;
using SessionId    = ara::com::someip::session_id_t;
using ClientId     = ara::com::someip::client_id_t;
using RequestId    = ara::com::someip::request_id_t;
using ReturnCode   = ara::com::someip::e_return_code;
using MajorVersion = ara::com::someip::major_version_t;
using MinorVersion = ara::com::someip::minor_version_t;
using InstanceMap  = ara::core::Map<std::tuple<ServiceId, InstanceId, MajorVersion, MinorVersion>, bool>;
/** @brief Message handler signature used within someip. */
using MessageHandler = ara::com::someip::message_handler_t;
/** @brief Availability handler signature used within someip. */
using AvailabilityHandlerInternal = ara::com::someip::availability_handler_t;
/** @brief Availability handler signature used within the runtime. */
using AvailabilityHandler = std::function<void(ServiceId, MajorVersion, MinorVersion, InstanceId, bool available)>;
/** @brief Subscriptionstate handler signature used within someip. */
using SubscriptionStateHandlerInternal = ara::com::someip::sub_state_handler_t;
/** @brief Subscriptionstate handler signature used within the runtime. */
using SubscriptionStateHandler = std::function<void(bool)>;

/**
 * @brief Deployment of a Some/Ip component.
 *
 * Contains all information id-related information of a some/ip component,
 * valid for both events & methods.
 */
struct ComponentDeployment
{
    static_assert(sizeof(EventId) == sizeof(MethodId), "EventId must be the same size as MethodId");
    using ComponentId = EventId;

    ServiceId serviceId{};
    InstanceId instanceId{};
    ComponentId componentId{};
};

/**
 * @brief PIPC ProviderId used for SOME/IP deployments.
 */
using PipcProviderId = binding_pipc::SomeIpProviderId;

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_TYPES_HPP
