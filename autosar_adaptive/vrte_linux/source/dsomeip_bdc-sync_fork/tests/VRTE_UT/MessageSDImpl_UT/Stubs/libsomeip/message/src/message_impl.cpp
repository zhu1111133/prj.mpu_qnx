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

/**
 * \brief Constructor
 * \param[in] byte_data Vector of message data
 * \param[in] serializer Message serializer type
 */
message_impl::message_impl(ara::core::Vector<uint8_t>&& byte_data, e_serializer serializer)
{
    // convert_to_message(byte_data, serializer);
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
    
}

/**
 * \brief Sets the instance ID
 * \param[in] inst_id Value of instance ID
 */
void message_impl::set_instance_id(instance_id_t inst_id)
{

}

/**
 * \brief Sets the method ID
 * \param[in] method_id Value of method ID
 */
void message_impl::set_method_id(method_id_t method_id)
{

}

/**
 * \brief Sets the message length
 * \param[in] len Value of message length
 */
void message_impl::set_length(length_t len)
{

}

/**
 * \brief Sets the client ID
 * \param[in] client_id Value of client ID
 */
void message_impl::set_client_id(client_id_t client_id)
{

}

/**
 * \brief Sets the session ID
 * \param[in] session_id Value of session ID
 */
void message_impl::set_session_id(session_id_t session_id)
{

}

/**
 * \brief Sets the protocol version
 * \param[in] pro_version Value of protocol version
 */
void message_impl::set_protocol_version(protocol_ver_t pro_version)
{

}

/**
 * \brief Sets the interface version
 * \param[in] if_version Value of interface version
 */
void message_impl::set_interface_version(interface_ver_t if_version)
{

}

/**
 * \brief Sets the message type
 * \param[in] msg_type Value of message type
 */
void message_impl::set_message_type(e_message_type msg_type)
{

}

/**
 * \brief Sets the return code
 * \param[in] return_code Value of return code
 */
void message_impl::set_return_code(e_return_code return_code)
{

}

/**
 * \brief Sets the payload and length
 * \param[in] payload Vector of payload data
 */
void message_impl::set_payload(ara::core::Vector<uint8_t> payload)
{

}

/**
 * \brief Sets the event ID
 * \param[in] event_id Value of event ID
 */
void message_impl::set_event_id(event_id_t event_id)
{

}

/**
 * \brief Sets the request ID
 * \param[in] request_id Value of request ID
 */
void message_impl::set_request_id(request_id_t request_id)
{

}

/**
 * \brief Sets the message components
 * \param[in] byte_data Vector of byte data
 * \param[in] serializer Message serializer type
 */
void message_impl::convert_to_message(ara::core::Vector<uint8_t>& byte_data, e_serializer serializer)
{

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
message_id_t message_impl::get_message_id()
{
    return (this->m_service_id << sizeof(method_t) * 8) | (this->m_method_id);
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
    return (this->m_client_id << 16) | this->m_session_id;
}

/**
 * \brief Converts the message vector to bytes
 * \param[in] p_vector Destination vector of converted message
 * \param[in] serializer Message serializer type
 */
void message_impl::convert_to_bytes(ara::core::Vector<uint8_t>& p_vector, e_serializer serializer)
{
    // Message ID
    p_vector.emplace_back(0xFF);
    p_vector.emplace_back(0xFF);
    p_vector.emplace_back(0x81);
    p_vector.emplace_back(0x00);

    // Length
    p_vector.emplace_back(0x00);
    p_vector.emplace_back(0x00);
    p_vector.emplace_back(0x00);
    p_vector.emplace_back(0x33);

    // Request ID
    p_vector.emplace_back(0x00);
    p_vector.emplace_back(0x00);
    p_vector.emplace_back(0x00);
    p_vector.emplace_back(0x01);

    //Protocol
    p_vector.emplace_back(0x01);
    
    // Interface
    p_vector.emplace_back(0x01);
    
    // Message Type
    p_vector.emplace_back(0x02);

    // Return Code
    p_vector.emplace_back(0x00);
}

} // namespace someip
} // namespace com
} // namespace ara
