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

#ifndef SOMEIP_LIB_MSG_H
#define SOMEIP_LIB_MSG_H

#include "log_manager.h"
#include "message.h"
#include "primitive_types.h"

#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <deque>
#include <iomanip>
#include <iostream>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Message Implementation class, based on abstract class message
 */
class message_impl : public message
{
public:
    /**
     * \brief Constructor
     */
    message_impl();
    /**
     * \brief Constructor
     * \param[in] size Size of message vector to be allocated
     * \param[in] serializer Message serializer type
     */
    message_impl(std::size_t size, e_serializer serializer = e_serializer::E_SOMEIP);
    /**
     * \brief Constructor
     * \param[in] byte_data Vector of message data
     * \param[in] serializer Message serializer type
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    message_impl(ara::core::Vector<uint8_t> byte_data, e_serializer serializer = e_serializer::E_SOMEIP);
    /**
     * \brief Destructor
     */
    virtual ~message_impl();
    // rule of five
    /**
     * \brief This function is deleted
     */
    message_impl& operator=(const message_impl&) = delete;
    /**
     * \brief This function is deleted
     */
    message_impl& operator=(message_impl&&) = delete;
    /**
     * \brief serializer setter
     * \param[in] serialize value to set to
     */
    void set_serializer(e_serializer serializer) override;
    /**
     * \brief Sets the service ID
     * \param[in] svc_id Value of service ID
     */
    void set_service_id(service_id_t svc_id) override;
    /**
     * \brief Sets the instance ID
     * \param[in] inst_id Value of instance ID
     */
    void set_instance_id(instance_id_t inst_id) override;
    /**
     * \brief Sets the method ID
     * \param[in] method_id Value of method ID
     */
    void set_method_id(method_id_t method_id) override;
    /**
     * \brief Sets the message length
     * \param[in] len Value of message length
     */
    void set_length(length_t len) override;
    /**
     * \brief Sets the client ID
     * \param[in] client_id Value of client ID
     */
    void set_client_id(client_id_t client_id) override;
    /**
     * \brief Sets the session ID
     * \param[in] session_id Value of session ID
     */
    void set_session_id(session_id_t session_id) override;
    /**
     * \brief Sets the protocol version
     * \param[in] pro_version Value of protocol version
     */
    void set_protocol_version(protocol_ver_t pro_version) override;
    /**
     * \brief Sets the interface version
     * \param[in] if_version Value of interface version
     */
    void set_interface_version(interface_ver_t if_version) override;
    /**
     * \brief Sets the message type
     * \param[in] msg_type Value of message type
     */
    void set_message_type(e_message_type msg_type) override;
    /**
     * \brief Sets the return code
     * \param[in] return_code Value of return code
     */
    void set_return_code(e_return_code return_code) override;
    /**
     * \brief Sets the message packet
     * \param[in] message Vector of message packet
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    void set_message(ara::core::Vector<uint8_t>&& message) override;
    /**
     * \brief Sets the event ID
     * \param[in] event_id Value of event ID
     */
    void set_event_id(event_id_t event_id) override;
    /**
     * \brief Sets the request ID
     * \param[in] request_id Value of request ID
     */
    void set_request_id(request_id_t request_id) override;
    /**
     * \brief Retrieves the service ID
     * \return Value of service ID in uint16_t format
     */
    service_id_t get_service_id() override;
    /**
     * \brief Retrieves the instance ID
     * \return Value of instance ID in uint16_t format
     */
    instance_id_t get_instance_id() override;
    /**
     * \brief Retrieves the method ID
     * \return Value of method ID in uint16_t format
     */
    method_id_t get_method_id() override;
    /**
     * \brief Retrieves the message length
     * \return Value of length in uint32_t format
     */
    length_t get_length() override;
    /**
     * \brief Retrieves the client ID
     * \return Value of client ID in uint16_t format
     */
    client_id_t get_client_id() override;
    /**
     * \brief Retrieves the session ID
     * \return Value of session ID in uint16_t format
     */
    session_id_t get_session_id() override;
    /**
     * \brief Retrieves the protocol version
     * \return Value of protocol version in uint8_t format
     */
    protocol_ver_t get_protocol_version() override;
    /**
     * \brief Retrieves the interface version
     * \return Value of interface version in uint8_t format
     */
    interface_ver_t get_interface_version() override;
    /**
     * \brief Retrieves the message type
     * \return Value of message type (enum) in uint8_t format
     */
    e_message_type get_message_type() override;
    /**
     * \brief Retrieves the return code
     * \return Value of return code (enum) in uint8_t format
     */
    e_return_code get_return_code() override;
    /**
     * \brief Retrieves the message ID
     * \return Value of message ID in uint32_t format
     */
    message_id_t get_message_id() const;
    /**
     * \brief Retrieves the message
     * \return Vector of message data
     */
    ara::core::Vector<uint8_t> get_message() override;
    /**
     * \brief Retrieves the event ID
     * \return Value of event ID in uint16_t format
     */
    event_id_t get_event_id() override;
    /**
     * \brief Retrieves the request ID
     * \return Value of request ID in uint32_t format
     */
    request_id_t get_request_id() override;

protected:
    /* RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "The default constructor member initialization is not required.", false) */
    message_impl(const message_impl&) = default;
    message_impl(message_impl&&)      = default;
    ara::core::Vector<uint8_t> m_message{};

private:
    e_serializer m_serializer         = e_serializer::E_SOMEIP;
    instance_id_t m_instance_id       = 0U;
    interface_ver_t m_version         = 0U;
};

