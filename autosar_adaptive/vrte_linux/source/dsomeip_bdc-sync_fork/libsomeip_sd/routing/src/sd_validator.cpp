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

#include "sd_validator.h"

#include "someip_utility.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Checks validity of received offer service
 * \param[in] offer_entry_opt
 * \param[out] options
 * \return True if received offer service is valid, othewise, False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool sd_validator::is_valid_offer_service(entry_ptr_t offer_entry_opt, ara::core::Vector<option_ptr_t>& options)
{
    LOG_TRACE("START")
    bool is_valid_offer{false};

    LOG_DEBUG("validating OfferService {"
              << "service:" << HEX_FORMAT(offer_entry_opt->get_service_id())
              << "instance:" << HEX_FORMAT(offer_entry_opt->get_instance_id())
              << "major:" << HEX_FORMAT(offer_entry_opt->get_major_ver()) << "}")

    if (nullptr != offer_entry_opt)
    {
        try
        {
            is_valid_offer = is_sd_message_valid(offer_entry_opt, options, entry_type::OFFER_SERVICE);

            std::shared_ptr<rx_offer_service> rx_offer = sd_map_handler::get()
                                                             .get_rx_offer_service(offer_entry_opt->get_service_id(),
                                                                                   offer_entry_opt->get_instance_id(),
                                                                                   offer_entry_opt->get_major_ver());
            minor_version_t minor = std::dynamic_pointer_cast<service_entry_impl>(offer_entry_opt)->get_minor_version();

            // Do not provide the two Service of the same serviceId, instanceId, majorVersion and the different
            // minorVersion. [constr_1723] of TPS Manifest
            if ((nullptr != rx_offer) && (rx_offer->get_minor_ver() != minor))
            {
                is_valid_offer = false;
                LOG_ERROR("do not match with already received minor version of OfferService : { service:"
                          << HEX_FORMAT(offer_entry_opt->get_service_id())
                          << "instance:" << HEX_FORMAT(offer_entry_opt->get_instance_id())
                          << "major:" << HEX_FORMAT(offer_entry_opt->get_major_ver()) << "minor:" << HEX_FORMAT(minor)
                          << "already received minor:" << HEX_FORMAT(rx_offer->get_minor_ver()) << "}")
            }
        }
        catch (const std::exception& e)
        {
            LOG_ERROR("could not validate OfferService : exception occured { service:"
                      << HEX_FORMAT(offer_entry_opt->get_service_id())
                      << "instance:" << HEX_FORMAT(offer_entry_opt->get_instance_id())
                      << "major:" << HEX_FORMAT(offer_entry_opt->get_major_ver()) << "exception:" << e.what() << "}")
        }
    }

    /* RULECHECKER_comment(1, 4, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    LOG_DEBUG("received" << (is_valid_offer ? "valid" : "invalid") << "OfferService {"
                         << "service:" << HEX_FORMAT(offer_entry_opt->get_service_id())
                         << "instance:" << HEX_FORMAT(offer_entry_opt->get_instance_id())
                         << "major:" << HEX_FORMAT(offer_entry_opt->get_major_ver()) << "}")

    LOG_TRACE("END")
    return is_valid_offer;
}

/**
 * \brief Checks validity of received find service
 * \param[in] find_service_entry
 * \param[out] options
 * \return True if received find service is valid, othewise, False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool sd_validator::is_valid_find_service(entry_ptr_t find_service_entry, ara::core::Vector<option_ptr_t>& options)
{
    LOG_TRACE("START")
    bool is_valid_find{false};

    LOG_DEBUG("validating FindService {"
              << "service:" << HEX_FORMAT(find_service_entry->get_service_id())
              << "instance:" << HEX_FORMAT(find_service_entry->get_instance_id()) << "}")

    if (nullptr != find_service_entry)
    {
        try
        {
            is_valid_find = is_sd_message_valid(find_service_entry, options, entry_type::FIND_SERVICE);
        }
        catch (const std::exception& e)
        {
            LOG_ERROR("could not validate FindService : exception occured { service:"
                      << HEX_FORMAT(find_service_entry->get_service_id()) << "instance:"
                      << HEX_FORMAT(find_service_entry->get_instance_id()) << "exception:" << e.what() << "}")
        }
    }

    /* RULECHECKER_comment(1, 3, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    LOG_DEBUG("received" << (is_valid_find ? "valid" : "invalid") << "FindService {"
                         << "service:" << HEX_FORMAT(find_service_entry->get_service_id())
                         << "instance:" << HEX_FORMAT(find_service_entry->get_instance_id()) << "}")

    LOG_TRACE("END")
    return is_valid_find;
}

/**
 * \brief Checks validity of received subscribe
 * \param[in] subscribe_entry
 * \param[out] options
 * \return True if received subscribe is valid, othewise, False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool sd_validator::is_valid_subscribe(entry_ptr_t subscribe_entry, ara::core::Vector<option_ptr_t>& options)
{
    LOG_TRACE("START")
    bool is_valid_subs{false};

    LOG_DEBUG("validating SubscribeEventgroup {"
              << "service:" << HEX_FORMAT(subscribe_entry->get_service_id())
              << "instance:" << HEX_FORMAT(subscribe_entry->get_instance_id()) << "eventgroup:"
              << HEX_FORMAT(std::dynamic_pointer_cast<eventgroup_entry_impl>(subscribe_entry)->get_eventgroup_id())
              << "}")

    if (nullptr != subscribe_entry)
    {
        try
        {
            is_valid_subs = is_sd_message_valid(subscribe_entry, options, entry_type::SUBS_EVENT_GRP);
        }
        catch (const std::exception& e)
        {
            LOG_ERROR(
                "could not validate SubscribeEventgroup : exception occured { service:"
                << HEX_FORMAT(subscribe_entry->get_service_id())
                << "instance:" << HEX_FORMAT(subscribe_entry->get_instance_id()) << "eventgroup:"
                << HEX_FORMAT(std::dynamic_pointer_cast<eventgroup_entry_impl>(subscribe_entry)->get_eventgroup_id())
                << "exception:" << e.what() << "}")
        }
    }

    /* RULECHECKER_comment(1, 6, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    LOG_DEBUG(
        "received" << (is_valid_subs ? "valid" : "invalid") << "SubscribeEventgroup {"
                   << "service:" << HEX_FORMAT(subscribe_entry->get_service_id())
                   << "instance:" << HEX_FORMAT(subscribe_entry->get_instance_id()) << "eventgroup:"
                   << HEX_FORMAT(std::dynamic_pointer_cast<eventgroup_entry_impl>(subscribe_entry)->get_eventgroup_id())
                   << "}")

    LOG_TRACE("END")
    return is_valid_subs;
}

/**
 * \brief Checks validity of received subscribe ack / nack
 * \param[in] subscribe_entry
 * \param[out] options
 * \return True if received subscribe ack/nack is valid, othewise, False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool sd_validator::is_valid_subscribe_ack_nack(entry_ptr_t subscribe_entry, ara::core::Vector<option_ptr_t>& options)
{
    LOG_TRACE("START")
    bool is_valid_subs{false};

    LOG_DEBUG("validating SubscribeEventgroupAck {"
              << "service:" << HEX_FORMAT(subscribe_entry->get_service_id())
              << "instance:" << HEX_FORMAT(subscribe_entry->get_instance_id()) << "eventgroup:"
              << HEX_FORMAT(std::dynamic_pointer_cast<eventgroup_entry_impl>(subscribe_entry)->get_eventgroup_id())
              << "}")
    if (nullptr != subscribe_entry)
    {
        try
        {
            is_valid_subs = is_sd_message_valid(subscribe_entry, options, entry_type::SUBS_EVENT_GRP_ACK);
        }
        catch (const std::exception& e)
        {
            LOG_ERROR(
                "could not validate SubscribeEventgroupAck : exception occured { service:"
                << HEX_FORMAT(subscribe_entry->get_service_id())
                << "instance:" << HEX_FORMAT(subscribe_entry->get_instance_id()) << "eventgroup:"
                << HEX_FORMAT(std::dynamic_pointer_cast<eventgroup_entry_impl>(subscribe_entry)->get_eventgroup_id())
                << "exception:" << e.what() << "}")
        }
    }

    /* RULECHECKER_comment(1, 6, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    LOG_DEBUG(
        "received" << (is_valid_subs ? "valid" : "invalid") << "SubscribeEventgroupAck {"
                   << "service:" << HEX_FORMAT(subscribe_entry->get_service_id())
                   << "instance:" << HEX_FORMAT(subscribe_entry->get_instance_id()) << "eventgroup:"
                   << HEX_FORMAT(std::dynamic_pointer_cast<eventgroup_entry_impl>(subscribe_entry)->get_eventgroup_id())
                   << "}")

    LOG_TRACE("END")
    return is_valid_subs;
}

/**
 * \brief Checks validity of option type
 * \param[in] type
 * \param[in] options_data
 * \param[in] options_size
 * \return True if valid, othewise, False
 */
bool sd_validator::is_valid_option_type(option_type type, const option_type* options_data, std::size_t options_size)
{
    for (std::size_t i = 0U; i < options_size; i++)
    {
        if (type == options_data[i])
        {
            return true;
        }
    }
    return false;
}

/**
 * \brief Checks validity of SD message
 * \param[in] sd_entry
 * \param[out] options
 * \param[in] fn_type
 * \return True if valid, othewise, False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool sd_validator::is_sd_message_valid(entry_ptr_t sd_entry,
                                       ara::core::Vector<option_ptr_t>& options,
                                       entry_type fn_type)
{
    LOG_TRACE("START")
    bool is_valid = is_valid_entry_type(sd_entry->get_type(), fn_type);

    if (is_valid)
    {
        // If entry type is OFFER or SUBSCRIBE_ACK, get required_services map
        // If entry type is FIND or SUBSCRIBE, get services map
        service_instance_map_t service_map = config_manager::get_instance().get_required_services(e_config_app::SD);
        if ((entry_type::FIND_SERVICE == sd_entry->get_type()) || (entry_type::SUBS_EVENT_GRP == sd_entry->get_type()))
        {
            service_map = config_manager::get_instance().get_services(e_config_app::SD);
        }
        is_valid = false;
        for (const auto& service : service_map)
        {
            // [PRS_SOMEIPSD_00126] If the Service ID of a received entry is not known,the entry shall be ignored
            // [PRS_SOMEIPSD_00127] If the Instance ID of a received entry is not known, the entry shall be ignored
            is_valid = is_valid_service_instance(sd_entry->get_service_id(),
                                                 sd_entry->get_instance_id(),
                                                 service.first.service_id,
                                                 service.first.instance_id);

            if (is_valid)
            {
                // [PRS_SOMEIPSD_00128]
                // If the Major Version of a received entry is not known, the entry shall be ignored.
                is_valid = is_valid_major_ver(sd_entry->get_major_ver(), service.second->major_version.value);

                if (is_valid)
                {
                    if (entry_type::FIND_SERVICE == sd_entry->get_type())
                    {
                        is_valid = is_valid_minor_ver((std::dynamic_pointer_cast<service_entry_impl>(sd_entry))
                                                          ->get_minor_version(),
                                                      service.second->minor_version.value);
                    }
                }

                if (is_valid)
                {
                    if ((entry_type::SUBS_EVENT_GRP == sd_entry->get_type())
                        || (entry_type::SUBS_EVENT_GRP_ACK == sd_entry->get_type()))
                    {
                        // [PRS_SOMEIPSD_00129]
                        // If the Eventgroup ID of a received entry is not known, the entry shall be ignored.
                        // This is only applicable to eventgroup entries
                        eventgroup_id_t eventgroup_id = std::dynamic_pointer_cast<eventgroup_entry_impl>(sd_entry)
                                                            ->get_eventgroup_id();
                        if (service.second->eventgroups.count(eventgroup_id) > 0U)
                        {
                            is_valid = true;
                        }
                        else
                        {
                            is_valid = false;
                            LOG_ERROR("invalid Entry : Eventgroup ID of received entry is not known"
                                      << "{ service:" << HEX_FORMAT(sd_entry->get_service_id())
                                      << "instance:" << HEX_FORMAT(sd_entry->get_instance_id())
                                      << "major:" << HEX_FORMAT(sd_entry->get_major_ver())
                                      << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
                        }
                    }

                    break;
                }
            }
        }

        if (is_valid)
        {
            is_valid = is_valid_options_arr(sd_entry, options, fn_type);
        }
    }
    else
    {
        LOG_ERROR("invalid Entry: type mismatch {"
                  << "service:" << HEX_FORMAT(sd_entry->get_service_id()) << "instance:"
                  << HEX_FORMAT(sd_entry->get_instance_id()) << "major:" << HEX_FORMAT(sd_entry->get_major_ver())
                  << "received:" << HEX_FORMAT(static_cast<uint8_t>(sd_entry->get_type()))
                  << "expected:" << HEX_FORMAT(static_cast<uint8_t>(fn_type)) << "}")
    }

    LOG_TRACE("END")
    return is_valid;
}

/**
 * \brief Checks validity of options referenced by its entry
 * \param[in] sd_entry
 * \param[out] options
 * \param[in] fn_type
 * \return True if valid, othewise, False
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool sd_validator::is_valid_options_arr(entry_ptr_t sd_entry,
                                        ara::core::Vector<option_ptr_t>& options,
                                        entry_type fn_type)
{
    LOG_TRACE("START")

    bool is_valid = true;

    // get count per allowed option type
    allowed_option_type_map_t allowed_option_map = {{allowed_option_type::ENDPOINT, 0},
                                                    {allowed_option_type::MULTICAST, 0}};

    // for num of protocol types of endpoint types
    uint8_t udp_cnt = 0U;
    uint8_t tcp_cnt = 0U;

    for (option_ptr_t opt : options)
    {
        is_valid = is_valid_option(opt, fn_type);
        if (!is_valid)
        {
            // [PRS_SOMEIPSD_529] ignore Endpoint and Multicast Option for FIND SERVICE
            if ((entry_type::FIND_SERVICE == fn_type) && (option_type::UNKNOWN != opt->get_type()))
            {
                LOG_DEBUG("ignoring Option : referenced Option is not required {"
                          << "service:" << HEX_FORMAT(sd_entry->get_service_id())
                          << "instance:" << HEX_FORMAT(sd_entry->get_instance_id())
                          << "major:" << HEX_FORMAT(sd_entry->get_major_ver())
                          << "entry_type:" << HEX_FORMAT(static_cast<uint8_t>(fn_type))
                          << "option_type:" << HEX_FORMAT(static_cast<uint8_t>(opt->get_type())) << "}")
                is_valid = true;
            }
            else
            {
                LOG_ERROR("invalid Entry : referenced Option is invalid {"
                          << "service:" << HEX_FORMAT(sd_entry->get_service_id())
                          << "instance:" << HEX_FORMAT(sd_entry->get_instance_id())
                          << "major:" << HEX_FORMAT(sd_entry->get_major_ver())
                          << "entry_type:" << HEX_FORMAT(static_cast<uint8_t>(fn_type))
                          << "option_type:" << HEX_FORMAT(static_cast<uint8_t>(opt->get_type())) << "}")
                break;
            }
        }
        else
        {
            switch (sd_entry->get_allowed_option_type(opt->get_type()))
            {
            case allowed_option_type::ENDPOINT:
                allowed_option_map[allowed_option_type::ENDPOINT]++;

                if (std::dynamic_pointer_cast<ip_option_impl>(opt)->get_protocol() == protocol_type::UDP)
                {
                    udp_cnt++;
                }
                else
                {
                    tcp_cnt++;
                }

                if ((udp_cnt > 1U) || (tcp_cnt > 1U))
                {
                    is_valid = false;
                    LOG_ERROR("invalid Entry : duplicate Endpoint Option {"
                              << "service:" << HEX_FORMAT(sd_entry->get_service_id())
                              << "instance:" << HEX_FORMAT(sd_entry->get_instance_id())
                              << "major:" << HEX_FORMAT(sd_entry->get_major_ver()) << "udp_count:" << udp_cnt
                              << "tcp_count:" << tcp_cnt << "}")
                }

                break;
            case allowed_option_type::MULTICAST:
                allowed_option_map[allowed_option_type::MULTICAST]++;
                break;
            default:
                break;
            }

            if (!is_valid)
            {
                break;
            }
        }
    }

    if (is_valid)
    {
        if ((static_cast<std::size_t>(sd_entry->get_num_first_option()) + sd_entry->get_num_second_option())
            != options.size())
        {
            is_valid = false;
            LOG_ERROR("invalid Entry : number of referenced and received Options do not match {"
                      << "service:" << HEX_FORMAT(sd_entry->get_service_id()) << "instance:"
                      << HEX_FORMAT(sd_entry->get_instance_id()) << "major:" << HEX_FORMAT(sd_entry->get_major_ver())
                      << "number_of_options_1:" << sd_entry->get_num_first_option() << "number_of_options_2:"
                      << sd_entry->get_num_second_option() << "options_array_size:" << options.size() << "}")
        }
    }

    if (is_valid)
    {
        is_valid = is_valid_number_of_options(sd_entry->get_type(), allowed_option_map);
    }

    LOG_TRACE("END")
    return is_valid;
}

/**
 * \brief Checks validity of service type
 * \param[in] rcv_entry_type
 * \param[in] fn_type
 * \return True if valid, othewise, False
 */
bool sd_validator::is_valid_entry_type(entry_type rcv_entry_type, entry_type fn_type)
{
    bool is_valid_type = true;
    if (fn_type != rcv_entry_type)
    {
        is_valid_type = false;
    }

    return is_valid_type;
}

/**
 * \brief Checks validity of service instance
 * \param[in] sd_entry_svc
 * \param[in] sd_entry_inst
 * \param[in] map_service_id
 * \param[in] map_instance_id
 * \return True if valid, othewise, False
 */
bool sd_validator::is_valid_service_instance(service_id_t sd_entry_svc,
                                             instance_id_t sd_entry_inst,
                                             service_id_t map_service_id,
                                             instance_id_t map_instance_id)
{
    bool is_valid = false;

    if (sd_entry_svc == map_service_id)
    {
        if ((sd_entry_inst == map_instance_id) || (sd_entry_inst == ANY_INSTANCE))
        {
            is_valid = true;
        }
    }

    return is_valid;
}

/**
 * \brief Checks number of options based on PRS_SOMEIPSD_00583
 * \param[in] entry_type_ Entry type for referencing option types
 * \param[in] allowed_option_map Map for allowed option types
 * \return True if valid, othewise, False
 */
bool sd_validator::is_valid_number_of_options(entry_type entry_type_, allowed_option_type_map_t& allowed_option_map)
{
    LOG_TRACE("START")
    bool is_valid = true;

    // Checks for maximum allowed number of referenced option type
    // Max endpoint option type = 2, multicast option type = 1
    if ((allowed_option_map[allowed_option_type::ENDPOINT] > 2U)
        || (allowed_option_map[allowed_option_type::MULTICAST] > 1U))
    {
        is_valid = false;
    }

    if (is_valid)
    {
        // Checks for minimum allowed number of referenced option type
        // All entry types can have no options referenced (options = 0)
        // except for Offer and Subscribe entries (endpoint option referenced must be at least 1)
        if ((entry_type_ == entry_type::OFFER_SERVICE) || (entry_type_ == entry_type::SUBS_EVENT_GRP))
        {
            if (allowed_option_map[allowed_option_type::ENDPOINT] < 1U)
            {
                is_valid = false;
                LOG_ERROR("invalid Entry : no referenced Endpoint Option")
            }
        }
    }
    else
    {
        LOG_ERROR("invalid Entry : incorrect number of Allowed Referenced Options {"
                  << "endpoint:" << allowed_option_map[allowed_option_type::ENDPOINT]
                  << "multicast:" << allowed_option_map[allowed_option_type::MULTICAST] << "}")
    }

    LOG_TRACE("END")
    return is_valid;
}

/**
 * \brief Checks validity of major version
 * \param[in] received_major_ver
 * \param[in] required_sd_major_ver
 * \return True if valid, othewise, False
 */
bool sd_validator::is_valid_major_ver(major_version_t received_major_ver, major_version_t required_sd_major_ver)
{
    bool is_valid_major = false;

    if (required_sd_major_ver == received_major_ver)
    {
        is_valid_major = true;
    }
    else
    {
        LOG_DEBUG("invalid Entry : Major Version of received Entry does not match"
                  << "expected:" << HEX_FORMAT(required_sd_major_ver) << "received:" << HEX_FORMAT(received_major_ver)
                  << "}")
    }

    return is_valid_major;
}

/**
 * \brief Checks validity of minor version
 * \param[in] received_minor_ver
 * \param[in] required_sd_minor_ver
 * \return True if valid, othewise, False
 */
bool sd_validator::is_valid_minor_ver(minor_version_t received_minor_ver, minor_version_t required_sd_minor_ver)
{
    bool is_valid_minor = false;
    if ((required_sd_minor_ver == received_minor_ver) || (ANY_MINOR == received_minor_ver))
    {
        is_valid_minor = true;
    }
    else
    {
        LOG_ERROR("invalid Entry : Minor Version of received Entry does not match"
                  << "expected:" << HEX_FORMAT(required_sd_minor_ver) << "received:" << HEX_FORMAT(received_minor_ver)
                  << "}")
    }
    return is_valid_minor;
}

/**
 * \brief Checks whether the Endpoint Option is valid or not
 *
 * \param option Endpoint Option to check
 * \param allowed_options List of allowed option types
 * \return true if the option is valid, otherwise false
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool sd_validator::is_valid_option(option_ptr_t option, entry_type fn_type)
{
    bool is_valid{false};

    option_type type = option->get_type();
    switch (fn_type)
    {
    case entry_type::OFFER_SERVICE:
        is_valid = is_valid_option_type(type, OFFER_OPTIONS.data(), OFFER_OPTIONS.size());
        break;
    case entry_type::FIND_SERVICE:
        is_valid = is_valid_option_type(type, FIND_OPTIONS.data(), FIND_OPTIONS.size());
        break;
    case entry_type::SUBS_EVENT_GRP:
        is_valid = is_valid_option_type(type, SUBS_EVENT_GRP_OPTIONS.data(), SUBS_EVENT_GRP_OPTIONS.size());
        break;
    case entry_type::SUBS_EVENT_GRP_ACK:
        is_valid = is_valid_option_type(type, SUBS_EVENT_GRP_ACK_OPTIONS.data(), SUBS_EVENT_GRP_ACK_OPTIONS.size());
        break;
    default:
        break;
    }

    if (is_valid)
    {
        if ((type == option_type::IPv4_ENDPOINT) || (type == option_type::IPv4_MULTICAST))
        {
            is_valid = is_valid_endpoint_option(std::dynamic_pointer_cast<ip_option_impl>(option));
        }
        else
        {
            LOG_ERROR("invalid Option : unrecognized Option (" << HEX_FORMAT(static_cast<uint8_t>(type)) << ")")
            is_valid = false;
        }
    }

    return is_valid;
}

/**
 * \brief Checks whether the Endpoint Option is valid or not
 *
 * \param option Endpoint Option to check
 * \return true if the option is valid, otherwise false
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
bool sd_validator::is_valid_endpoint_option(ip_option_ptr_t option)
{
    bool is_valid{false};

    option_type type = option->get_type();
    bool is_multicast{false};
    uint16_t addr_len{SD_IPv4_ENDPOINT_OPTION_LENGTH};

    // Check if endpoint is multicast
    if (type == option_type::IPv4_MULTICAST)
    {
        is_multicast = true;
    }

    /* RULECHECKER_comment(1, 5, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    LOG_DEBUG("validating"
              << "IPv4" << (is_multicast ? "Multicast" : "Endpoint") << "Option"
              << "{ length:" << HEX_FORMAT(option->get_length())
              << "discardable_flag:" << option->get_discardable_flag()
              << "protocol:" << HEX_FORMAT(static_cast<uint8_t>(option->get_protocol())) << "}")

    // Length [uint16]: Shall be set to 0x0009 for IPv4 and 0x0015 for IPv6
    if (option->get_length() == addr_len)
    {
        is_valid = true;
    }

    // IPv4-Address [uint32]: Shall transport the IP-Address as 4 Bytes
    if (is_valid)
    {
        is_valid = is_valid_ipv4_address(option->get_IP_address(), is_multicast);
    }

    // Transport Protocol (L4-Proto) [uint8]:
    // Shall be set to the transport layer protocol (ISO/OSI layer 4) based on the IANA/IETF types
    if (is_valid)
    {
        if (is_multicast)
        {
            // Multicast Address: (0x11: UDP)
            if (option->get_protocol() != protocol_type::UDP)
            {
                is_valid = false;
            }
        }
        else
        {
            // Unicast Address: (0x06: TCP, 0x11: UDP)
            if ((option->get_protocol() != protocol_type::TCP) && (option->get_protocol() != protocol_type::UDP))
            {
                is_valid = false;
            }
        }
    }

    if (is_valid)
    {
        // Port should not be 0
        if (option->get_port() == 0U)
        {
            is_valid = false;
        }
    }

    return is_valid;
}

/**
 * \brief Function for SOMEIP SD Header Validator
 * \param[in] rcv_sd_msg_vec
 * \return True if valid, othewise, False
 */
bool sd_validator::is_valid_sd_someip_header(ara::core::Vector<uint8_t>& rcv_sd_msg_vec)
{
    bool is_valid = true;

    if (rcv_sd_msg_vec.size() >= SOMEIP_MSG_HEADER_BYTES)
    {
        service_id_t service_id = static_cast<service_id_t>(
            static_cast<service_id_t>(static_cast<service_id_t>(rcv_sd_msg_vec[IDX_SERVICE_ID]) << 8U)
            | static_cast<service_id_t>(rcv_sd_msg_vec[IDX_SERVICE_ID + 1U]));
        method_id_t method_id = static_cast<method_id_t>(
            static_cast<method_id_t>(static_cast<method_id_t>(rcv_sd_msg_vec[IDX_METHOD_ID]) << 8U)
            | static_cast<method_id_t>(rcv_sd_msg_vec[IDX_METHOD_ID + 1U]));
        client_id_t client_id = static_cast<client_id_t>(
            static_cast<client_id_t>(static_cast<client_id_t>(rcv_sd_msg_vec[IDX_CLIENT_ID]) << 8U)
            | static_cast<client_id_t>(rcv_sd_msg_vec[IDX_CLIENT_ID + 1U]));
        session_id_t session_id = static_cast<session_id_t>(
            static_cast<session_id_t>(static_cast<session_id_t>(rcv_sd_msg_vec[IDX_SESSION_ID]) << 8U)
            | static_cast<session_id_t>(rcv_sd_msg_vec[IDX_SESSION_ID + 1U]));
        protocol_ver_t protocol_ver   = rcv_sd_msg_vec[IDX_PROTOCOL_VER];
        interface_ver_t interface_ver = rcv_sd_msg_vec[IDX_INTERFACE_VER];
        message_type_t message_type   = rcv_sd_msg_vec[IDX_MESSAGE_TYPE];
        return_code_t return_code     = rcv_sd_msg_vec[IDX_RETURN_CODE];

        // PRS_SOMEIPSD_00162: Service Discovery messages shall have a Interface Version (8 Bits) of 0x01.
        if ((service_id != SD_SERVICE_ID) || (method_id != SD_METHOD_ID) || (client_id != SD_CLIENT_ID)
            || (session_id == static_cast<session_id_t>(EMPTY)) || (protocol_ver != SD_PROTOCOL_VERSION)
            || (interface_ver != SD_INTERFACE_VERSION) || (message_type != SD_MESSAGE_TYPE)
            || (return_code != SD_RETURN_CODE))
        {
            is_valid = false;
            LOG_ERROR("invalid SOMEIP-SD header : incorrect header field(s)"
                      << "{ service:" << HEX_FORMAT(service_id) << "method:" << HEX_FORMAT(method_id)
                      << "client:" << HEX_FORMAT(client_id) << "session:" << HEX_FORMAT(session_id)
                      << "protocol:" << HEX_FORMAT(protocol_ver) << "interface:" << HEX_FORMAT(interface_ver)
                      << "message_type:" << HEX_FORMAT(message_type) << "return_code:" << HEX_FORMAT(return_code)
                      << "}")
        }
    }
    else
    {
        is_valid = false;
        LOG_ERROR("invalid SOMEIP-SD header : malformed message { length:" << rcv_sd_msg_vec.size() << "}")
    }

    return is_valid;
}

/**
 * \brief Checks whether the IPv4 Address is valid or not
 *
 * \param octets IPv4 address in octets format
 * \param multicast Flag to determine if address is multicast
 * \return true if the address is valid, otherwise false
 */
bool sd_validator::is_valid_ipv4_address(const ara::core::Vector<uint8_t>& octets, bool multicast)
{
    bool is_valid{false};

    uint32_t addr = 0U;

    // [PRS_SOMEIPSD_00307]
    // Shall transport the unicast IP-Address as four Bytes
    if (octets.size() == 4U)
    {
        is_valid = true;
        addr     = someip_utility::get_uint32_value(octets, 0U);
    }

    // [PRS_SOMEIPSD_00130]
    // The Option is valid (e.g. a multicast endpoint option shall use a multicast IP address)
    if (is_valid)
    {
        is_valid = is_within_ipv4_address_range(addr, multicast);
    }

    return is_valid;
}

/**
 * \brief Checks whether the specified address is within the specified range
 *
 * \param addr IPv4 address from Endpoint Option
 * \param multicast Flag to determine if address is multicast
 * \return true if the address is within range, otherwise false
 */
bool sd_validator::is_within_ipv4_address_range(uint32_t addr, bool multicast)
{
    bool is_valid{false};

    // [TPS_MANI_03005]
    // Addresses between 0.0.0.0 and 223.255.255.255
    // are reserved for unicast communication
    uint32_t lower_limit = 0x00000000U;
    uint32_t upper_limit = 0xDFFFFFFF;

    // [TPS_MANI_03005]
    // The IPv4 addresses reserved for multicast communication
    // are in the range 224.0.0.0 through 239.255.255.255
    if (multicast)
    {
        lower_limit = 0xE0000000;
        upper_limit = 0xEFFFFFFF;
    }

    ara::core::String addr_str        = someip_utility::convert_ipv4_addr_to_string(addr);
    ara::core::String lower_limit_str = someip_utility::convert_ipv4_addr_to_string(lower_limit);
    ara::core::String upper_limit_str = someip_utility::convert_ipv4_addr_to_string(upper_limit);

    // Check if specified address is any value in between the valid range
    if ((addr >= lower_limit) && (addr <= upper_limit))
    {
        is_valid = true;
    }
    else
    {
        LOG_ERROR("invalid IPv4 address {"
                  << "addr:" << addr_str << "range:" << lower_limit_str << "-" << upper_limit_str << "}")
    }

    return is_valid;
}

/**
 * \brief Checks whether the specified addresses are in the same subnet
 *
 * \param addr IPv4 address from Endpoint OptionLO
 * \param sd_addr IPv4 address of SOME/IP-SD
 * \param netmask Network mask of IPv4 address of SOME/IP-SD
 * \return true if the addresses are in the same subnet, otherwise false
 */
bool sd_validator::is_within_same_subnet(uint32_t addr, uint32_t sd_addr, uint32_t netmask)
{
    bool is_valid{false};

    // Get the network address (first address in the subnet)
    // network_addr = bitwise AND result of the IP address and netmask
    uint32_t network_addr = (sd_addr & netmask);

    // Get the broadcast address (last address in the subnet)
    // broadcast_addr = bitwise OR result of network address and inverted netmask
    uint32_t broadcast_addr = (network_addr | (~netmask));

    ara::core::String addr_str           = someip_utility::convert_ipv4_addr_to_string(addr);
    ara::core::String network_addr_str   = someip_utility::convert_ipv4_addr_to_string(network_addr);
    ara::core::String broadcast_addr_str = someip_utility::convert_ipv4_addr_to_string(broadcast_addr);

    // Check if specified address is any value in between the network and broadcast addresses
    // NOTE: network and broadcast address cannot be used
    if ((addr > network_addr) && (addr < broadcast_addr))
    {
        is_valid = true;
    }
    else
    {
        LOG_ERROR("invalid IPv4 address {"
                  << "addr:" << addr_str << " subnet:" << network_addr_str << "-" << broadcast_addr_str << "}")
    }

    return is_valid;
}

/**
 * \brief Checks whether the specified SD buffer has valid length
 *
 * \param buffer Received SD message buffer to check
 * \return true if valid, otherwise false
 */
bool sd_validator::has_valid_length(ara::core::Vector<uint8_t>& buffer)
{
    bool is_valid{true};

    uint32_t message_len{0U};
    uint32_t entries_len{0U};
    uint32_t options_idx{0U};

    // [PRS_SOMEIPSD_00125]
    // Check that at least enough bytes for an empty SOME/IP-SD message are present
    // If the check fails, the message shall be discarded without further actions
    if (buffer.size() < SOMEIP_SD_HDR_FULL_LEN)
    {
        is_valid = false;
        LOG_ERROR("invalid SOMEIP-SD message : not enough bytes for header")
    }

    // [PRS_SOMEIPSD_00153]
    // length is measured in bytes and starts with the first byte after the length field
    // and ends with the last byte of the SOME/IP-SD message.
    if (is_valid)
    {
        message_len = someip_utility::get_uint32_value(buffer, IDX_LENGTH);
        is_valid    = has_valid_message_length(message_len, buffer.size());
    }

    // [PRS_SOMEIPSD_00803]
    // If the length of the Entries Array has an invalid size
    // the message shall be discarded without further actions
    if (is_valid)
    {
        entries_len = someip_utility::get_uint32_value(buffer, IDX_SD_ENTRIES_LENGTH);
        is_valid    = has_valid_entries_length(entries_len, message_len, buffer.size());
    }

    // Check that the options length can be retrieved
    // Actual options checking will be done during processing of entries
    if (is_valid)
    {
        options_idx = IDX_SD_ENTRIES_ARRAY + entries_len;
        is_valid    = has_valid_options_length(options_idx, message_len, buffer.size());
    }

    return is_valid;
}

/**
 * \brief Checks whether the specified length is valid
 *
 * \param message_len Length from SOMEIP Header
 * \param actual_len  Actual size in bytes of the received SOMEIP-SD message
 * \return true if valid, otherwise false
 */
bool sd_validator::has_valid_message_length(const uint32_t message_len, size_t actual_len)
{
    bool is_valid{true};

    if (message_len < SOMEIP_SD_HDR_LEN)
    {
        is_valid = false;
        LOG_ERROR("invalid SOMEIP-SD message : Length is below minimum size"
                  << "{ length:" << message_len << "}")
    }

    if (is_valid)
    {
        if (actual_len < (static_cast<size_t>(SOMEIP_HDR_LEN) + message_len))
        {
            is_valid = false;
            LOG_ERROR("invalid SOMEIP-SD message : Length exceeds actual message size"
                      << "{ length:" << message_len << "message_size:" << actual_len << "}")
        }
    }

    return is_valid;
}

/**
 * \brief Checks whether the specified length is valid
 *
 * \param entries_len Length of Entries Array from SOMEIP-SD Header
 * \param message_len Length from SOMEIP Header
 * \param actual_len  Actual size in bytes of the received SOMEIP-SD message
 * \return true if valid, otherwise false
 */
bool sd_validator::has_valid_entries_length(const uint32_t entries_len, const uint32_t message_len, size_t actual_len)
{
    bool is_valid{true};

    // Check that the Length of Entries is valid
    // [PRS_SOMEIPSD_00268] A Service Entry Type shall be 16 Bytes
    // [PRS_SOMEIPSD_00270] An Eventgroup Entry shall be 16 Bytes
    if ((entries_len % static_cast<uint32_t>(SD_ENTRY_SIZE)) > 0U)
    {
        is_valid = false;
        LOG_ERROR("invalid SOMEIP-SD message : Length of Entries Array has an invalid size"
                  << "{ entries_length:" << entries_len << "}")
    }

    // Check that the entries array would not exceed the message size
    if (is_valid)
    {
        if (actual_len < (SOMEIP_SD_HDR_FULL_LEN + entries_len))
        {
            is_valid = false;
            LOG_ERROR("invalid SOMEIP-SD message : Length of Entries Array exceeds actual message size"
                      << "{ entries_length:" << entries_len << "message_size:" << actual_len << "}")
        }
    }

    // Check that the entries array would not exceed the length field
    if (is_valid)
    {
        if (message_len < (SOMEIP_SD_HDR_LEN + entries_len))
        {
            is_valid = false;
            LOG_ERROR("invalid SOMEIP-SD message : Length of Entries Array exceeds Length field"
                      << "{ entries_length:" << (SOMEIP_SD_HDR_LEN + entries_len) << "length:" << message_len << "}")
        }
    }

    return is_valid;
}

/**
 * \brief Checks whether the specified index is valid
 *
 * \param options_idx Length of Options Array index
 * \param message_len Length from SOMEIP Header
 * \param actual_len  Actual size in bytes of the received SOMEIP-SD message
 * \return true if valid, otherwise false
 */
bool sd_validator::has_valid_options_length(const uint32_t options_idx, const uint32_t message_len, size_t actual_len)
{
    bool is_valid{true};

    if (actual_len < (static_cast<std::size_t>(options_idx) + 4U))
    {
        is_valid = false;
        LOG_ERROR("invalid SOMEIP-SD message : cannot retrieve Options Length"
                  << "{ offset:" << options_idx << "}")
    }

    if (is_valid)
    {
        if ((SOMEIP_HDR_LEN + message_len) < (options_idx + 4U))
        {
            is_valid = false;
            LOG_ERROR("invalid SOMEIP-SD message : cannot retrieve Options Length"
                      << "{ offset:" << options_idx << "}")
        }
    }

    return is_valid;
}

} // namespace someip
} // namespace com
} // namespace ara
