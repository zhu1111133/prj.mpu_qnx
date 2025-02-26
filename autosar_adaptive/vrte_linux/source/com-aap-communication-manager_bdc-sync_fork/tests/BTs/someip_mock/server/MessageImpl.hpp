#ifndef SOMEIP_MOCK_MESSAGEIMPL_HPP
#define SOMEIP_MOCK_MESSAGEIMPL_HPP

#include "SomeipHeader.hpp"
#include "com-someip/message.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * @brief Class implementation of the someip 'message' interface.
 */
class MessageImpl : public message
{
public:
    MessageImpl() = default;

    void set_service_id(service_id_t svc_id) override
    {
        header_.serviceId = svc_id;
    }

    void set_instance_id(instance_id_t inst_id) override
    {
        header_.instanceId = inst_id;
    }

    void set_method_id(method_id_t method_id) override
    {
        header_.methodId = method_id;
    }

    void set_event_id(event_id_t event_id) override
    {
        header_.methodId = event_id;
    }

    void set_length(length_t len) override
    {
        header_.length = len;
    }
    void set_client_id(client_id_t client_id) override
    {
        header_.clientId = client_id;
    }

    void set_session_id(session_id_t session_id) override
    {
        header_.sessionId = session_id;
    }

    void set_request_id(request_id_t request_id) override
    {
        header_.setRequestId(request_id);
    }

    void set_protocol_version(protocol_ver_t pro_version) override
    {
        header_.protocolVersion = pro_version;
    }

    void set_interface_version(interface_ver_t if_version) override
    {
        header_.interfaceVersion = if_version;
    }

    void set_return_code(e_return_code return_code) override
    {
        header_.returnCode = return_code;
    }

    void set_payload(ara::core::Vector<uint8_t> payload) override
    {
        payload_ = std::move(payload);
    }

    void set_message_type(e_message_type msg_type) override
    {
        header_.messageType = msg_type;
    }

    service_id_t get_service_id() override
    {
        return header_.serviceId;
    }

    instance_id_t get_instance_id() override
    {
        return header_.instanceId;
    }

    method_id_t get_method_id() override
    {
        return header_.methodId;
    }

    event_id_t get_event_id() override
    {
        return header_.methodId;
    }

    length_t get_length() override
    {
        return header_.length;
    }

    client_id_t get_client_id() override
    {
        return header_.clientId;
    }

    session_id_t get_session_id() override
    {
        return header_.sessionId;
    }

    request_id_t get_request_id() override
    {
        return header_.getRequestId();
    }

    protocol_ver_t get_protocol_version() override
    {
        return header_.protocolVersion;
    }

    interface_ver_t get_interface_version() override
    {
        return header_.interfaceVersion;
    }

    e_return_code get_return_code() override
    {
        return header_.returnCode;
    }

    ara::core::Vector<uint8_t> get_payload() override
    {
        return payload_;
    }

    e_message_type get_message_type() override
    {
        return header_.messageType;
    }

    someip_mock::SomeipHeader getFullHeader() const
    {
        return header_;
    }

private:
    /** @brief Structure that encapsulates the someip header information. */
    someip_mock::SomeipHeader header_;
    /** @brief Someip payload. */
    ara::core::Vector<uint8_t> payload_;
};
} // namespace someip
} // namespace com
} // namespace ara

#endif