/**
 * \brief Overload of operator << for logging
 * \param[out] out Log stream
 * \param[in] value Message type
 * \return Log stream value
 */
inline ara::log::LogStream& operator<<(ara::log::LogStream& out, e_message_type value)
{
    ara::core::String str = "";

    switch (value)
    {
    case e_message_type::REQUEST:
        str = "REQUEST (0x00)";
        break;
    case e_message_type::REQUEST_NO_RETURN:
        str = "REQUEST_NO_RETURN (0x01)";
        break;
    case e_message_type::NOTIFICATION:
        str = "NOTIFICATION (0x02)";
        break;
    case e_message_type::RESPONSE:
        str = "RESPONSE (0x80)";
        break;
    case e_message_type::ERROR:
        str = "ERROR (0x81)";
        break;
    case e_message_type::TP_REQUEST:
        str = "TP_REQUEST (0x20)";
        break;
    case e_message_type::TP_REQUEST_NO_RETURN:
        str = "TP_REQUEST_NO_RETURN (0x21)";
        break;
    case e_message_type::TP_NOTIFICATION:
        str = "TP_NOTIFICATION (0x22)";
        break;
    case e_message_type::TP_RESPONSE:
        str = "TP_RESPONSE (0xA0)";
        break;
    case e_message_type::TP_ERROR:
        str = "TP_ERROR (0xA1)";
        break;
    default:
        break;
    }

    return (out << str.c_str());
}

/**
 * \brief  Overload of operator << for logging
 * \param[out] out Log stream
 * \param[in] value Return code
 * \return Log stream value
 */
