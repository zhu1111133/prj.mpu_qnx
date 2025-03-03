#include "message_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
message_impl::message_impl()
{
}

message_impl::~message_impl()
{
}

void message_impl::set_service_id(service_id_t svc_id)
{
}

void message_impl::set_instance_id(instance_id_t inst_id)
{
}

void message_impl::set_method_id(method_id_t method_id)
{
}

void message_impl::set_length(length_t len)
{
}

void message_impl::set_client_id(client_id_t client_id)
{
}

void message_impl::set_session_id(session_id_t session_id)
{
}

void message_impl::set_protocol_version(protocol_ver_t pro_version)
{
}

void message_impl::set_interface_version(interface_ver_t if_version)
{
}

void message_impl::set_message_type(e_message_type msg_type)
{
}

void message_impl::set_return_code(e_return_code return_code)
{
}

void message_impl::set_payload(ara::core::Vector<uint8_t> payload)
{
}

void message_impl::set_event_id(event_id_t event_id)
{
}

void message_impl::set_request_id(request_id_t request_id)
{
}

service_id_t message_impl::get_service_id()
{
    return 0;
}

instance_id_t message_impl::get_instance_id()
{
    return 0;
}

method_id_t message_impl::get_method_id()
{
    return 0;
}

length_t message_impl::get_length()
{
    return 0;
}

client_id_t message_impl::get_client_id()
{
    return 0;
}

session_id_t message_impl::get_session_id()
{
    return 0;
}

protocol_ver_t message_impl::get_protocol_version()
{
    return 0;
}

interface_ver_t message_impl::get_interface_version()
{
    return 0;
}

e_message_type message_impl::get_message_type()
{
    return e_message_type::ERROR;
}

e_return_code message_impl::get_return_code()
{
    return e_return_code::E_NOT_OK;
}

ara::core::Vector<uint8_t> message_impl::get_payload()
{
    ara::core::Vector<uint8_t> empty_payload;

    return empty_payload;
}

event_id_t message_impl::get_event_id()
{
    return 0;
}

request_id_t message_impl::get_request_id()
{
    return 0;
}

void message_impl::convert_to_bytes(ara::core::Vector<uint8_t>& p_vector, e_serializer serializer)
{
}

} // namespace someip
} // namespace com
} // namespace ara
