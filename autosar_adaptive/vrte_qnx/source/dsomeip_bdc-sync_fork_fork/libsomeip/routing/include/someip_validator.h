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

#ifndef SOMEIP_LIB_VALIDATOR_H
#define SOMEIP_LIB_VALIDATOR_H

#include "config_manager.h"
#include "defines.h"
#include "log_manager.h"
#include "message_impl.h"
#include "someip_map_handler.h"

#include <functional>

namespace ara
{
namespace com
{
namespace someip
{
using validation_fn_t = ara::core::Array<std::function<e_return_code(ara::core::Vector<uint8_t>& msg_vec)>, 4>;

/**
 * \brief Class used for validating someip messages
 */
class someip_validator
{
public:
    /**
     * \brief Validates received someip message
     * \param[out] msg_vec Received vector message
     * \param[in] is_reliable True if TCP, otherwise False
     * \param[in] src_endpoint source endpoint of the sender
     * \param[in] dst_endpoint destination endpoint of the sender
     * \param[in] instance_id instance id of the someip message
     * \param[in] major Major version of the service or service instance
     * \param[out] signal_based True if serializer is signalBased, otherwise False
     */
    static e_return_code validate_someip_message(ara::core::Vector<uint8_t>& msg_vec,
                                                 bool is_reliable,
                                                 const ip_endpoint_t& src_endpoint,
                                                 const ip_endpoint_t& dst_endpoint,
                                                 instance_id_t instance_id,
                                                 major_version_t major,
                                                 bool& signal_based);
    /**
     * \brief Prints the error code during validation
     * \param[in] return_code Error return code to be printed
     * \param[in] service_id service id of the someip message
     * \param[in] method_id method id of the someip message
     * \param[in] dst_endpoint destination endpoint of the sender
     * \param[in] is_event True if event, otherwise False
     */
    static void log_error(e_return_code return_code,
                          service_id_t service_id,
                          method_id_t method_id,
                          const ip_endpoint_t& dst_endpoint,
                          bool is_event);

private:
    static e_return_code validate_message(ara::core::Vector<uint8_t>& msg_vec,
                                          bool is_reliable,
                                          const ip_endpoint_t& src_endpoint,
                                          const ip_endpoint_t& dst_endpoint,
                                          instance_id_t instance_id,
                                          major_version_t major,
                                          bool& signal_based);
    static e_return_code is_valid_service(ara::core::Vector<uint8_t>& msg_vec,
                                          instance_id_t instance_id,
                                          service_id_t service_id,
                                          major_version_t major,
                                          bool is_event,
                                          std::shared_ptr<service_instance_config_s>& service_map);
    /* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static e_return_code is_valid_method(bool is_reliable,
                                         method_id_t method_id,
                                         bool is_event,
                                         bool& signal_based,
                                         std::shared_ptr<service_instance_config_s> service_map);
    static e_return_code is_valid_interface_version(interface_ver_t interface_actual,
                                                    interface_ver_t interface_expected);
    static e_return_code is_valid_protocol_version(ara::core::Vector<uint8_t>& msg_vec);
    static e_return_code is_valid_msg_type(ara::core::Vector<uint8_t>& msg_vec);
    static e_return_code is_valid_return_code(ara::core::Vector<uint8_t>& msg_vec);
    static e_return_code is_valid_request_id(ara::core::Vector<uint8_t>& msg_vec);
    static validation_fn_t m_function_list;
};
} // namespace someip
} // namespace com
} // namespace ara

#endif
