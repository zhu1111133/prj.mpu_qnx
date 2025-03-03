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

/**
 * \brief Factory class for SD messages
 */
class sd_message_factory
{
public:
    /**
     * \brief Function for Creation of IPv4 Endpoint Option
     * \param[out] parent_msg message_sd_impl object for SD message
     * \param[in] port Port of Endpoint Option
     * \param[in] protocol Protocol Type of Endpoint Option
     * \param[in] ip_v4_address IPv4 Address of Endpoint Option
     * \return ip_v4_option as ip_option_ptr_t
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static ip_option_ptr_t create_ip_v4_endpoint_option(std::shared_ptr<message_sd_impl> parent_msg,
                                                        uint16_t port,
                                                        protocol_type protocol,
                                                        const IP_address_t& ip_v4_address);
    /**
     * \brief Function for Creation of IPv4 Multicast Endpoint Option
     * \param[out] parent_msg message_sd_impl object for SD message
     * \param[in] port Port of Endpoint Option
     * \param[in] protocol Protocol Type of Endpoint Option
     * \param[in] ip_v4_address IPv4 Address of Endpoint Option
     * \return ip_v4_option as ip_option_ptr_t
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static ip_option_ptr_t create_ip_v4_multicast_option(std::shared_ptr<message_sd_impl> parent_msg,
                                                         uint16_t port,
                                                         protocol_type protocol,
                                                         const IP_address_t& ip_v4_address);
    /**
     * \brief Function for Creation of Service Entry
     * \param[out] parent_msg message_sd_impl object for SD message
     * \return Service Entry as service_entry_ptr_t
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static service_entry_ptr_t create_service_entry(std::shared_ptr<message_sd_impl> parent_msg);
    /**
     * \brief Function for creation of SD Header
     * \param[out] header message_sd_impl object for SD message
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static void create_message_sd_header(std::shared_ptr<message_sd_impl> header);
    /**
     * \brief Function for Creation of Eventgroup Entry
     * \param[out] parent_msg message_sd_impl object for SD message
     * \return Eventgroup Entry as eventgroup_entry_ptr_t format
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static eventgroup_entry_ptr_t create_eventgroup_entry(std::shared_ptr<message_sd_impl> parent_msg);
    /**
     * \brief Function for Creation of Offer Entry and its Options
     * \param[out] message_header message_sd_impl object for SD message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] ttl Offer TTL
     * \param[in] minor_version Minor version of the service or service instance
     * \param[in] port1 First Port for UDP/TCP of Endpoint Option
     * \param[in] protocol1 First Protocol Type UDP/TCP of Endpoint Option
     * \param[in] ipv4_addr1 IP Address of Endpoint Option
     * \param[in] port2 Second Port for UDP/TCP of Endpoint Option
     * \return Service Entry as service_entry_ptr_t
     */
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
    /**
     * \brief Function for Creation of Stop Offer Entry and its Options
     * \param[out] message_header message_sd_impl object for SD message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] minor_version Minor version of the service or service instance
     * \param[in] port1 First Port for UDP/TCP of Endpoint Option
     * \param[in] protocol1 First Protocol Type UDP/TCP of Endpoint Option
     * \param[in] ipv4_addr1 IP Address of Endpoint Option
     * \param[in] port2 Second Port for UDP/TCP of Endpoint Option
     * \return Service Entry as service_entry_ptr_t
     */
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
    /**
     * \brief Function for Creation of Find Service Entry
     * \param[out] message_header message_sd_impl object for SD message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] minor_version Minor version of the service or service instance
     * \param[in] ttl Find TTL
     * \return Service Entry as service_entry_ptr_t
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static service_entry_ptr_t create_find_entry(std::shared_ptr<message_sd_impl> message_header,
                                                 service_id_t service_id,
                                                 instance_id_t instance_id,
                                                 major_version_t major_version,
                                                 minor_version_t minor_version,
                                                 ttl_t ttl);
    /**
     * \brief Function for Creation of Subscribe Eventgroup Entry and its Options
     * \param[out] msg_header message_sd_impl object for SD message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] counter Subscribe Counter in Subscribe Entry
     * \param[in] ttl Subscribe TTL
     * \param[in] port_in1 First Port for UDP/TCP of Endpoint Option
     * \param[in] protocol1 First Protocol Type UDP/TCP of Endpoint Option
     * \param[in] ipv4_addr1 IP Address of Endpoint Option
     * \param[in] port_in2 Second Port for UDP/TCP of Endpoint Option
     * \return Eventgroup Entry as eventgroup_entry_ptr_t
     */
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
    /**
     * \brief Function for Creation of Subscribe Ack Eventgroup Entry and its Options
     * \param[out] msg_header message_sd_impl object for SD message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] ttl Subscribe TTL
     * \param[in] port1 First Port for UDP/TCP of Endpoint Option
     * \param[in] protocol1 First Protocol Type UDP/TCP of Endpoint Option
     * \param[in] ipv4_addr1 IP Address of Endpoint Option
     * \param[in] reserved Reserved in Subscribe Entry
     * \param[in] reserved_second Reserved2 in Subscribe Entry
     * \param[in] counter Subscribe Counter in Subscribe Entry
     * \return Eventgroup Entry as eventgroup_entry_ptr_t
     */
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

    /**
     * \brief Function for Creation of Subscribe Nack Eventgroup Entry and its Options
     * \param[out] msg_header message_sd_impl object for SD message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     * \param[in] reserved Reserved in Subscribe Entry
     * \param[in] counter Subscribe Counter in Subscribe Entry
     * \return Eventgroup Entry as eventgroup_entry_ptr_t
     */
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
