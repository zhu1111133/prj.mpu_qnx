//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#include "message_impl_cast_fail.h"

#include "defines.h"
#include "enumeration_types.h"
#include "vector_converter_impl.h"

#include <exception>

// This file is used to fail dynamic_pointer_cast of message_impl class.
namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
message_impl_cast_fail::message_impl_cast_fail()
{
}

/**
 * \brief Constructor
 * \param[in] byte_data Vector of message data
 * \param[in] serializer Message serializer type
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
message_impl_cast_fail::message_impl_cast_fail(ara::core::Vector<uint8_t> byte_data, e_serializer serializer)
{
}

/**
 * \brief Destructor
 */
message_impl_cast_fail::~message_impl_cast_fail()
{
}

/**
 * \brief Sets the service ID
 * \param[in] svc_id Value of service ID
 */
void message_impl_cast_fail::set_service_id(service_id_t svc_id)
{
    m_service_id = svc_id;
}

/**
 * \brief Sets the instance ID
 * \param[in] inst_id Value of instance ID
 */
void message_impl_cast_fail::set_instance_id(instance_id_t inst_id)
{
    m_instance_id = inst_id;
}

/**
 * \brief Sets the method ID
 * \param[in] method_id Value of method ID
 */
void message_impl_cast_fail::set_method_id(method_id_t method_id)
{
    m_method_id = method_id;
}

/**
 * \brief Sets the message length
 * \param[in] len Value of message length
 */
void message_impl_cast_fail::set_length(length_t len)
{
}

/**
 * \brief Sets the client ID
 * \param[in] client_id Value of client ID
 */
void message_impl_cast_fail::set_client_id(client_id_t client_id)
{
}

/**
 * \brief Sets the session ID
 * \param[in] session_id Value of session ID
 */
void message_impl_cast_fail::set_session_id(session_id_t session_id)
{
}

/**
 * \brief Sets the protocol version
 * \param[in] pro_version Value of protocol version
 */
void message_impl_cast_fail::set_protocol_version(protocol_ver_t pro_version)
{
    m_protocol_version = pro_version;
}

/**
 * \brief Sets the interface version
 * \param[in] if_version Value of interface version
 */
void message_impl_cast_fail::set_interface_version(interface_ver_t if_version)
{
    m_interface_version = if_version;
}

/**
 * \brief Sets the message type
 * \param[in] msg_type Value of message type
 */
void message_impl_cast_fail::set_message_type(e_message_type msg_type)
{
    m_msg_type = msg_type;
}

/**
 * \brief Sets the return code
 * \param[in] return_code Value of return code
 */
void message_impl_cast_fail::set_return_code(e_return_code return_code)
{
}

/**
 * \brief Sets the message and length
 * \param[in] message Vector of message data
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
void message_impl_cast_fail::set_message(ara::core::Vector<uint8_t>&& message)
{
}

/**
 * \brief Sets the event ID
 * \param[in] event_id Value of event ID
 */
void message_impl_cast_fail::set_event_id(event_id_t event_id)
{
}

/**
 * \brief Sets the request ID
 * \param[in] request_id Value of request ID
 */
void message_impl_cast_fail::set_request_id(request_id_t request_id)
{
}

/**
 * \brief Sets the serializer
 * \param[in] serializer Value of serializer
 */
void message_impl_cast_fail::set_serializer(e_serializer serializer)
{
}

/**
 * \brief Retrieves the service ID
 * \return Value of service ID in uint16_t format
 */
service_id_t message_impl_cast_fail::get_service_id()
{
    return m_service_id;
}

/**
 * \brief Retrieves the instance ID
 * \return Value of instance ID in uint16_t format
 */
instance_id_t message_impl_cast_fail::get_instance_id()
{
    return m_instance_id;
}

/**
 * \brief Retrieves the method ID
 * \return Value of method ID in uint16_t format
 */
method_id_t message_impl_cast_fail::get_method_id()
{
    return m_method_id;
}

/**
 * \brief Retrieves the message length
 * \return Value of length in uint32_t format
 */
length_t message_impl_cast_fail::get_length()
{
    return m_length;
}

/**
 * \brief Retrieves the client ID
 * \return Value of client ID in uint16_t format
 */
client_id_t message_impl_cast_fail::get_client_id()
{
    return m_client_id;
}

/**
 * \brief Retrieves the session ID
 * \return Value of session ID in uint16_t format
 */
session_id_t message_impl_cast_fail::get_session_id()
{
    return m_session_id;
}

/**
 * \brief Retrieves the protocol version
 * \return Value of protocol version in uint8_t format
 */
protocol_ver_t message_impl_cast_fail::get_protocol_version()
{
    return m_protocol_version;
}

/**
 * \brief Retrieves the interface version
 * \return Value of interface version in uint8_t format
 */
interface_ver_t message_impl_cast_fail::get_interface_version()
{
    return m_interface_version;
}

/**
 * \brief Retrieves the message type
 * \return Value of message type (enum) in uint8_t format
 */
e_message_type message_impl_cast_fail::get_message_type()
{
    return m_msg_type;
}

/**
 * \brief Retrieves the return code
 * \return Value of return code (enum) in uint8_t format
 */
e_return_code message_impl_cast_fail::get_return_code()
{
    return m_return_code;
}

/**
 * \brief Retrieves the message
 * \return Vector of message data
 */
ara::core::Vector<uint8_t> message_impl_cast_fail::get_message()
{
    return m_message;
}

/**
 * \brief Retrieves the event ID
 * \return Value of event ID in uint16_t format
 */
event_id_t message_impl_cast_fail::get_event_id()
{
    return this->m_method_id;
}

/**
 * \brief Retrieves the request ID
 * \return Value of request ID in uint32_t format
 */
request_id_t message_impl_cast_fail::get_request_id()
{
    return (static_cast<request_id_t>(this->m_client_id) << 16U) | static_cast<request_id_t>(this->m_session_id);
}

} // namespace someip
} // namespace com
} // namespace ara
