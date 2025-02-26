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
/**
 * \brief Constructor
 */
message_impl::message_impl()
{
}

/**
 * \brief Constructor
 * \param[in] byte_data Vector of message data
 * \param[in] serializer Message serializer type
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
message_impl::message_impl(ara::core::Vector<uint8_t> byte_data, e_serializer serializer)
{
    convert_to_message(std::move(byte_data), serializer);
}

/**
 * \brief Destructor
 */
message_impl::~message_impl()
{
}

/**
 * \brief Sets the service ID
 * \param[in] svc_id Value of service ID
 */
void message_impl::set_service_id(service_id_t svc_id)
{
    m_service_id = svc_id;
}

/**
 * \brief Sets the instance ID
 * \param[in] inst_id Value of instance ID
 */
void message_impl::set_instance_id(instance_id_t inst_id)
{
    m_instance_id = inst_id;
}

/**
 * \brief Sets the method ID
 * \param[in] method_id Value of method ID
 */
void message_impl::set_method_id(method_id_t method_id)
{
    m_method_id = method_id;
}

/**
 * \brief Sets the message length
 * \param[in] len Value of message length
 */
void message_impl::set_length(length_t len)
{
    m_length = len;
}

/**
 * \brief Sets the client ID
 * \param[in] client_id Value of client ID
 */
void message_impl::set_client_id(client_id_t client_id)
{
    m_client_id = client_id;
}

/**
 * \brief Sets the session ID
 * \param[in] session_id Value of session ID
 */
void message_impl::set_session_id(session_id_t session_id)
{
    m_session_id = session_id;
}

/**
 * \brief Sets the protocol version
 * \param[in] pro_version Value of protocol version
 */
void message_impl::set_protocol_version(protocol_ver_t pro_version)
{
    m_protocol_version = pro_version;
}

/**
 * \brief Sets the interface version
 * \param[in] if_version Value of interface version
 */
void message_impl::set_interface_version(interface_ver_t if_version)
{
    m_interface_version = if_version;
}

/**
 * \brief Sets the message type
 * \param[in] msg_type Value of message type
 */
void message_impl::set_message_type(e_message_type msg_type)
{
    m_msg_type = msg_type;
}

/**
 * \brief Sets the return code
 * \param[in] return_code Value of return code
 */
void message_impl::set_return_code(e_return_code return_code)
{
    m_return_code = return_code;
}

/**
 * \brief Sets the payload and length
 * \param[in] payload Vector of payload data
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
void message_impl::set_payload(ara::core::Vector<uint8_t> payload)
{
    m_payload = payload;
}

/**
 * \brief Sets the event ID
 * \param[in] event_id Value of event ID
 */
void message_impl::set_event_id(event_id_t event_id)
{
    m_method_id = event_id;
}

/**
 * \brief Sets the request ID
 * \param[in] request_id Value of request ID
 */
void message_impl::set_request_id(request_id_t request_id)
{
    this->set_client_id(static_cast<client_id_t>((request_id & 0xFFFF0000) >> 16U));
    this->set_session_id(static_cast<session_id_t>(request_id & 0x0000FFFFU));
}

/**
 * \brief Sets the message components
 * \param[in] byte_data Vector of byte data
 * \param[in] serializer Message serializer type
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
void message_impl::convert_to_message(ara::core::Vector<uint8_t> byte_data, e_serializer serializer)
{
    if (SOMEIP_HDR_LEN <= byte_data.size())
    {
        uint8_t header_len  = SIGNALBASED_HDR_FULL_LEN;
        uint8_t payload_idx = IDX_SIGNAL_BASED_PAYLOAD;
        m_service_id        = static_cast<service_id_t>(
            static_cast<service_id_t>(static_cast<service_id_t>(byte_data[0U]) << 8U)
            | static_cast<service_id_t>(byte_data[1U]));
        m_method_id = static_cast<method_id_t>(static_cast<method_id_t>(static_cast<method_id_t>(byte_data[2U]) << 8U)
                                               | static_cast<method_id_t>(byte_data[3U]));
        m_length    = (static_cast<length_t>(byte_data[4U]) << 24U) | (static_cast<length_t>(byte_data[5U]) << 16U)
                   | (static_cast<length_t>(byte_data[6U]) << 8U) | static_cast<length_t>(byte_data[7U]);
        if (e_serializer::E_SOMEIP == serializer)
        {
            header_len  = SOMEIP_HDR_FULL_LEN;
            payload_idx = IDX_PAYLOAD;
            if (SOMEIP_HDR_FULL_LEN <= byte_data.size())
            {
                m_client_id = static_cast<client_id_t>(
                    static_cast<client_id_t>(static_cast<client_id_t>(byte_data[8U]) << 8U)
                    | static_cast<client_id_t>(byte_data[9U]));
                m_session_id = static_cast<session_id_t>(
                    static_cast<session_id_t>(static_cast<session_id_t>(byte_data[10U]) << 8U)
                    | static_cast<session_id_t>(byte_data[11U]));
                m_protocol_version  = byte_data[12U];
                m_interface_version = byte_data[13U];
                m_msg_type          = static_cast<e_message_type>(byte_data[14U]);
                m_return_code       = static_cast<e_return_code>(byte_data[15U]);
            }
        }
        if (header_len < byte_data.size())
        {
            const size_t payload_len = byte_data.size() - header_len;
            try
            {
                m_payload.reserve(payload_len);
                m_payload.resize(payload_len);
                static_cast<void>(memcpy(m_payload.data(), byte_data.data() + payload_idx, payload_len));
            }
            catch (std::exception& e)
            {
                LOG_ERROR("exception occurred:" << e.what())
            }
        }
    }
}

/**
 * \brief Retrieves the service ID
 * \return Value of service ID in uint16_t format
 */
