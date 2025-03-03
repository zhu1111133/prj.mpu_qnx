#ifndef SOMEIP_MOCK_CLIENTMSGS_HPP
#define SOMEIP_MOCK_CLIENTMSGS_HPP

#include "SomeipHeader.hpp"
#include "pipc/utils/TrivialVariant.hpp"
#include <array>

namespace someip_mock
{
namespace ClientMsgs
{
/**
 * @brief Trigger send by the client to the gateway. The data will be used to call the availabilityHandlers_.
 */
struct alignas(8) ServiceAvailabilityTrigger
{
    /** @brief Service Id. */
    service_id_t serviceId;
    /** @brief Instance Id. */
    instance_id_t instanceId;
    /** @brief Major version. */
    major_version_t majorVersion;
    /** @brief Minor version. */
    minor_version_t minorVersion;
    /** @brief Service availability. */
    bool availability;
};

/**
 * @brief Trigger send by the client to the gateway. The data will be used to call the subscriptionstateHandlers_.
 */
struct alignas(8) SubscriptionStateTrigger
{
    /** @brief Service Id. */
    service_id_t serviceId;
    /** @brief Instance Id. */
    instance_id_t instanceId;
    /** @brief Major version. */
    major_version_t major;
    /** @brief Event Id. */
    event_id_t eventId;
    /** @brief Subscribe state. */
    bool subscribed;
};

/**
 * @brief Trigger send by the client to the gateway. The data will be used to call the messageHandlers_.
 */
struct alignas(8) MessageTrigger
{
    /** @brief Message someip header. */
    SomeipHeader header;
    /** @brief Message payload. */
    std::array<uint8_t, 128> payload;
};

/**
 * @brief Variant type.
 */
enum Type
{
    /** @brief Variant contains a ServiceAvailabilityTrigger structure. */
    kServiceAvailabilityTrigger,
    /** @brief Variant contains a SubscriptionStateTrigger structure. */
    kSubscriptionStateTrigger,
    /** @brief Variant contains a MessageTrigger structure. */
    kMessageTrigger
};

using Container = pipc::utils::TrivialVariant<ServiceAvailabilityTrigger, SubscriptionStateTrigger, MessageTrigger>;

} // namespace ClientMsgs
using ClientMsg = ClientMsgs::Container;
} // namespace someip_mock

#endif
