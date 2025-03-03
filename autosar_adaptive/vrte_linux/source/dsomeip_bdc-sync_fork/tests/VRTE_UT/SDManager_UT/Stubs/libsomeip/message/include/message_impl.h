#ifndef SOMEIP_LIB_MSG_H
#define SOMEIP_LIB_MSG_H

#include "message.h"

namespace ara
{
namespace com
{
namespace someip
{
class message_impl : public message
{
public:
    void set_service_id(service_id_t svc_id) override
    {
    }
    void set_instance_id(instance_id_t inst_id) override
    {
    }
    void set_method_id(method_id_t method_id) override
    {
    }
    void set_length(length_t len) override
    {
    }
    void set_client_id(client_id_t client_id) override
    {
    }
    void set_session_id(session_id_t session_id) override
    {
        m_session_id = session_id;
    }
    void set_protocol_version(protocol_ver_t pro_version) override
    {
    }
    void set_interface_version(interface_ver_t if_version) override
    {
    }
    void set_message_type(e_message_type msg_type) override
    {
    }
    void set_return_code(e_return_code return_code) override
    {
    }
    void set_payload(ara::core::Vector<uint8_t> payload) override
    {
    }
    void set_event_id(event_id_t event_id) override
    {
    }
    void set_request_id(request_id_t request_id) override
    {
    }

    service_id_t get_service_id() override
    {
        service_id_t value{0};
        return value;
    }
    instance_id_t get_instance_id() override
    {
        instance_id_t value{0};
        return value;
    }
    method_id_t get_method_id() override
    {
        method_id_t value{0};
        return value;
    }
    length_t get_length() override
    {
        length_t value{0};
        return value;
    }
    client_id_t get_client_id() override
    {
        client_id_t value{0};
        return value;
    }
    session_id_t get_session_id() override
    {
        return m_session_id;
    }
    protocol_ver_t get_protocol_version() override
    {
        protocol_ver_t value{0};
        return value;
    }
    interface_ver_t get_interface_version() override
    {
        interface_ver_t value{0};
        return value;
    }
    e_message_type get_message_type() override
    {
        e_message_type value{e_message_type::REQUEST};
        return value;
    }
    e_return_code get_return_code() override
    {
        e_return_code value{e_return_code::E_OK};
        return value;
    }
    ara::core::Vector<uint8_t> get_payload() override
    {
        ara::core::Vector<uint8_t> value;
        return value;
    }
    event_id_t get_event_id() override
    {
        event_id_t value{0};
        return value;
    }
    request_id_t get_request_id() override
    {
        request_id_t value{0};
        return value;
    }

    session_id_t m_session_id;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
