#ifndef SOMEIP_LIB_MSG_H
#define SOMEIP_LIB_MSG_H

#include "log_manager.h"
#include "message.h"
#include "primitive_types.h"

#include <ara/core/string.h>
#include <ara/core/vector.h>

namespace ara
{
namespace com
{
namespace someip
{
class message_impl : public message
{
public:
    message_impl();
    virtual ~message_impl();

    void set_service_id(service_id_t svc_id) override;
    void set_instance_id(instance_id_t inst_id) override;
    void set_method_id(method_id_t method_id) override;
    void set_length(length_t len) override;
    void set_client_id(client_id_t client_id) override;
    void set_session_id(session_id_t session_id) override;
    void set_protocol_version(protocol_ver_t pro_version) override;
    void set_interface_version(interface_ver_t if_version) override;
    void set_message_type(e_message_type msg_type) override;
    void set_return_code(e_return_code return_code) override;
    void set_payload(ara::core::Vector<uint8_t> payload) override;
    void set_event_id(event_id_t event_id) override;
    void set_request_id(request_id_t request_id) override;

    service_id_t get_service_id() override;
    instance_id_t get_instance_id() override;
    method_id_t get_method_id() override;
    length_t get_length() override;
    client_id_t get_client_id() override;
    session_id_t get_session_id() override;
    protocol_ver_t get_protocol_version() override;
    interface_ver_t get_interface_version() override;
    e_message_type get_message_type() override;
    e_return_code get_return_code() override;
    message_id_t get_message_id();
    ara::core::Vector<uint8_t> get_payload() override;
    event_id_t get_event_id() override;
    request_id_t get_request_id() override;

private:
    service_id_t m_service_id;
    method_id_t m_method_id;
    length_t m_length;
    client_id_t m_client_id;
    session_id_t m_session_id;
    protocol_ver_t m_protocol_version;
    interface_ver_t m_interface_version;
    e_message_type m_msg_type;
    e_return_code m_return_code;

    ara::core::Vector<uint8_t> m_payload;

    instance_id_t m_instance_id;
};

inline ara::log::LogStream& operator<<(ara::log::LogStream& out, std::shared_ptr<message> value)
{
    return out;
}

inline ara::log::LogStream& operator<<(ara::log::LogStream& out, std::shared_ptr<message_impl> value)
{
    return out;
}

} // namespace someip
} // namespace com
} // namespace ara

#endif
