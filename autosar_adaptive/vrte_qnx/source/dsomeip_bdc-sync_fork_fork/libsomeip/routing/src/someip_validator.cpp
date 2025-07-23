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

#include "someip_validator.h"

namespace ara
{
namespace com
{
namespace someip
{
validation_fn_t someip_validator::m_function_list{{someip_validator::is_valid_protocol_version,
                                                   someip_validator::is_valid_msg_type,
                                                   someip_validator::is_valid_return_code,
                                                   someip_validator::is_valid_request_id}};

e_return_code someip_validator::validate_someip_message(ara::core::Vector<uint8_t>& msg_vec,
                                                        bool is_reliable,
                                                        const ip_endpoint_t& src_endpoint,
                                                        const ip_endpoint_t& dst_endpoint,
                                                        instance_id_t instance_id,
                                                        major_version_t major,
                                                        bool& signal_based)
{
    e_return_code return_code = e_return_code::E_OK;
    if ((!msg_vec.empty()) && (msg_vec.size() > 7U))
    {
        return_code
            = validate_message(msg_vec, is_reliable, src_endpoint, dst_endpoint, instance_id, major, signal_based);
        if ((e_return_code::E_OK != return_code) && (e_return_code::E_NOT_OK != return_code))
        {
            service_id_t service_id = static_cast<service_id_t>(
                static_cast<service_id_t>(static_cast<service_id_t>(msg_vec[IDX_SERVICE_ID]) << 8U)
                | static_cast<service_id_t>(msg_vec[IDX_SERVICE_ID + 1U]));
            method_id_t method_id = static_cast<method_id_t>(
                static_cast<method_id_t>(static_cast<method_id_t>(msg_vec[IDX_METHOD_ID]) << 8U)
                | static_cast<method_id_t>(msg_vec[IDX_METHOD_ID + 1U]));
            bool is_event = (msg_vec[IDX_METHOD_ID] & 0x80U) > 0U;
            log_error(return_code, service_id, method_id, dst_endpoint, is_event);
        }
    }
    else
    {
        LOG_ERROR("invalid SOMEIP message : invalid message size { message_size: "
                  << msg_vec.size() << "src_addr:" << src_endpoint.first << "src_port:" << src_endpoint.second << "}")
        return_code = e_return_code::E_NOT_OK;
    }
    return return_code;
}

/**
 * \brief Helper function for validating received someip message
 * \param[out] msg_vec Received vector message
 * \param[in] is_reliable True if TCP, otherwise False
 * \param[in] scr_endpoint source endpoint of the sender
 * \param[in] dst_endpoint destination endpoint of the sender
 * \param[in] instance_id instance id of the someip message
 * \param[in] major Major version of the service or service instance
 * \param[out] signal_based True if serializer is signalBased, otherwise False
 */
e_return_code someip_validator::validate_message(ara::core::Vector<uint8_t>& msg_vec,
                                                 bool is_reliable,
                                                 const ip_endpoint_t& src_endpoint,
                                                 const ip_endpoint_t& dst_endpoint,
                                                 instance_id_t instance_id,
                                                 major_version_t major,
                                                 bool& signal_based)
{
    bool is_event           = (msg_vec[IDX_METHOD_ID] & 0x80U) > 0U;
    service_id_t service_id = static_cast<service_id_t>(
        static_cast<service_id_t>(static_cast<service_id_t>(msg_vec[IDX_SERVICE_ID]) << 8U)
        | static_cast<service_id_t>(msg_vec[IDX_SERVICE_ID + 1U]));
    method_id_t method_id = static_cast<method_id_t>(
        static_cast<method_id_t>(static_cast<method_id_t>(msg_vec[IDX_METHOD_ID]) << 8U)
        | static_cast<method_id_t>(msg_vec[IDX_METHOD_ID + 1U]));
    e_message_type msg_type = static_cast<e_message_type>(msg_vec[IDX_MESSAGE_TYPE]);
    /* RULECHECKER_comment(1, 4, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    LOG_DEBUG("validating received" << ((is_event) ? "event" : "method") << "{ service:" << HEX_FORMAT(service_id)
                                    << "instance:" << HEX_FORMAT(instance_id) << ((is_event) ? "event:" : "method:")
                                    << HEX_FORMAT(method_id) << "addr:" << dst_endpoint.first
                                    << "port:" << dst_endpoint.second << "}")
    e_return_code return_code                              = e_return_code::E_OK;
    std::shared_ptr<service_instance_config_s> service_map = nullptr;

    return_code = is_valid_service(msg_vec, instance_id, service_id, major, is_event, service_map);
    if (e_return_code::E_OK == return_code)
    {
        // validate src endpoint
        if (service_map->static_sd_enabled)
        {
            // Static SD values
            auto dst_addr = service_map->static_sd_config.dst_addresses;
            auto dst_itr  = std::find_if(dst_addr.begin(), dst_addr.end(), [&](const source_endpoint_s& endpoint) {
                return endpoint.ip_addr == src_endpoint.first
                       && (is_reliable ? endpoint.tcp_port : endpoint.udp_port) == src_endpoint.second;
            });
            return_code   = (dst_itr != dst_addr.end()) ? e_return_code::E_OK : e_return_code::E_WRONG_SRC_ADDRESS;
            if (return_code != e_return_code::E_OK)
            {
                LOG_WARN("Wrong src address for received (static SD)"
                         << (is_event ? "event" : "method") << "{ service:" << HEX_FORMAT(service_id) << "instance:"
                         << HEX_FORMAT(instance_id) << ((is_event) ? "event:" : "method:") << HEX_FORMAT(method_id)
                         << "addr:" << src_endpoint.first << "port:" << src_endpoint.second << "}")
            }
        }
        else
        {
            // Dynamic SD values
            if ((msg_type == e_message_type::NOTIFICATION) || (msg_type == e_message_type::RESPONSE)
                || (msg_type == e_message_type::TP_NOTIFICATION) || (msg_type == e_message_type::TP_RESPONSE))
            {
                // validate incoming responses and notifications
                tx_request_route_ptr_t route = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major);
                if (route)
                {
                    ip_endpoint_sock_s route_endpoint = is_reliable ? route->tcp.dst : route->udp.dst;
                    bool is_endpoint_found            = (route_endpoint.addr == src_endpoint.first)
                                             && (route_endpoint.port == src_endpoint.second);
                    return_code = is_endpoint_found ? e_return_code::E_OK : e_return_code::E_WRONG_SRC_ADDRESS;
                    if (return_code != e_return_code::E_OK)
                    {
                        LOG_WARN("Wrong src address for received (dynamic SD)"
                                 << (is_event ? "event" : "method") << "{ service:" << HEX_FORMAT(service_id)
                                 << "instance:" << HEX_FORMAT(instance_id) << ((is_event) ? "event:" : "method:")
                                 << HEX_FORMAT(method_id) << "addr:" << src_endpoint.first
                                 << "port:" << src_endpoint.second << "route addr:" << route_endpoint.addr
                                 << "port:" << route_endpoint.port << "}")
                    }
                }
                else
                {
                    return_code = e_return_code::E_WRONG_SRC_ADDRESS;
                    LOG_WARN("Wrong src address for received (dynamic SD)"
                             << (is_event ? "event" : "method") << "{ service:" << HEX_FORMAT(service_id) << "instance:"
                             << HEX_FORMAT(instance_id) << ((is_event) ? "event:" : "method:") << HEX_FORMAT(method_id)
                             << "addr:" << src_endpoint.first << "port:" << src_endpoint.second << "}"
                             << "tx_request_route not found!")
                }
            }
            else
            {
                // cannot validate incoming requests src endpoint
                return_code = e_return_code::E_OK;
            }
        }
    }

    if (e_return_code::E_OK == return_code)
    {
        return_code = is_valid_method(is_reliable, method_id, is_event, signal_based, service_map);
    }

    if (e_return_code::E_OK == return_code)
    {
        if (!signal_based)
        {
            return_code = is_valid_interface_version(msg_vec[IDX_INTERFACE_VER], service_map->major_version.value);
            if (e_return_code::E_OK == return_code)
            {
                for (size_t function_itr = 0U; function_itr < m_function_list.size(); function_itr++)
                {
                    return_code = m_function_list[function_itr](msg_vec);
                    if (e_return_code::E_OK != return_code)
                    {
                        break;
                    }
                }
            }
        }
    }
    else if (e_return_code::E_NOT_OK == return_code)
    {
        /* RULECHECKER_comment(1, 3, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        LOG_ERROR("invalid SOMEIP message : invalid transport protocol { service:"
                  << HEX_FORMAT(service_id) << ((is_event) ? "event:" : "method:") << HEX_FORMAT(method_id)
                  << "addr:" << dst_endpoint.first << "port:" << dst_endpoint.second << "}")
    }

    if ((is_event) && (e_return_code::E_OK == return_code))
    {
        uint8_t length = (signal_based) ? SIGNALBASED_HDR_FULL_LEN : SOMEIP_HDR_FULL_LEN;
        // Strictly greater-than as payload can be zero bytes.
        if (length > msg_vec.size())
        {
            return_code = e_return_code::E_MALFORMED_MESSAGE;
        }
    }
    return return_code;
}

/**
 * \brief Validates service id
 * \param[out] msg_vec Received vector message
 * \param[in] is_reliable True if TCP, otherwise False
 * \param[in] dst_endpoint destination endpoint of the sender
 * \param[in] service_id service id of the someip message
 * \param[in] major Major Version of the someip message
 * \param[in] is_event True if event, otherwise False
 * \param[out] service_map configuration information of the someip message
 */
e_return_code someip_validator::is_valid_service(ara::core::Vector<uint8_t>& msg_vec,
                                                 instance_id_t instance_id,
                                                 service_id_t service_id,
                                                 major_version_t major,
                                                 bool is_event,
                                                 std::shared_ptr<service_instance_config_s>& service_map)
{
    e_return_code return_code = e_return_code::E_UNKNOWN_SERVICE;

    if (is_event)
    {
        service_map = config_manager::get_instance().get_service(e_config_app::AA, service_id, instance_id, major, true);
        if (service_map == nullptr)
        {
            service_map = config_manager::get_instance().get_service(e_config_app::AA,
                                                                     service_id,
                                                                     ANY_INSTANCE,
                                                                     major,
                                                                     true);
        }
    }
    else
    {
        e_message_type msg_type = static_cast<e_message_type>(msg_vec[IDX_MESSAGE_TYPE]);
        if ((msg_type == e_message_type::REQUEST) || (msg_type == e_message_type::REQUEST_NO_RETURN)
            || (msg_type == e_message_type::TP_REQUEST) || (msg_type == e_message_type::TP_REQUEST_NO_RETURN))
        {
            service_map = config_manager::get_instance().get_service(e_config_app::AA, service_id, instance_id, major);
            if (service_map == nullptr)
            {
                service_map = config_manager::get_instance().get_service(e_config_app::AA,
                                                                         service_id,
                                                                         ANY_INSTANCE,
                                                                         major);
            }
        }
        else if ((msg_type == e_message_type::RESPONSE) || (msg_type == e_message_type::TP_RESPONSE)
                 || (msg_type == e_message_type::ERROR) || (msg_type == e_message_type::TP_ERROR))
        {
            service_map = config_manager::get_instance().get_service(e_config_app::AA,
                                                                     service_id,
                                                                     instance_id,
                                                                     major,
                                                                     true);
            if (service_map == nullptr)
            {
                service_map = config_manager::get_instance().get_service(e_config_app::AA,
                                                                         service_id,
                                                                         ANY_INSTANCE,
                                                                         major,
                                                                         true);
            }
        }
        else
        {
            return_code = e_return_code::E_WRONG_MESSAGE_TYPE;
        }
    }
    if (service_map != nullptr)
    {
        return_code = e_return_code::E_OK;
    }
    return return_code;
}

/**
 * \brief Validates method id
 * \param[in] is_reliable True if TCP, otherwise False
 * \param[in] method_id method id of the someip message
 * \param[in] is_event True if event, otherwise False
 * \param[out] signal_based True if serializer is signalBased, otherwise False
 * \param[out] service_map configuration information of the someip message
 */
/* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
e_return_code someip_validator::is_valid_method(bool is_reliable,
                                                method_id_t method_id,
                                                bool is_event,
                                                bool& signal_based,
                                                std::shared_ptr<service_instance_config_s> service_map)
{
    bool method_exists        = false;
    bool method_reliable      = false;
    e_return_code return_code = e_return_code::E_OK;

    if (is_event)
    {
        for (auto& event : service_map->events)
        {
            if (event.first == method_id)
            {
                method_reliable = event.second->is_reliable;
                method_exists   = true;
                if (e_serializer::E_SIGNALBASED == event.second->serializer)
                {
                    signal_based = true;
                }
                break;
            }
        }
    }
    else
    {
        for (auto& method : service_map->methods)
        {
            if (method.first == method_id)
            {
                method_reliable = method.second->is_reliable;
                method_exists   = true;
                break;
            }
        }
    }

    if (!method_exists)
    {
        return_code = e_return_code::E_UNKNOWN_METHOD;
    }
    else
    {
        if (method_reliable != is_reliable)
        {
            return_code = e_return_code::E_NOT_OK;
        }
    }
    return return_code;
}

/**
 * \brief Validates interface version
 * \param[in] interface_actual received interface version of the someip message
 * \param[in] interface_expected expected interface version of the someip message
 */
e_return_code someip_validator::is_valid_interface_version(interface_ver_t interface_actual,
                                                           interface_ver_t interface_expected)
{
    e_return_code return_code = e_return_code::E_OK;

    if (interface_actual != interface_expected)
    {
        return_code = e_return_code::E_WRONG_INTERFACE_VERSION;
    }

    return return_code;
}

/**
 * \brief Validates protocol version
 * \param[in] msg_vec Received vector message
 */
e_return_code someip_validator::is_valid_protocol_version(ara::core::Vector<uint8_t>& msg_vec)
{
    e_return_code return_code = e_return_code::E_OK;

    if (SOMEIP_PV_HEADER != msg_vec[IDX_PROTOCOL_VER])
    {
        return_code = e_return_code::E_WRONG_PROTOCOL_VERSION;
    }
    return return_code;
}

/**
 * \brief Validates if message type is as configured & supported
 * \param[out] msg_vec Received vector message
 */
e_return_code someip_validator::is_valid_msg_type(ara::core::Vector<uint8_t>& msg_vec)
{
    e_return_code return_code = e_return_code::E_OK;
    bool is_event             = (msg_vec[IDX_METHOD_ID] & 0x80U) > 0U;
    e_message_type msg_type   = static_cast<e_message_type>(msg_vec[IDX_MESSAGE_TYPE]);

    switch (msg_type)
    {
    case e_message_type::REQUEST:
    case e_message_type::TP_REQUEST:
    case e_message_type::REQUEST_NO_RETURN:
    case e_message_type::TP_REQUEST_NO_RETURN:
    case e_message_type::RESPONSE:
    case e_message_type::TP_RESPONSE:
    case e_message_type::ERROR:
    case e_message_type::TP_ERROR:
        if (is_event)
        {
            return_code = e_return_code::E_WRONG_MESSAGE_TYPE;
        }
        break;
    case e_message_type::NOTIFICATION:
    case e_message_type::TP_NOTIFICATION:
        if (!is_event)
        {
            return_code = e_return_code::E_WRONG_MESSAGE_TYPE;
        }
        break;
    default:
        return_code = e_return_code::E_WRONG_MESSAGE_TYPE;
        break;
    }
    return return_code;
}

/**
 * \brief Validates message type
 * [out] msg_vec Received vector message
 */
e_return_code someip_validator::is_valid_return_code(ara::core::Vector<uint8_t>& msg_vec)
{
    e_return_code return_code  = e_return_code::E_OK;
    uint8_t actual_return_code = msg_vec[IDX_RETURN_CODE];
    e_message_type msg_type    = static_cast<e_message_type>(msg_vec[IDX_MESSAGE_TYPE]);

    switch (msg_type)
    {
    case e_message_type::REQUEST:
    case e_message_type::TP_REQUEST:
    case e_message_type::REQUEST_NO_RETURN:
    case e_message_type::TP_REQUEST_NO_RETURN:
    case e_message_type::NOTIFICATION:
    case e_message_type::TP_NOTIFICATION:
        if (0x00U != actual_return_code)
        {
            return_code = e_return_code::E_NOT_OK;
        }
        break;
    case e_message_type::RESPONSE:
    case e_message_type::TP_RESPONSE:
    {
        return_code = e_return_code::E_OK;
        break;
    }
    case e_message_type::ERROR:
    case e_message_type::TP_ERROR:
        if (!((0x00U < actual_return_code) && (0x20U > actual_return_code)))
        {
            return_code = e_return_code::E_NOT_OK;
        }
        break;
    default:
        return_code = e_return_code::E_NOT_OK;
        break;
    }

    if (e_return_code::E_NOT_OK == return_code)
    {
        /* RULECHECKER_comment(1, 9, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        LOG_ERROR("invalid SOMEIP message : unrecognized Return Code { service:"
                  << HEX_FORMAT(static_cast<uint16_t>(
                         static_cast<uint16_t>(static_cast<uint16_t>(msg_vec[IDX_SERVICE_ID]) << 8U)
                         | static_cast<uint16_t>(msg_vec[IDX_SERVICE_ID + 1U])))
                  << (((msg_vec[IDX_METHOD_ID] & 0x80U) > 0U) ? "event:" : "method:")
                  << HEX_FORMAT(static_cast<uint16_t>(
                         static_cast<uint16_t>(static_cast<uint16_t>(msg_vec[IDX_METHOD_ID]) << 8U)
                         | static_cast<uint16_t>(msg_vec[IDX_METHOD_ID + 1U])))
                  << "return_code:" << HEX_FORMAT(actual_return_code) << "}")
    }

    return return_code;
}

/**
 * \brief Validates if the message's client/session id is known
 * \param[out] msg_vec Received vector message
 */
e_return_code someip_validator::is_valid_request_id(ara::core::Vector<uint8_t>& msg_vec)
{
    const client_id_t valid_client_id(0x0000U);
    e_message_type msg_type   = static_cast<e_message_type>(msg_vec[IDX_MESSAGE_TYPE]);
    e_return_code return_code = e_return_code::E_OK;
    client_id_t client_id     = static_cast<client_id_t>(
        static_cast<client_id_t>(static_cast<client_id_t>(msg_vec[IDX_CLIENT_ID]) << 8U)
        | static_cast<client_id_t>(msg_vec[IDX_CLIENT_ID + 1U]));
    session_id_t session_id = static_cast<session_id_t>(
        static_cast<session_id_t>(static_cast<session_id_t>(msg_vec[IDX_SESSION_ID]) << 8U)
        | static_cast<session_id_t>(msg_vec[IDX_SESSION_ID + 1U]));
    request_id_t request_id = (static_cast<request_id_t>(client_id) << 16U) | static_cast<request_id_t>(session_id);

    switch (msg_type)
    {
    case e_message_type::RESPONSE:
    case e_message_type::TP_RESPONSE:
    case e_message_type::ERROR:
    case e_message_type::TP_ERROR:
    {
        tx_request_info_ptr_t request_info = m_someip_map_handler.get_tx_request(request_id);
        if (nullptr == request_info)
        {
            LOG_ERROR("invalid SOMEIP message : unrecognized Client/Session ID { service:"
                      << HEX_FORMAT(static_cast<session_id_t>(
                             static_cast<session_id_t>(static_cast<session_id_t>(msg_vec[IDX_SESSION_ID]) << 8U)
                             | static_cast<session_id_t>(msg_vec[IDX_SESSION_ID + 1U])))
                      << "method: "
                      << HEX_FORMAT(static_cast<method_id_t>(
                             static_cast<method_id_t>(static_cast<method_id_t>(msg_vec[IDX_METHOD_ID]) << 8U)
                             | static_cast<method_id_t>(msg_vec[IDX_METHOD_ID + 1U])))
                      << "session:" << HEX_FORMAT(session_id) << "}")
            return_code = e_return_code::E_NOT_OK;
        }
        break;
    }
    case e_message_type::REQUEST:
    case e_message_type::TP_REQUEST:
    case e_message_type::REQUEST_NO_RETURN:
    case e_message_type::TP_REQUEST_NO_RETURN:
    {
        if (ZERO_SESSION_ID == session_id)
        {
            LOG_ERROR("discarding method : invalid session id { service:"
                      << HEX_FORMAT(static_cast<session_id_t>(
                             static_cast<session_id_t>(static_cast<session_id_t>(msg_vec[IDX_SESSION_ID]) << 8U)
                             | static_cast<session_id_t>(msg_vec[IDX_SESSION_ID + 1U])))
                      << "method: "
                      << HEX_FORMAT(static_cast<method_id_t>(
                             static_cast<method_id_t>(static_cast<method_id_t>(msg_vec[IDX_METHOD_ID]) << 8U)
                             | static_cast<method_id_t>(msg_vec[IDX_METHOD_ID + 1U])))
                      << "session:" << HEX_FORMAT(session_id) << "}")
            return_code = e_return_code::E_NOT_OK;
        }
        break;
    }
    case e_message_type::NOTIFICATION:
    case e_message_type::TP_NOTIFICATION:
    {
        if (client_id != valid_client_id)
        {
            LOG_ERROR("invalid SOMEIP message : client ID is not 0x0000 { service:"
                      << HEX_FORMAT(static_cast<session_id_t>(
                             static_cast<session_id_t>(static_cast<session_id_t>(msg_vec[IDX_SESSION_ID]) << 8U)
                             | static_cast<session_id_t>(msg_vec[IDX_SESSION_ID + 1U])))
                      << "method: "
                      << HEX_FORMAT(static_cast<method_id_t>(
                             static_cast<method_id_t>(static_cast<method_id_t>(msg_vec[IDX_METHOD_ID]) << 8U)
                             | static_cast<method_id_t>(msg_vec[IDX_METHOD_ID + 1U])))
                      << "session:" << HEX_FORMAT(session_id) << "}")
            return_code = e_return_code::E_NOT_OK;
        }
        break;
    }
    default:
        return_code = e_return_code::E_NOT_OK;
        break;
    }

    return return_code;
}

void someip_validator::log_error(e_return_code return_code,
                                 service_id_t service_id,
                                 method_id_t method_id,
                                 const ip_endpoint_t& dst_endpoint,
                                 bool is_event)
{
    // [PRS_SOMEIP_00191]
    // Defined return codes
    if (e_return_code::E_UNKNOWN_SERVICE == return_code)
    {
        /* RULECHECKER_comment(1, 3, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        LOG_ERROR("invalid SOMEIP message : unrecognized Service ID { service:"
                  << HEX_FORMAT(service_id) << ((is_event) ? "event:" : "method:") << HEX_FORMAT(method_id)
                  << "addr:" << dst_endpoint.first << "port:" << dst_endpoint.second << "}")
    }
    else
    {
        ara::core::String error = "";
        switch (return_code)
        {
        case e_return_code::E_UNKNOWN_METHOD:
            error = "unrecognized Method ID";
            break;
        case e_return_code::E_WRONG_PROTOCOL_VERSION:
            error = "unsupported Protocol Version";
            break;
        case e_return_code::E_WRONG_INTERFACE_VERSION:
            error = "mismatched Interface Version";
            break;
        case e_return_code::E_MALFORMED_MESSAGE:
            error = "payload cannot be deserialized";
            break;
        case e_return_code::E_WRONG_MESSAGE_TYPE:
            error = "unexpected message type";
            break;
        default:
            break;
        }
        if ("" != error)
        {
            /* RULECHECKER_comment(1, 4, check_conditional_as_sub_expression, "since this is not sub expression", false) */
            LOG_ERROR("invalid SOMEIP message :" << error << "{ service:" << HEX_FORMAT(service_id)
                                                 << ((is_event) ? "event:" : "method:") << HEX_FORMAT(method_id)
                                                 << "addr:" << dst_endpoint.first << "port:" << dst_endpoint.second
                                                 << "}")
        }
    }
}

} // namespace someip
} // namespace com
} // namespace ara
