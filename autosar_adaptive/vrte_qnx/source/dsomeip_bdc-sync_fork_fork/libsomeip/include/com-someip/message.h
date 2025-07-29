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

#ifndef SOMEIP_IF_MSG_H
#define SOMEIP_IF_MSG_H

#include "enumeration_types.h"
#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Abstract message class, all the methods are pure virtual methods
 */
class message
{
public:
    /**
     * \brief serializer setter
     * \param[in] serialize value to set to
     */
    virtual void set_serializer(e_serializer serializer) = 0;
    /**
     * \brief svc_id setter
     * \param[in] svc_id value to set to
     */
    virtual void set_service_id(service_id_t svc_id) = 0;
    /**
     * \brief inst_id setter
     * \param[in] inst_id value to set to
     */
    virtual void set_instance_id(instance_id_t inst_id) = 0;
    /**
     * \brief method_id setter
     * \param[in] method_id value to set to
     */
    virtual void set_method_id(method_id_t method_id) = 0;
    /**
     * \brief event_id setter
     * \param[in] event_id value to set to
     */
    virtual void set_event_id(event_id_t event_id) = 0;
    /**
     * \brief length setter
     * \param[in] len value to set to
     */
    virtual void set_length(length_t len) = 0;
    /**
     * \brief client_id setter
     * \param[in] client_id value to set to
     */
    virtual void set_client_id(client_id_t client_id) = 0;
    /**
     * \brief session_id setter
     * \param[in] session_id value to set to
     */
    virtual void set_session_id(session_id_t session_id) = 0;
    /**
     * \brief request_id setter
     * \param[in] request_id value to set to
     */
    virtual void set_request_id(request_id_t request_id) = 0;
    /**
     * \brief protocol version setter
     * \param[in] pro_version value to set to
     */
    virtual void set_protocol_version(protocol_ver_t pro_version) = 0;
    /**
     * \brief interface version setter
     * \param[in] if_version value to set to
     */
    virtual void set_interface_version(interface_ver_t if_version) = 0;
    /**
     * \brief return_code setter
     * \param[in] return_code value to set to
     */
    virtual void set_return_code(e_return_code return_code) = 0;
    /**
     * \brief message setter
     * \param[in] message value to set to
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    virtual void set_message(ara::core::Vector<uint8_t>&& message) = 0;
    /**
     * \brief msg_type setter
     * \param[in] msg_type value to set to
     */
    virtual void set_message_type(e_message_type msg_type) = 0;
    /**
     * \brief service_id getter
     * \return service_id
     */
    virtual service_id_t get_service_id() = 0;
    /**
     * \brief instance_id getter
     * \return instance_id
     */
    virtual instance_id_t get_instance_id() = 0;
    /**
     * \brief method_id getter
     * \return method_id
     */
    virtual method_id_t get_method_id() = 0;
    /**
     * \brief event_id getter
     * \return event_id
     */
    virtual event_id_t get_event_id() = 0;
    /**
     * \brief length getter
     * \return length
     */
    virtual length_t get_length() = 0;
    /**
     * \brief client_id getter
     * \return client_id
     */
    virtual client_id_t get_client_id() = 0;
    /**
     * \brief session_id getter
     * \return session_id
     */
    virtual session_id_t get_session_id() = 0;
    /**
     * \brief request_id getter
     * \return request_id
     */
    virtual request_id_t get_request_id() = 0;
    /**
     * \brief protocol version getter
     * \return protocol_version
     */
    virtual protocol_ver_t get_protocol_version() = 0;
    /**
     * \brief interface version getter
     * \return interface_version
     */
    virtual interface_ver_t get_interface_version() = 0;
    /**
     * \brief return code getter
     * \return return_code
     */
    virtual e_return_code get_return_code() = 0;
    /**
     * \brief message getter
     * \return message
     */
    virtual ara::core::Vector<uint8_t> get_message() = 0;
    /**
     * \brief message type getter
     * \return message_type
     */
    virtual e_message_type get_message_type() = 0;
    /**
     * \brief Deleted
     */
    message& operator=(const message&) = delete;
    /**
     * \brief Deleted
     */
    message& operator=(message&&) = delete;

protected:
    message()               = default;
    ~message()              = default;
    message(const message&) = default;
    message(message&&)      = default;
};
} // namespace someip
} // namespace com
} // namespace ara

#endif