service_id_t message_impl::get_service_id()
{
    return m_service_id;
}

/**
 * \brief Retrieves the instance ID
 * \return Value of instance ID in uint16_t format
 */
instance_id_t message_impl::get_instance_id()
{
    return m_instance_id;
}

/**
 * \brief Retrieves the method ID
 * \return Value of method ID in uint16_t format
 */
method_id_t message_impl::get_method_id()
{
    return m_method_id;
}

/**
 * \brief Retrieves the message length
 * \return Value of length in uint32_t format
 */
length_t message_impl::get_length()
{
    return m_length;
}

/**
 * \brief Retrieves the client ID
 * \return Value of client ID in uint16_t format
 */
client_id_t message_impl::get_client_id()
{
    return m_client_id;
}

/**
 * \brief Retrieves the session ID
 * \return Value of session ID in uint16_t format
 */
session_id_t message_impl::get_session_id()
{
    return m_session_id;
}

/**
 * \brief Retrieves the protocol version
 * \return Value of protocol version in uint8_t format
 */
protocol_ver_t message_impl::get_protocol_version()
{
    return m_protocol_version;
}

/**
 * \brief Retrieves the interface version
 * \return Value of interface version in uint8_t format
 */
interface_ver_t message_impl::get_interface_version()
{
    return m_interface_version;
}

/**
 * \brief Retrieves the message type
 * \return Value of message type (enum) in uint8_t format
 */
e_message_type message_impl::get_message_type()
{
    return m_msg_type;
}

/**
 * \brief Retrieves the return code
 * \return Value of return code (enum) in uint8_t format
 */
e_return_code message_impl::get_return_code()
{
    return m_return_code;
}

/**
 * \brief Retrieves the message ID
 * \return Value of message ID in uint32_t format
 */
message_id_t message_impl::get_message_id() const
{
    return (static_cast<message_id_t>(this->m_service_id) << (sizeof(method_id_t) * 8U))
           | static_cast<message_id_t>(this->m_method_id);
}

/**
 * \brief Retrieves the payload
 * \return Vector of payload data
 */
ara::core::Vector<uint8_t> message_impl::get_payload()
{
    return m_payload;
}

/**
 * \brief Retrieves the event ID
 * \return Value of event ID in uint16_t format
 */
event_id_t message_impl::get_event_id()
{
    return this->m_method_id;
}

/**
 * \brief Retrieves the request ID
 * \return Value of request ID in uint32_t format
 */
request_id_t message_impl::get_request_id()
{
    return (static_cast<request_id_t>(this->m_client_id) << 16U) | static_cast<request_id_t>(this->m_session_id);
}

/**
 * \brief Converts the message vector to bytes
 * \param[in] p_vector Destination vector of converted message
 * \param[in] serializer Message serializer type
 */
void message_impl::convert_to_bytes(ara::core::Vector<uint8_t>& p_vector, e_serializer serializer)
{
    ara::com::someip::vector_converter_impl converter;

    converter.convert_to_bytes(m_service_id);
    converter.convert_to_bytes(m_method_id);
    converter.convert_to_bytes(m_length);
    if (e_serializer::E_SOMEIP == serializer)
    {
        converter.convert_to_bytes(m_client_id);
        converter.convert_to_bytes(m_session_id);
        converter.convert_to_bytes(m_protocol_version);
        converter.convert_to_bytes(m_interface_version);
        converter.convert_to_bytes(static_cast<uint8_t>(m_msg_type));
        converter.convert_to_bytes(static_cast<uint8_t>(m_return_code));
    }
    converter.set_converted(p_vector);
    size_t prev_size = p_vector.size();
    try
    {
        p_vector.resize(prev_size + m_payload.size());
        static_cast<void>(memcpy(p_vector.data() + prev_size, m_payload.data(), m_payload.size()));
    }
    catch (std::exception& e)
    {
        LOG_ERROR("exception occurred:" << e.what())
    }
}

} // namespace someip
} // namespace com
} // namespace ara