inline ara::log::LogStream& operator<<(ara::log::LogStream& out, e_return_code value)
{
    ara::core::String str = "";

    switch (value)
    {
    case e_return_code::E_OK:
        str = "E_OK (0x00)";
        break;
    case e_return_code::E_NOT_OK:
        str = "E_NOT_OK (0x01)";
        break;
    case e_return_code::E_UNKNOWN_SERVICE:
        str = "E_UNKNOWN_SERVICE (0x02)";
        break;
    case e_return_code::E_UNKNOWN_METHOD:
        str = "E_UNKNOWN_METHOD (0x03)";
        break;
    case e_return_code::E_NOT_READY:
        str = "E_NOT_READY (0x04)";
        break;
    case e_return_code::E_NOT_REACHABLE:
        str = "E_NOT_REACHABLE (0x05)";
        break;
    case e_return_code::E_TIMEOUT:
        str = "E_TIMEOUT (0x06)";
        break;
    case e_return_code::E_WRONG_PROTOCOL_VERSION:
        str = "E_WRONG_PROTOCOL_VERSION (0x07)";
        break;
    case e_return_code::E_WRONG_INTERFACE_VERSION:
        str = "E_WRONG_INTERFACE_VERSION (0x08)";
        break;
    case e_return_code::E_MALFORMED_MESSAGE:
        str = "E_MALFORMED_MESSAGE (0x09)";
        break;
    case e_return_code::E_WRONG_MESSAGE_TYPE:
        str = "E_WRONG_MESSAGE_TYPE (0x0A)";
        break;
    case e_return_code::E_E2E_REPEATED:
        str = "E_E2E_REPEATED (0x0B)";
        break;
    case e_return_code::E_E2E_WRONG_SEQUENCE:
        str = "E_E2E_WRONG_SEQUENCE (0x0C)";
        break;
    case e_return_code::E_E2E:
        str = "E_E2E (0x0D)";
        break;
    case e_return_code::E_E2E_NOT_AVAILABLE:
        str = "E_E2E_NOT_AVAILABLE (0x0E)";
        break;
    case e_return_code::E_E2E_NO_NEW_DATA:
        str = "E_E2E_NO_NEW_DATA (0x0F)";
        break;
    default:
        break;
    }

    return (out << str.c_str());
}

/**
 * \brief  Overload of operator << for logging
 * \param[out] out Log stream
 * \param[in] value Message shared ptr
 * \return Log stream value
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
inline ara::log::LogStream& operator<<(ara::log::LogStream& out, std::shared_ptr<message> value)
{
    if (value)
    {
        ara::core::String msg_type = "method";
        bool is_event              = (value->get_event_id() & 0x8000U) > 0U;
        if (is_event)
        {
            msg_type = "event";
        }
        out << "[" << msg_type << "] service:" << HEX_FORMAT(value->get_service_id())
            << "instance:" << HEX_FORMAT(value->get_instance_id()) << msg_type + ":"
            << HEX_FORMAT(value->get_event_id()) << "length:" << value->get_length()
            << "client:" << HEX_FORMAT(value->get_client_id()) << "session:" << HEX_FORMAT(value->get_session_id())
            << "protocol version:" << HEX_FORMAT(value->get_protocol_version())
            << "interface version:" << HEX_FORMAT(value->get_interface_version()) << "message type:";
        /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Since operations with << are not used in the context of arithmetic operations, they do not fall under the case of concern with the use of enum or enum class.", true) */
        out << value->get_message_type() << "return code:" << value->get_return_code()
            << "message size:" << value->get_message().size();
    }
    return out;
}

/**
 * \brief  Overload of operator << for logging
 * \param[out] out Log stream
 * \param[in] value Message_impl shared ptr
 * \return Log stream value
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
inline ara::log::LogStream& operator<<(ara::log::LogStream& out, std::shared_ptr<message_impl> value)
{
    if (value)
    {
        ara::core::String msg_type = "method";
        bool is_event              = (value->get_event_id() & 0x8000U) > 0U;
        if (is_event)
        {
            msg_type = "event";
        }
        out << "[" << msg_type << "] service:" << HEX_FORMAT(value->get_service_id())
            << "instance:" << HEX_FORMAT(value->get_instance_id()) << msg_type + ":"
            << HEX_FORMAT(value->get_event_id()) << "length:" << value->get_length()
            << "client:" << HEX_FORMAT(value->get_client_id()) << "session:" << HEX_FORMAT(value->get_session_id())
            << "protocol version:" << HEX_FORMAT(value->get_protocol_version())
            << "interface version:" << HEX_FORMAT(value->get_interface_version()) << "message type:";
        /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Since operations with << are not used in the context of arithmetic operations, they do not fall under the case of concern with the use of enum or enum class.", true) */
        out << value->get_message_type() << "return code:" << value->get_return_code()
            << "message size:" << value->get_message().size();
    }
    return out;
}

} // namespace someip
} // namespace com
} // namespace ara

#endif
