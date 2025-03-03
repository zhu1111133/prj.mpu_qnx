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

#ifndef SOMEIP_SD_VALIDATOR_H
#define SOMEIP_SD_VALIDATOR_H

#include "config_manager.h"
#include "constants.h"
#include "log_manager.h"
#include "sd_map_handler.h"
#include "sd_message_factory.h"
#include "service_entry_impl.h"

#include <list>
#include <map>
#include <string>

namespace ara
{
namespace com
{
namespace someip
{
static constexpr uint8_t OFFER_SIZE              = 1U;
static constexpr uint8_t FIND_SIZE               = 0U;
static constexpr uint8_t SUBS_EVENT_GRP_SIZE     = 1U;
static constexpr uint8_t SUBS_EVENT_GRP_ACK_SIZE = 1U;
static constexpr ara::core::Array<option_type, OFFER_SIZE> OFFER_OPTIONS{{option_type::IPv4_ENDPOINT}};
static constexpr ara::core::Array<option_type, FIND_SIZE> FIND_OPTIONS{{}};
static constexpr ara::core::Array<option_type, SUBS_EVENT_GRP_SIZE> SUBS_EVENT_GRP_OPTIONS{{option_type::IPv4_ENDPOINT}};
static constexpr ara::core::Array<option_type, SUBS_EVENT_GRP_ACK_SIZE> SUBS_EVENT_GRP_ACK_OPTIONS{
    {option_type::IPv4_MULTICAST}};
using allowed_option_type_map_t = ara::core::Map<allowed_option_type, uint8_t>;
using option_t                  = std::pair<protocol_type, endpoint_t>;
using buffer_options            = std::set<option_t>;

/**
 * \brief Message class used for methods used for sd validator
 */
class sd_validator
{
public:
    /**
     * \brief Checks validity of received offer service
     * \param[in] offer_entry_opt
     * \param[out] options
     * \return True if received offer service is valid, othewise, False
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static bool is_valid_offer_service(entry_ptr_t offer_entry_opt, ara::core::Vector<option_ptr_t>& options);
    /**
     * \brief Checks validity of received find service
     * \param[in] find_service_entry
     * \param[out] options
     * \return True if received find service is valid, othewise, False
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static bool is_valid_find_service(entry_ptr_t find_service_entry, ara::core::Vector<option_ptr_t>& options);
    /**
     * \brief Checks validity of received subscribe
     * \param[in] subscribe_entry
     * \param[out] options
     * \return True if received subscribe is valid, othewise, False
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static bool is_valid_subscribe(entry_ptr_t subscribe_entry, ara::core::Vector<option_ptr_t>& options);
    /**
     * \brief Checks validity of received subscribe ack / nack
     * \param[in] subscribe_entry
     * \param[out] options
     * \return True if received subscribe ack/nack is valid, othewise, False
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static bool is_valid_subscribe_ack_nack(entry_ptr_t subscribe_entry, ara::core::Vector<option_ptr_t>& options);
    /**
     * \brief Function for SOMEIP SD Header Validator
     * \param[in] rcv_sd_msg_vec
     * \return True if valid, othewise, False
     */
    static bool is_valid_sd_someip_header(ara::core::Vector<uint8_t>& rcv_sd_msg_vec);
    /**
     * \brief Checks whether the specified SD buffer has valid length
     *
     * \param buffer Received SD message buffer to check
     * \return true if valid, otherwise false
     */
    static bool has_valid_length(ara::core::Vector<uint8_t>& buffer);
    /**
     * \brief Checks whether the specified address is within the specified range
     *
     * \param addr IPv4 address from Endpoint Option
     * \param multicast Flag to determine if address is multicast
     * \return true if the address is within range, otherwise false
     */
    static bool is_within_ipv4_address_range(uint32_t addr, bool multicast);

private:
    static bool is_valid_option_type(option_type type, const option_type* options_data, std::size_t options_size);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static bool is_sd_message_valid(entry_ptr_t sd_entry, ara::core::Vector<option_ptr_t>& options, entry_type fn_type);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static bool is_valid_options_arr(entry_ptr_t sd_entry, ara::core::Vector<option_ptr_t>& options, entry_type fn_type);
    static bool is_valid_entry_type(entry_type rcv_entry_type, entry_type fn_type);
    static bool is_valid_number_of_options(entry_type entry_type_, allowed_option_type_map_t& allowed_option_map);
    static bool is_valid_major_ver(major_version_t received_major_ver, major_version_t required_sd_major_ver);
    static bool is_valid_minor_ver(minor_version_t received_minor_ver, minor_version_t required_sd_minor_ver);

    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static bool is_valid_option(option_ptr_t option, entry_type fn_type);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static bool is_valid_endpoint_option(ip_option_ptr_t option);

    static bool is_valid_service_instance(service_id_t sd_entry_svc,
                                          instance_id_t sd_entry_inst,
                                          service_id_t map_service_id,
                                          instance_id_t map_instance_id);

    static bool is_valid_ipv4_address(const ara::core::Vector<uint8_t>& octets, bool multicast);

    static bool has_valid_message_length(const uint32_t message_len, size_t actual_len);
    static bool has_valid_entries_length(const uint32_t entries_len, const uint32_t message_len, size_t actual_len);
    static bool has_valid_options_length(const uint32_t options_idx, const uint32_t message_len, size_t actual_len);
};
} // namespace someip
} // namespace com
} // namespace ara

#endif
