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
class message_impl : public message
{
public:
    message_impl();
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    message_impl(ara::core::Vector<uint8_t> byte_data, e_serializer serializer = e_serializer::E_SOMEIP);
    virtual ~message_impl();
    // rule of five
    message_impl& operator=(const message_impl&) = delete;
    message_impl& operator=(message_impl&&)      = delete;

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
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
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
    message_id_t get_message_id() const;
    ara::core::Vector<uint8_t> get_payload() override;
    event_id_t get_event_id() override;
    request_id_t get_request_id() override;

    void convert_to_bytes(ara::core::Vector<uint8_t>& p_vector, e_serializer serializer = e_serializer::E_SOMEIP);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    void convert_to_message(ara::core::Vector<uint8_t> byte_data, e_serializer serializer = e_serializer::E_SOMEIP);

protected:
    /* RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "The default constructor member initialization is not required.", false) */
    message_impl(const message_impl&) = default;
    message_impl(message_impl&&)      = default;

private:
    service_id_t m_service_id           = 0U;
    method_id_t m_method_id             = 0U;
    length_t m_length                   = 0U;
    client_id_t m_client_id             = 0U;
    session_id_t m_session_id           = 0U;
    protocol_ver_t m_protocol_version   = 1U;
    interface_ver_t m_interface_version = 0U;
    e_message_type m_msg_type           = static_cast<e_message_type>(0U);
    e_return_code m_return_code         = static_cast<e_return_code>(0U);

    ara::core::Vector<uint8_t> m_payload{};

    instance_id_t m_instance_id = 0U;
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
            << "payload size:" << value->get_payload().size();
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
            << "payload size:" << value->get_payload().size();
    }
    return out;
}

} // namespace someip
} // namespace com
} // namespace ara

#endif
