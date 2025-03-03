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

#ifndef SOMEIP_LIB_MESSAGE_FACTORY_H_
#define SOMEIP_LIB_MESSAGE_FACTORY_H_

#include "eventgroup_entry_impl.h"
#include "ip_option_impl.h"
#include "message_sd_impl.h"
#include "option_impl.h"
#include "service_entry_impl.h"

#include <ara/core/map.h>

namespace ara
{
namespace com
{
namespace someip
{
using ip_option_ptr_t        = std::shared_ptr<ip_option_impl>;
using service_entry_ptr_t    = std::shared_ptr<service_entry_impl>;
using eventgroup_entry_ptr_t = std::shared_ptr<eventgroup_entry_impl>;

class sd_message_factory
{
public:
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static ip_option_ptr_t create_ip_v4_endpoint_option(std::shared_ptr<message_sd_impl> parent_msg,
                                                        uint16_t port,
                                                        protocol_type protocol,
                                                        const IP_address_t& ip_v4_address);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static ip_option_ptr_t create_ip_v4_multicast_option(std::shared_ptr<message_sd_impl> parent_msg,
                                                         uint16_t port,
                                                         protocol_type protocol,
                                                         const IP_address_t& ip_v4_address);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static service_entry_ptr_t create_service_entry(std::shared_ptr<message_sd_impl> parent_msg);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void create_message_sd_header(std::shared_ptr<message_sd_impl> header);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static eventgroup_entry_ptr_t create_eventgroup_entry(std::shared_ptr<message_sd_impl> parent_msg);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static service_entry_ptr_t create_offer_entry_and_options(std::shared_ptr<message_sd_impl> message_header,
                                                              uint16_t service_id,
                                                              uint16_t instance_id,
                                                              uint8_t major_version,
                                                              uint32_t ttl,
                                                              uint32_t minor_version,
                                                              uint16_t port1,
                                                              protocol_type protocol1,
                                                              uint32_t ipv4_addr1,
                                                              uint16_t port2 = 0U);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static service_entry_ptr_t create_stop_offer_entry_and_options(std::shared_ptr<message_sd_impl> message_header,
                                                                   uint16_t service_id,
                                                                   uint16_t instance_id,
                                                                   uint8_t major_version,
                                                                   uint32_t minor_version,
                                                                   uint16_t port1,
                                                                   protocol_type protocol1,
                                                                   uint32_t ipv4_addr1,
                                                                   uint16_t port2 = 0U);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static service_entry_ptr_t create_find_entry(std::shared_ptr<message_sd_impl> message_header,
                                                 service_id_t service_id,
                                                 instance_id_t instance_id,
                                                 major_version_t major_version,
                                                 minor_version_t minor_version,
                                                 ttl_t ttl);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static eventgroup_entry_ptr_t create_subscribe_event_entry_and_options(std::shared_ptr<message_sd_impl> msg_header,
                                                                           uint16_t service_id,
                                                                           uint16_t instance_id,
                                                                           uint8_t major_version,
                                                                           uint16_t eventgroup_id,
                                                                           uint32_t counter,
                                                                           uint32_t ttl,
                                                                           uint16_t port_in1,
                                                                           protocol_type protocol1,
                                                                           uint32_t ipv4_addr1,
                                                                           uint16_t port_in2 = 0U);
    /* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static eventgroup_entry_ptr_t create_subscribe_event_ack_entry_and_options(
        std::shared_ptr<message_sd_impl> msg_header,
        uint16_t service_id,
        uint16_t instance_id,
        uint8_t major_version,
        uint16_t eventgroup_id,
        uint32_t ttl,
        uint16_t port1,
        protocol_type protocol1,
        uint32_t ipv4_addr1,
        uint8_t reserved,
        uint8_t reserved_second,
        uint8_t counter);

    /* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static eventgroup_entry_ptr_t create_subscribe_event_nack_entry_and_options(
        std::shared_ptr<message_sd_impl> msg_header,
        uint16_t service_id,
        uint16_t instance_id,
        uint8_t major_version,
        uint16_t eventgroup_id,
        uint8_t reserved,
        uint8_t counter);

private:
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_MESSAGE_FACTORY_H_
