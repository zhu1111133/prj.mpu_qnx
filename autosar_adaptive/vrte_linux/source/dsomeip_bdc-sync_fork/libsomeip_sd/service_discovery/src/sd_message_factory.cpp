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

#include "sd_message_factory.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Function for Creation of Eventgroup Entry
 * \param[out] parent_msg message_sd_impl object for SD message
 * \return Eventgroup Entry as eventgroup_entry_ptr_t format
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
eventgroup_entry_ptr_t sd_message_factory::create_eventgroup_entry(std::shared_ptr<message_sd_impl> parent_msg)
{
    eventgroup_entry_ptr_t eventgroup_entry = nullptr;
    if (parent_msg != nullptr)
    {
        eventgroup_entry = std::make_shared<eventgroup_entry_impl>();
        /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        eventgroup_entry->set_parent_message(parent_msg);
        parent_msg->insert(eventgroup_entry);
    }

    return eventgroup_entry;
}

/**
 * \brief Function for Creation of Service Entry
 * \param[out] parent_msg message_sd_impl object for SD message
 * \return Service Entry as service_entry_ptr_t
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
service_entry_ptr_t sd_message_factory::create_service_entry(std::shared_ptr<message_sd_impl> parent_msg)
{
    service_entry_ptr_t service_entry = nullptr;
    if (parent_msg != nullptr)
    {
        service_entry = std::make_shared<service_entry_impl>();
        /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        service_entry->set_parent_message(parent_msg);
        parent_msg->insert(service_entry);
    }

    return service_entry;
}

/**
 * \brief Function for creation of SD Header
 * \param[out] header message_sd_impl object for SD message
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void sd_message_factory::create_message_sd_header(std::shared_ptr<message_sd_impl> header)
{
    if (header != nullptr)
    {
        // Setting of Fixed service discovery values
        header->set_service_id(SD_SERVICE_ID);
        header->set_method_id(SD_METHOD_ID);
        header->set_client_id(0x0000U);
        header->set_session_id(0U);
        header->set_protocol_version(SD_PROTOCOL_VERSION);
        header->set_interface_version(SD_INTERFACE_VERSION);
        header->set_message_type(e_message_type::NOTIFICATION);
        header->set_return_code(e_return_code::E_OK);
    }
}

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
service_entry_ptr_t sd_message_factory::create_offer_entry_and_options(std::shared_ptr<message_sd_impl> message_header,
                                                                       uint16_t service_id,
                                                                       uint16_t instance_id,
                                                                       uint8_t major_version,
                                                                       uint32_t ttl,
                                                                       uint32_t minor_version,
                                                                       uint16_t port1,
                                                                       protocol_type protocol1,
                                                                       uint32_t ipv4_addr1,
                                                                       uint16_t port2)
{
    service_entry_ptr_t offer_entry = nullptr;

    if (message_header != nullptr)
    {
        offer_entry = sd_message_factory::create_service_entry(message_header);

        offer_entry->set_type(ara::com::someip::entry_type::OFFER_SERVICE);
        offer_entry->set_service_id(service_id);
        offer_entry->set_instance_id(instance_id);
        offer_entry->set_major_ver(major_version);
        offer_entry->set_ttl(ttl);
        offer_entry->set_minor_version(minor_version);

        // CREATE OPTION
        if (ipv4_addr1 != 0U)
        {
            IP_address_t ipv4_in;
            for (uint8_t ctr = 0U; ctr < sizeof(ipv4_addr1); ctr++)
            {
                ipv4_in.emplace_back(ipv4_addr1 >> 24U);
                ipv4_addr1 = ipv4_addr1 << 8U;
            }

            ip_option_ptr_t ipv4_option;
            if (port1 != 0U)
            {
                ipv4_option = create_ip_v4_endpoint_option(message_header, port1, protocol1, ipv4_in);
                /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                offer_entry->add_option(ipv4_option);
            }

            // If a second ip option exists
            if (port2 != 0U)
            {
                protocol_type protocol2;
                if (protocol1 == protocol_type::TCP)
                {
                    protocol2 = protocol_type::UDP;
                }
                else
                {
                    protocol2 = protocol_type::TCP;
                }

                ipv4_option = create_ip_v4_endpoint_option(message_header, port2, protocol2, ipv4_in);
                /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                offer_entry->add_option(ipv4_option);
            }
        }
    }

    return offer_entry;
}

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
 * \param[in] request_flag Request Flag in Subscribe Entry
 * \param[in] port_in2 Second Port for UDP/TCP of Endpoint Option
 * \return Eventgroup Entry as eventgroup_entry_ptr_t
 */
/* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
eventgroup_entry_ptr_t sd_message_factory::create_subscribe_event_entry_and_options(
    std::shared_ptr<message_sd_impl> msg_header,
    uint16_t service_id,
    uint16_t instance_id,
    uint8_t major_version,
    uint16_t eventgroup_id,
    uint32_t counter,
    uint32_t ttl,
    uint16_t port_in1,
    protocol_type protocol1,
    uint32_t ipv4_addr1,
    uint16_t port_in2)
{
    eventgroup_entry_ptr_t sub_event = nullptr;
    if (msg_header != nullptr)
    {
        sub_event = sd_message_factory::create_eventgroup_entry(msg_header);
        sub_event->set_type(ara::com::someip::entry_type::SUBS_EVENT_GRP);
        sub_event->set_service_id(service_id);
        sub_event->set_instance_id(instance_id);
        sub_event->set_major_ver(major_version);
        sub_event->set_eventgroup_id(eventgroup_id);
        sub_event->set_ttl(ttl);
        sub_event->set_counter(static_cast<uint8_t>(counter));

        if (ipv4_addr1 != 0U)
        {
            if ((port_in1 != 0U) || (port_in2 != 0U))
            {
                IP_address_t ipv4_in;
                for (uint8_t ctr = 0U; ctr < sizeof(ipv4_addr1); ctr++)
                {
                    ipv4_in.emplace_back(ipv4_addr1 >> 24U);
                    ipv4_addr1 = ipv4_addr1 << 8U;
                }

                ip_option_ptr_t ipv4_option;
                if (port_in1 != 0U)
                {
                    ipv4_option = create_ip_v4_endpoint_option(msg_header, port_in1, protocol1, ipv4_in);
                    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                    sub_event->add_option(ipv4_option);
                }

                // If a second ip option exists
                if (port_in2 != 0U)
                {
                    protocol_type protocol2;
                    if (protocol1 == protocol_type::TCP)
                    {
                        protocol2 = protocol_type::UDP;
                    }
                    else
                    {
                        protocol2 = protocol_type::TCP;
                    }

                    ipv4_option = create_ip_v4_endpoint_option(msg_header, port_in2, protocol2, ipv4_in);
                    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                    sub_event->add_option(ipv4_option);
                }
            }
        }
    }

    return sub_event;
}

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
 * \param[in] request_flag Request Flag in Subscribe Entry
 * \param[in] reserved_second Reserved2 in Subscribe Entry
 * \param[in] counter Subscribe Counter in Subscribe Entry
 * \return Eventgroup Entry as eventgroup_entry_ptr_t
 */
/* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
eventgroup_entry_ptr_t sd_message_factory::create_subscribe_event_ack_entry_and_options(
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
    uint8_t counter)
{
    eventgroup_entry_ptr_t sub_event = sd_message_factory::create_eventgroup_entry(msg_header);

    if (sub_event != nullptr)
    {
        sub_event->set_type(ara::com::someip::entry_type::SUBS_EVENT_GRP_ACK);
        sub_event->set_service_id(service_id);
        sub_event->set_instance_id(instance_id);
        sub_event->set_major_ver(major_version);
        sub_event->set_eventgroup_id(eventgroup_id);
        sub_event->set_ttl(ttl);
        sub_event->set_reserved(reserved);
        sub_event->set_reserved_second(reserved_second);
        sub_event->set_counter(counter);

        if (ipv4_addr1 != 0U)
        {
            // CREATE OPTION
            IP_address_t ipv4_in;
            for (uint8_t ctr = 0U; ctr < sizeof(ipv4_addr1); ctr++)
            {
                ipv4_in.emplace_back(ipv4_addr1 >> 24U);
                ipv4_addr1 = ipv4_addr1 << 8U;
            }

            ip_option_ptr_t ipv4_option;
            if (port1 != 0U)
            {
                if (protocol1 == protocol_type::UDP)
                {
                    ipv4_option = create_ip_v4_multicast_option(msg_header, port1, protocol1, ipv4_in);
                    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                    sub_event->add_option(ipv4_option);
                }
            }
        }
    }

    return sub_event;
}

/**
 * \brief Function for Creation of Subscribe Nack Eventgroup Entry and its Options
 * \param[out] msg_header message_sd_impl object for SD message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] reserved Reserved in Subscribe Entry
 * \param[in] request_flag Request Flag in Subscribe Entry
 * \param[in] counter Subscribe Counter in Subscribe Entry
 * \return
 */
/* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
eventgroup_entry_ptr_t sd_message_factory::create_subscribe_event_nack_entry_and_options(
    std::shared_ptr<message_sd_impl> msg_header,
    uint16_t service_id,
    uint16_t instance_id,
    uint8_t major_version,
    uint16_t eventgroup_id,
    uint8_t reserved,
    uint8_t counter)
{
    eventgroup_entry_ptr_t sub_event = sd_message_factory::create_eventgroup_entry(msg_header);

    if (sub_event != nullptr)
    {
        sub_event->set_type(ara::com::someip::entry_type::SUBS_EVENT_GRP_ACK);
        sub_event->set_service_id(service_id);
        sub_event->set_instance_id(instance_id);
        sub_event->set_major_ver(major_version);
        sub_event->set_eventgroup_id(eventgroup_id);
        sub_event->set_ttl(0U);
        sub_event->set_reserved(reserved);
        sub_event->set_counter(counter);
    }

    return sub_event;
}

/**
 * \brief Function for Creation of Stop Offer Entry and its Options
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
/* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
service_entry_ptr_t sd_message_factory::create_stop_offer_entry_and_options(
    std::shared_ptr<message_sd_impl> message_header,
    uint16_t service_id,
    uint16_t instance_id,
    uint8_t major_version,
    uint32_t minor_version,
    uint16_t port1,
    protocol_type protocol1,
    uint32_t ipv4_addr1,
    uint16_t port2)
{
    service_entry_ptr_t offer_entry = nullptr;

    if (message_header != nullptr)
    {
        offer_entry = sd_message_factory::create_service_entry(message_header);
        offer_entry->set_type(ara::com::someip::entry_type::OFFER_SERVICE);
        offer_entry->set_service_id(service_id);
        offer_entry->set_instance_id(instance_id);
        offer_entry->set_major_ver(major_version);
        offer_entry->set_ttl(0U);
        offer_entry->set_minor_version(minor_version);

        if (ipv4_addr1 != 0U)
        {
            // CREATE OPTION
            IP_address_t ipv4_in;
            for (uint8_t ctr = 0U; ctr < sizeof(ipv4_addr1); ctr++)
            {
                ipv4_in.emplace_back(ipv4_addr1 >> 24U);
                ipv4_addr1 = ipv4_addr1 << 8U;
            }

            ip_option_ptr_t ipv4_option;
            if (port1 != 0U)
            {
                ipv4_option = create_ip_v4_endpoint_option(message_header, port1, protocol1, ipv4_in);
                /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                offer_entry->add_option(ipv4_option);
            }

            // If a second ip option exists
            if (port2 != 0U)
            {
                protocol_type protocol2;
                if (protocol1 == protocol_type::TCP)
                {
                    protocol2 = protocol_type::UDP;
                }
                else
                {
                    protocol2 = protocol_type::TCP;
                }

                ipv4_option = create_ip_v4_endpoint_option(message_header, port2, protocol2, ipv4_in);
                /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                offer_entry->add_option(ipv4_option);
            }
        }
    }

    return offer_entry;
}

/**
 * \brief Function for Creation of Find Service Entry
 * \param[out] message_header message_sd_impl object for SD message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 * \return Service Entry as service_entry_ptr_t
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
service_entry_ptr_t sd_message_factory::create_find_entry(std::shared_ptr<message_sd_impl> message_header,
                                                          service_id_t service_id,
                                                          instance_id_t instance_id,
                                                          major_version_t major_version,
                                                          minor_version_t minor_version,
                                                          ttl_t ttl)
{
    service_entry_ptr_t find_entry = nullptr;
    if (message_header != nullptr)
    {
        find_entry = sd_message_factory::create_service_entry(message_header);
        find_entry->set_type(ara::com::someip::entry_type::FIND_SERVICE);
        find_entry->set_service_id(service_id);
        find_entry->set_instance_id(instance_id);
        find_entry->set_major_ver(major_version);
        find_entry->set_minor_version(minor_version);
        find_entry->set_ttl(ttl);
    }

    return find_entry;
}

/**
 * \brief Function for Creation of IPv4 Endpoint Option
 * \param[out] parent_msg message_sd_impl object for SD message
 * \param[in] port Port of Endpoint Option
 * \param[in] protocol Protocol Type of Endpoint Option
 * \param[in] ip_v4_address IPv4 Address of Endpoint Option
 * \return
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
ip_option_ptr_t sd_message_factory::create_ip_v4_endpoint_option(std::shared_ptr<message_sd_impl> parent_msg,
                                                                 uint16_t port,
                                                                 protocol_type protocol,
                                                                 const IP_address_t& ip_v4_address)
{
    ip_option_ptr_t ip_v4_option = nullptr;
    if (parent_msg != nullptr)
    {
        if ((port != 0U) && !(ip_v4_address.empty()) && (protocol != protocol_type::UNKNOWN))
        {
            for (option_ptr_t option_member : parent_msg->get_options())
            {
                if (option_member->get_type() == option_type::IPv4_ENDPOINT)
                {
                    ip_option_ptr_t temp_ptr = std::dynamic_pointer_cast<ip_option_impl>(option_member);

                    if ((temp_ptr->get_IP_address() == ip_v4_address) && (temp_ptr->get_port() == port)
                        && (temp_ptr->get_protocol() == protocol))
                    {
                        return temp_ptr;
                    }
                }
            }

            ip_v4_option = std::make_shared<ip_option_impl>(port, protocol, ip_v4_address);
            /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
            ip_v4_option->set_parent_message(parent_msg);
            ip_v4_option->set_discardable_flag(false);
            ip_v4_option->set_length(SD_IPv4_ENDPOINT_MULTICAST_OPT_LENGTH);
            ip_v4_option->set_type(option_type::IPv4_ENDPOINT);
            ip_v4_option->set_reserved(0U);
            /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
            parent_msg->insert(ip_v4_option);
        }
    }

    return ip_v4_option;
}

/**
 * \brief Function for Creation of IPv4 Multicast Endpoint Option
 * \param[out] parent_msg message_sd_impl object for SD message
 * \param[in] port Port of Endpoint Option
 * \param[in] protocol Protocol Type of Endpoint Option
 * \param[in] ip_v4_address IPv4 Address of Endpoint Option
 * \return
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
ip_option_ptr_t sd_message_factory::create_ip_v4_multicast_option(std::shared_ptr<message_sd_impl> parent_msg,
                                                                  uint16_t port,
                                                                  protocol_type protocol,
                                                                  const IP_address_t& ip_v4_address)
{
    ip_option_ptr_t ip_v4_option = nullptr;
    if (parent_msg != nullptr)
    {
        if ((port != 0U) && !(ip_v4_address.empty()) && (protocol != protocol_type::UNKNOWN))
        {
            for (option_ptr_t option_member : parent_msg->get_options())
            {
                if (option_member->get_type() == option_type::IPv4_MULTICAST)
                {
                    ip_option_ptr_t temp_ptr = std::dynamic_pointer_cast<ip_option_impl>(option_member);

                    if ((temp_ptr->get_IP_address() == ip_v4_address) && (temp_ptr->get_port() == port)
                        && (temp_ptr->get_protocol() == protocol))
                    {
                        return temp_ptr;
                    }
                }
            }

            ip_v4_option = std::make_shared<ip_option_impl>(port, protocol, ip_v4_address);
            /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
            ip_v4_option->set_parent_message(parent_msg);

            ip_v4_option->set_discardable_flag(false);

            ip_v4_option->set_length(SD_IPv4_ENDPOINT_MULTICAST_OPT_LENGTH);

            ip_v4_option->set_type(option_type::IPv4_MULTICAST);

            ip_v4_option->set_reserved(0U);
            /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
            parent_msg->insert(ip_v4_option);
        }
    }

    return ip_v4_option;
}

} // namespace someip
} // namespace com
} // namespace ara
