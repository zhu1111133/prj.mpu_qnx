//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#include "message_impl.h"
#include "ara/log/sync.h"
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
}

message_impl::message_impl(std::size_t size, e_serializer serializer) : m_message(size)
{
    set_serializer(serializer);
    set_length(static_cast<length_t>(size - 8));
}

/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
message_impl::message_impl(ara::core::Vector<uint8_t> byte_data, e_serializer serializer)
{
    set_serializer(serializer);
    set_message(std::move(byte_data));
}

message_impl::~message_impl()
{
}

void message_impl::set_serializer(e_serializer serializer)
{
    m_serializer = serializer;
}

void message_impl::set_service_id(service_id_t svc_id)
{
    if (m_message.size() >= 8U)
    {
        m_message[0] = static_cast<uint8_t>(svc_id >> 8);
        m_message[1] = static_cast<uint8_t>(svc_id & 0xFF);
    }
}

void message_impl::set_instance_id(instance_id_t inst_id)
{
    m_instance_id = inst_id;
}

void message_impl::set_method_id(method_id_t method_id)
{
    if (m_message.size() >= 8U)
    {
        m_message[2] = static_cast<uint8_t>(method_id >> 8) & 0x7F;
        m_message[3] = static_cast<uint8_t>(method_id & 0xFF);
    }
}

void message_impl::set_length(length_t len)
{
    if (m_message.size() >= 8U)
    {
        m_message[4] = static_cast<uint8_t>(len >> 24);
        m_message[5] = static_cast<uint8_t>(len >> 16);
        m_message[6] = static_cast<uint8_t>(len >> 8);
        m_message[7] = static_cast<uint8_t>(len & 0xFF);
    }
}

void message_impl::set_client_id(client_id_t client_id)
{
    if ((m_message.size() >= 16U) && (m_serializer == e_serializer::E_SOMEIP))
    {
        m_message[8] = static_cast<uint8_t>(client_id >> 8);
        m_message[9] = static_cast<uint8_t>(client_id & 0xFF);
    }
}

void message_impl::set_session_id(session_id_t session_id)
{
    if ((m_message.size() >= 16U) && (m_serializer == e_serializer::E_SOMEIP))
    {
        m_message[10] = static_cast<uint8_t>(session_id >> 8);
        m_message[11] = static_cast<uint8_t>(session_id & 0xFF);
    }
}

void message_impl::set_protocol_version(protocol_ver_t pro_version)
{
    if ((m_message.size() >= 16U) && (m_serializer == e_serializer::E_SOMEIP))
    {
        m_message[12] = pro_version;
    }
}

void message_impl::set_interface_version(interface_ver_t if_version)
{
    if ((m_message.size() >= 16U) && (m_serializer == e_serializer::E_SOMEIP))
    {
        m_message[13] = if_version; 
    }
    else
    {
        m_version = if_version;
    }
}

void message_impl::set_message_type(e_message_type msg_type)
{
    if ((m_message.size() >= 16U) && (m_serializer == e_serializer::E_SOMEIP))
    {
        m_message[14] = static_cast<uint8_t>(msg_type);
    }
}

void message_impl::set_return_code(e_return_code return_code)
{
    if ((m_message.size() >= 16U) && (m_serializer == e_serializer::E_SOMEIP))
    {
        m_message[15] = static_cast<uint8_t>(return_code);
    }
}

/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
void message_impl::set_message(ara::core::Vector<uint8_t>&& message)
{
    uint32_t msgSize = static_cast<uint32_t>(message.size());
    m_message = std::move(message);
    set_length(msgSize - 8);
}

void message_impl::set_event_id(event_id_t event_id)
{
    if (m_message.size() >= 8U)
    {
        m_message[2] = static_cast<uint8_t>(event_id >> 8) | 0x80;
        m_message[3] = static_cast<uint8_t>(event_id & 0xFF);
    }
}

void message_impl::set_request_id(request_id_t request_id)
{
    this->set_client_id(static_cast<client_id_t>((request_id & 0xFFFF0000) >> 16U));
    this->set_session_id(static_cast<session_id_t>(request_id & 0x0000FFFFU));
}

service_id_t message_impl::get_service_id()
{
    service_id_t service_id = 0;
    if (m_message.size() >= 8U)
    {
        service_id = static_cast<uint16_t>((m_message[0] << 8) | m_message[1]);
    }
    return service_id;
}

instance_id_t message_impl::get_instance_id()
{
    return m_instance_id;
}

method_id_t message_impl::get_method_id()
{
    method_id_t method_id = 0;
    if (m_message.size() >= 8U)
    {
        method_id = static_cast<uint16_t>((m_message[2] << 8) | m_message[3]);
    }
    return method_id;
}

length_t message_impl::get_length()
{
    length_t length = 0;
    if (m_message.size() >= 8U)
    {
        length = static_cast<uint32_t>((m_message[4] << 24) | (m_message[5] << 16) | (m_message[6] << 8) | m_message[7]);
    }
    return length;
}

client_id_t message_impl::get_client_id()
{
    session_id_t session_id = 0;
    if(m_message.size() >= 16U)
    {
        session_id = static_cast<uint16_t>((m_message[8] << 8) | m_message[9]);
    }
    return session_id;
}

session_id_t message_impl::get_session_id()
{
    session_id_t session_id = 0;
    if(m_message.size() >= 16U)
    {
        session_id = static_cast<uint16_t>((m_message[10] << 8) | m_message[11]);
    }
    return session_id;
}

protocol_ver_t message_impl::get_protocol_version()
{
    protocol_ver_t prot_ver = 0;
    if(m_message.size() >= 16U)
    {
        prot_ver = m_message[12];
    }
    return prot_ver;
}

interface_ver_t message_impl::get_interface_version()
{
    interface_ver_t interface = 0;
    if ((m_message.size() >= 16U) && (m_serializer == e_serializer::E_SOMEIP))
    {
        interface = m_message[13];
    }
    else 
    {
        interface = m_version;
    }
    return interface;
}

e_message_type message_impl::get_message_type()
{
    e_message_type msg_type = e_message_type::ERROR;
    if(m_message.size() >= 16U)
    {
        msg_type = static_cast<e_message_type>(m_message[14]);
    }
    return msg_type;
}

e_return_code message_impl::get_return_code()
{
    e_return_code return_code = e_return_code::E_NOT_OK;
    if(m_message.size() >= 16U)
    {
        return_code = static_cast<e_return_code>(m_message[15]);
    }
    return return_code;
}

message_id_t message_impl::get_message_id() const
{
    message_id_t message_id = 0;
    if (m_message.size() >= 8U)
    {
        message_id = static_cast<uint32_t>((m_message[0] << 24) | (m_message[1] << 16) | (m_message[2] << 8) | m_message[3]);
    }
    return message_id;
}

ara::core::Vector<uint8_t> message_impl::get_message()
{
    return m_message;
}

event_id_t message_impl::get_event_id()
{
    event_id_t event_id = 0;
    if (m_message.size() >= 8U)
    {
        event_id = static_cast<uint16_t>((m_message[2] << 8) | m_message[3]);
    }
    return event_id;
}

request_id_t message_impl::get_request_id()
{
    request_id_t request_id = 0;
    if(m_message.size() >= 16U)
    {
        request_id = static_cast<request_id_t>(static_cast<request_id_t>(get_client_id() << 16U) | 
                                               static_cast<request_id_t>(get_session_id()));
    }
    return request_id;
}

} // namespace someip
} // namespace com
} // namespace ara
