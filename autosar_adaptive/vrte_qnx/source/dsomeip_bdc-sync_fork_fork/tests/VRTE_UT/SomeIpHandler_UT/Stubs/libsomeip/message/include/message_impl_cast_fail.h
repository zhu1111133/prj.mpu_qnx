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

#ifndef UT_SOMEIP_LIB_MSG_H
#define UT_SOMEIP_LIB_MSG_H

#include "log_manager.h"
#include "message.h"
#include "primitive_types.h"

#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <deque>
#include <iomanip>
#include <iostream>

// This file is used to fail dynamic_pointer_cast of message_impl class.
namespace ara
{
namespace com
{
namespace someip
{
class message_impl_cast_fail : public message
{
public:
    message_impl_cast_fail();
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    message_impl_cast_fail(ara::core::Vector<uint8_t> byte_data, e_serializer serializer = e_serializer::E_SOMEIP);
    virtual ~message_impl_cast_fail();
    // rule of five
    message_impl_cast_fail& operator=(const message_impl_cast_fail&) = delete;
    message_impl_cast_fail& operator=(message_impl_cast_fail&&) = delete;

    void set_serializer(e_serializer serializer) override;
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
    void set_message(ara::core::Vector<uint8_t>&& message) override;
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
    ara::core::Vector<uint8_t> get_message() override;
    event_id_t get_event_id() override;
    request_id_t get_request_id() override;

    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    void convert_to_message(ara::core::Vector<uint8_t> byte_data, e_serializer serializer = e_serializer::E_SOMEIP);

protected:
    /* RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "The default constructor member initialization is not required.", false) */
    message_impl_cast_fail(const message_impl_cast_fail&) = default;
    message_impl_cast_fail(message_impl_cast_fail&&)      = default;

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

    ara::core::Vector<uint8_t> m_message{};

    instance_id_t m_instance_id = 0U;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
