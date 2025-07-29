#ifndef SOMEIP_MOCK_SOMEIPHEADER_HPP
#define SOMEIP_MOCK_SOMEIPHEADER_HPP

#include "com-someip/primitive_types.h"

namespace someip_mock
{
using namespace ara::com::someip;

/**
 * @brief Structure that contains someip header information.
 */
struct SomeipHeader
{
    /** @brief Service Id. */
    service_id_t serviceId;
    /**
     * @brief Instance Id.
     *
     * Note: Instance id is not really part of the someipHeader.
     * Not really sure why we are using 'msg->set_instance_id(instanceId)' when sending events or methods
     */
    instance_id_t instanceId;
    /** @brief Method id | Event id. */
    method_id_t methodId;
    /** @brief Payload length. */
    length_t length;
    /** @brief Client Id. */
    client_id_t clientId;
    /** @brief Session Id. */
    session_id_t sessionId;
    /** @brief Protocol version. */
    protocol_ver_t protocolVersion;
    /** @brief Interface Version. */
    interface_ver_t interfaceVersion;
    /** @brief Message type. */
    e_message_type messageType;
    /** @brief Return code. */
    e_return_code returnCode;

    /** @brief Default constructor. */
    SomeipHeader() = default;
    /** @brief Default copy constructor. */
    SomeipHeader(const SomeipHeader&) = default;

    /** @brief Function used to set the Request Id. */
    void setRequestId(request_id_t requestId)
    {
        clientId  = static_cast<client_id_t>(requestId >> 16);
        sessionId = static_cast<session_id_t>(requestId & 0xFFFF);
    }
    /** @brief Function used to get the Request Id. */
    request_id_t getRequestId() const
    {
        return static_cast<request_id_t>((clientId << 16) | sessionId);
    }
    /** @brief equal operator. */
    bool operator==(const SomeipHeader& other) const
    {
        return serviceId == other.serviceId && instanceId == other.instanceId && methodId == other.methodId
               && length == other.length && clientId == other.clientId && sessionId == other.sessionId
               && protocolVersion == other.protocolVersion && interfaceVersion == other.interfaceVersion
               && messageType == other.messageType && returnCode == other.returnCode;
    }
};
} // namespace someip_mock

#endif
