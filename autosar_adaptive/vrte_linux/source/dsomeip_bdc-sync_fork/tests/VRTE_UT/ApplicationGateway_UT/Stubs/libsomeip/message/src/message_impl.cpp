#include "message_impl.h"

#include "defines.h"
#include "enumeration_types.h"
#include "vector_converter_impl.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{

message_impl::message_impl()
{
    m_service_id        = 0;
    m_instance_id       = 0;
    m_method_id         = 0;
    m_length            = 0;
    m_client_id         = 0;
    m_session_id        = 0;
    m_protocol_version  = 1;
    m_interface_version = 0;
    m_msg_type          = (e_message_type)0;
    m_return_code       = (e_return_code)0;
}

message_impl::~message_impl()
{
}


void message_impl::set_service_id(service_id_t svc_id)
{
    m_service_id = svc_id;
}

void message_impl::set_instance_id(instance_id_t inst_id)
{
    m_instance_id = inst_id;
}

void message_impl::set_method_id(method_id_t method_id)
{
    m_method_id = method_id;
}

void message_impl::set_length(length_t len)
{
    m_length = len;
}

void message_impl::set_client_id(client_id_t client_id)
{
    m_client_id = client_id;
}

void message_impl::set_session_id(session_id_t session_id)
{
    m_session_id = session_id;
}

void message_impl::set_protocol_version(protocol_ver_t pro_version)
{
    m_protocol_version = pro_version;
}

void message_impl::set_interface_version(interface_ver_t if_version)
{
    m_interface_version = if_version;
}

void message_impl::set_message_type(e_message_type msg_type)
{
    m_msg_type = msg_type;
}

void message_impl::set_return_code(e_return_code return_code)
{
    m_return_code = return_code;
}

void message_impl::set_payload(ara::core::Vector<uint8_t> payload)
{
    m_payload = payload;
}

void message_impl::set_event_id(event_id_t event_id)
{
    m_method_id = event_id;
}

void message_impl::set_request_id(request_id_t request_id)
{
    this->set_client_id(static_cast<client_id_t>((request_id & 0xFFFF0000) >> 16));
    this->set_session_id((request_id & 0x0000FFFF));
}

service_id_t message_impl::get_service_id()
{
    return m_service_id;
}

instance_id_t message_impl::get_instance_id()
{
    return m_instance_id;
}

method_id_t message_impl::get_method_id()
{
    return m_method_id;
}

length_t message_impl::get_length()
{
    return m_length;
}

client_id_t message_impl::get_client_id()
{
    return m_client_id;
}

session_id_t message_impl::get_session_id()
{
    return m_session_id;
}

protocol_ver_t message_impl::get_protocol_version()
{
    return m_protocol_version;
}

interface_ver_t message_impl::get_interface_version()
{
    return m_interface_version;
}

e_message_type message_impl::get_message_type()
{
    return m_msg_type;
}

e_return_code message_impl::get_return_code()
{
    return m_return_code;
}

message_id_t message_impl::get_message_id()
{
    return (this->m_service_id << sizeof(method_id_t) * 8) | (this->m_method_id);
}

ara::core::Vector<uint8_t> message_impl::get_payload()
{
    return m_payload;
}

event_id_t message_impl::get_event_id()
{
    return this->m_method_id;
}

request_id_t message_impl::get_request_id()
{
    return (this->m_client_id << 16) | this->m_session_id;
}

} // namespace someip
} // namespace com
} // namespace ara
