#ifndef SOMEIP_MOCK_SERVERMSGS_HPP
#define SOMEIP_MOCK_SERVERMSGS_HPP

#include "SomeipHeader.hpp"
#include "pipc/utils/TrivialVariant.hpp"

#include <array>

namespace someip_mock
{
namespace ServerMsgs
{
/**
 * @brief Notification send by the gateway to the client when someip 'send_message' is called.
 */
struct alignas(8) SendMessageNotification
{
    /** @brief Someip header. */
    SomeipHeader header;
    /** @brief Someip payload. */
    std::array<uint8_t, 128> payload;
    /** @brief equal operator. */
    bool operator==(const SendMessageNotification& other) const
    {
        return header == other.header && payload == other.payload;
    }
};

/**
 * @brief Notification send by the gateway to the client when someip 'offer_service' is called.
 */
struct alignas(8) OfferServiceNotification
{
    /** @brief Service Id. */
    service_id_t serviceId;
    /** @brief Instance Id. */
    instance_id_t instanceId;
    /** @brief Major version. */
    major_version_t majorVersion;
    /** @brief Minor version. */
    minor_version_t minorVersion;
    /** @brief equal operator. */
    bool operator==(const OfferServiceNotification& other) const
    {
        return serviceId == other.serviceId && instanceId == other.instanceId && majorVersion == other.majorVersion
               && minorVersion == other.minorVersion;
    }
};

/**
 * @brief Notification send by the gateway to the client when someip 'stop_offer_service' is called.
 */
struct alignas(8) StopOfferServiceNotification
{
    /** @brief Service Id. */
    service_id_t serviceId;
    /** @brief Instance Id. */
    instance_id_t instanceId;
    /** @brief Major Version. */
    major_version_t majorVersion;
    /** @brief Minor version. */
    minor_version_t minorVersion;
    /** @brief equal operator. */
    bool operator==(const StopOfferServiceNotification& other) const
    {
        return serviceId == other.serviceId && instanceId == other.instanceId && majorVersion == other.majorVersion
               && minorVersion == other.minorVersion;
    }
};

/**
 * @brief Notification send by the gateway to the client when someip 'subscribe' is called.
 */
struct alignas(8) SubscribeNotification
{
    /** @brief Service Id. */
    service_id_t serviceId;
    /** @brief Instance Id. */
    instance_id_t instanceId;
    /** @brief Major version. */
    major_version_t major;
    /** @brief Event Id. */
    event_id_t eventId;
    /** @brief equal operator. */
    bool operator==(const SubscribeNotification& other) const
    {
        return serviceId == other.serviceId && instanceId == other.instanceId && major == other.major
               && eventId == other.eventId;
    }
};

/**
 * @brief Notification send by the gateway to the client when someip 'unsubscribe' is called.
 */
struct alignas(8) UnsubscribeNotification
{
    /** @brief Service Id. */
    service_id_t serviceId;
    /** @brief Instance Id. */
    instance_id_t instanceId;
    /** @brief Event Id. */
    event_id_t eventId;
    /** @brief Major version. */
    major_version_t major;
    /** @brief equal operator. */
    bool operator==(const UnsubscribeNotification& other) const
    {
        return serviceId == other.serviceId && instanceId == other.instanceId && major == other.major
               && eventId == other.eventId;
    }
};

/**
 * @brief Variant type.
 */
enum Type
{
    /** @brief Variant contains a SendMessageNotification structure. */
    kSendMessageNotification,
    /** @brief Variant contains a OfferServiceNotification structure. */
    kOfferServiceNotification,
    /** @brief Variant contains a StopOfferServiceNotification structure. */
    kStopOfferServiceNotification,
    /** @brief Variant contains a SubscribeNotification structure. */
    kSubscribeNotification,
    /** @brief Variant contains a UnsubscribeNotification structure. */
    kUnsubscribeNotification,
};

using Container = pipc::utils::TrivialVariant<SendMessageNotification,
                                              OfferServiceNotification,
                                              StopOfferServiceNotification,
                                              SubscribeNotification,
                                              UnsubscribeNotification>;

} // namespace ServerMsgs

using ServerMsg = ServerMsgs::Container;

} // namespace someip_mock

#endif
