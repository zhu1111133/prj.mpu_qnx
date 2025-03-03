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

#include "message_sd_impl.h"

#include "defines.h"
#include "eventgroup_entry_impl.h"
#include "ip_option_impl.h"
#include "message_impl.h"
#include "service_entry_impl.h"

#include <vector>

namespace ara
{
namespace com
{
namespace someip
{
message_sd_impl::message_sd_impl()
    : m_reboot_enabled(true), m_unicast_enabled(true), m_length_of_entries(0), m_length_of_options(0)
{
    ara::core::Vector<uint8_t> msg(128U); // reserve space to accomodate most SD messages to minimize resizes
    set_message(std::move(msg));
}

message_sd_impl::message_sd_impl(ara::core::Vector<uint8_t>&& stream)
    : m_reboot_enabled(true), m_unicast_enabled(true), m_length_of_entries(0), m_length_of_options(0)
{
    set_message(std::move(stream));
}

message_sd_impl::~message_sd_impl()
{
}

void message_sd_impl::deserialize_message()
{
    if (m_message.size() > SOMEIP_MSG_HEADER_BYTES)
    {
        m_reboot_enabled  = (m_message[16U] & 0x80U) > 0U;
        m_unicast_enabled = (m_message[16U] & 0x40U) > 0U;

        m_length_of_entries = someip_utility::get_uint32_value(m_message, SD_LENGTH_OF_ENTRIES_IDX);

        size_t entries_last_idx = SD_ENTRIES_ARRAY_IDX + m_length_of_entries;
        m_length_of_options     = someip_utility::get_uint32_value(m_message, static_cast<uint32_t>(entries_last_idx));

        entry_ptr_t entry_ptr;

        for (size_t idx = SD_ENTRIES_ARRAY_IDX; idx < entries_last_idx; idx += static_cast<size_t>(SD_ENTRY_SIZE))
        {
            entry_ptr = create_entry(&m_message[idx], SD_ENTRY_SIZE);
            if (entry_ptr != nullptr)
            {
                /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                entry_ptr->set_parent_message(shared_from_this());
                entries.emplace_back(entry_ptr);
            }
        }

        option_ptr_t option_ptr;
        size_t options_idx      = entries_last_idx + SD_OPTIONS_HEADER_SIZE;
        size_t options_last_idx = options_idx + m_length_of_options;

        for (size_t idx = options_idx; idx < options_last_idx;)
        {
            if (m_message.size() < (idx + 1U))
            {
                LOG_DEBUG("stopped parsing Option Array : unable to get Option Length")
                break;
            }

            uint16_t len = static_cast<uint16_t>((static_cast<uint16_t>(static_cast<uint16_t>(m_message[idx]) << 8U)
                                                  | static_cast<uint16_t>(m_message[idx + 1U]))
                                                 + (SD_OPTION_LENGTH_SIZE + SD_OPTION_TYPE_SIZE));

            if (m_message.size() < (idx + len))
            {
                LOG_DEBUG(
                    "stopped parsing Option Arvray : message size less than expected option last index { message_size:"
                    << m_message.size() << "expected_option_last_index:" <<  (idx + len) << "}")
                break;
            }
            else if (options_last_idx < (idx + len))
            {
                LOG_DEBUG("stopped parsing Option Array : option last index less than expected { expected:"
                          << (idx + len) << "actual:" << options_last_idx << "}")
                break;
            }

            option_ptr = create_option(&m_message[idx], static_cast<int>(len));

            if (option_ptr != nullptr)
            {
                /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                option_ptr->set_parent_message(shared_from_this());
                options.emplace_back(option_ptr);

                idx += (len);
            }
            else
            {
                LOG_DEBUG("stopped parsing Option Array : unrecognized Option")
                break;
            }
        }
    }
}

entry_ptr_t message_sd_impl::create_entry(uint8_t* data, int size)
{
    entry_ptr_t pointer = nullptr;

    switch (data[0])
    {
    case 0x00U: // FindService
    case 0x01U: // OfferService
        pointer = std::make_shared<service_entry_impl>(data, size);
        break;
    case 0x06U: // Subscribe
    case 0x07U: // SubscribeAck
        pointer = std::make_shared<eventgroup_entry_impl>(data, size);
        break;
    default:
        break;
    }

    return pointer;
}

option_ptr_t message_sd_impl::create_option(uint8_t* data, int size)
{
    option_ptr_t pointer = nullptr;

    if ((data[2] == 0x04U) || (data[2] == 0x14U)) // IPv4 Endpoint option || IPv4 Multicast option
    {
        if ((size % 12) == 0)
        {
            pointer = std::make_shared<ip_option_impl>(data, size);
        }
    }

    return pointer;
}

void message_sd_impl::set_reboot_flag(bool enabled)
{
    m_reboot_enabled = enabled;
}

void message_sd_impl::set_unicast_flag(bool enabled)
{
    m_unicast_enabled = enabled;
}

length_t message_sd_impl::get_length()
{
    length_t retval_len = 0U;

    retval_len += SD_MESSAGE_HEADER_SIZE;
    retval_len += SD_ENTRIES_HEADER_SIZE;
    retval_len += get_length_of_entries();
    retval_len += SD_OPTIONS_HEADER_SIZE;
    retval_len += get_length_of_options();

    return retval_len;
}

void message_sd_impl::set_length_of_entries(uint32_t entries_length)
{
    m_length_of_entries = entries_length;
}

uint32_t message_sd_impl::get_recv_length_of_entries() const
{
    return m_length_of_entries;
}

uint32_t message_sd_impl::get_recv_length_of_options() const
{
    return m_length_of_options;
}

void message_sd_impl::set_length_of_options(uint32_t options_length)
{
    m_length_of_options = options_length;
}

bool message_sd_impl::get_reboot_flag() const
{
    return m_reboot_enabled;
}

bool message_sd_impl::get_unicast_flag() const
{
    return m_unicast_enabled;
}

uint32_t message_sd_impl::get_length_of_entries()
{
    return static_cast<uint32_t>(shared_from_this()->entries.size() * static_cast<uint32_t>(SD_ENTRY_SIZE));
}

uint32_t message_sd_impl::get_length_of_options()
{
    uint32_t retval = 0U;

    for (option_ptr_t member : options)
    {
        retval += static_cast<uint32_t>(member->get_length()) + 3U;
    }

    return retval;
}

void message_sd_impl::insert(const ara::core::Vector<option_ptr_t>& rx_options)
{
    static_cast<void>(options.insert(options.cend(), rx_options.begin(), rx_options.end()));
}

void message_sd_impl::insert(const option_ptr_t& option)
{
    options.emplace_back(option);
}

void message_sd_impl::insert(const entry_ptr_t& entry)
{
    entries.emplace_back(entry);
}

void message_sd_impl::insert(const entry_ptr_t& entry, const ara::core::Vector<option_ptr_t>& rx_options)
{
    entries.emplace_back(entry);
    static_cast<void>(options.insert(options.cend(), rx_options.begin(), rx_options.end()));
}

void message_sd_impl::serialize_message()
{
    auto entries_len = get_length_of_entries();
    auto options_len = get_length_of_options();

    auto length = get_length();
    set_length(length);
    m_message.resize(SOMEIP_HDR_LEN + length);

    m_message[16U] = static_cast<uint8_t>(static_cast<uint8_t>(static_cast<uint8_t>(m_reboot_enabled) << 7U)
                                                | static_cast<uint8_t>(static_cast<uint8_t>(m_unicast_enabled) << 6U));

    // entries length
    const auto entries_len_offset = 16U + 4U;
    m_message[entries_len_offset]       = static_cast<uint8_t>(entries_len >> 24);
    m_message[entries_len_offset + 1]   = static_cast<uint8_t>(entries_len >> 16);
    m_message[entries_len_offset + 2]   = static_cast<uint8_t>(entries_len >> 8);
    m_message[entries_len_offset + 3]   = static_cast<uint8_t>(entries_len & 0xFF);

    // entries
    auto entries_offset = entries_len_offset + sizeof(uint32_t);
    for (entry_ptr_t entry : entries)
    {
        ara::core::Vector<uint8_t> entry_vector; //TODO serialize entries directly into SD vector message (m_message)
        entry->convert_to_bytes(entry_vector);
        memcpy(m_message.data() + entries_offset, entry_vector.data(), entry_vector.size());
        entries_offset += entry_vector.size();
    }

    // options length
    const auto options_len_offset = entries_offset;
    m_message[options_len_offset]       = static_cast<uint8_t>(options_len >> 24);
    m_message[options_len_offset + 1]   = static_cast<uint8_t>(options_len >> 16);
    m_message[options_len_offset + 2]   = static_cast<uint8_t>(options_len >> 8);
    m_message[options_len_offset + 3]   = static_cast<uint8_t>(options_len & 0xFF);

    // options
    auto options_offset = options_len_offset + sizeof(uint32_t);
    for (option_ptr_t option : options)
    {
        ara::core::Vector<uint8_t> option_vector; //TODO serialize entries directly into SD vector message (m_message)
        option->convert_to_bytes(option_vector);
        memcpy(m_message.data() + options_offset, option_vector.data(), option_vector.size());
        options_offset += option_vector.size();
    }
}


bool message_sd_impl::get_option_index(const option_ptr_t& option, uint16_t& option_index)
{
    bool is_option_index_found = false;
    for (uint16_t counter = 0U; counter < options.size(); counter++)
    {
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (compare(options[counter], option))
        {
            option_index          = counter;
            is_option_index_found = true;
            break;
        }
    }
    return is_option_index_found;
}

ara::core::Vector<option_ptr_t> message_sd_impl::get_options()
{
    return shared_from_this()->options;
}

ara::core::Vector<entry_ptr_t> message_sd_impl::get_entries()
{
    return shared_from_this()->entries;
}

/**
 * \brief Compares values of two options
 * \param[in] option_1 First Option to be compared
 * \param[in] option_2 Second Option to be compared
 * \return bool true is values are the same, otherwise false
 */
bool message_sd_impl::compare(const option_ptr_t& option_1, const option_ptr_t& option_2)
{
    bool is_equal = false;
    // check type
    option_type option_1_type = option_1->get_type();
    option_type option_2_type = option_2->get_type();

    if (option_1_type == option_2_type)
    {
        if ((option_1_type == option_type::IPv4_ENDPOINT) || (option_1_type == option_type::IPv4_MULTICAST))
        {
            auto ip_option_1 = std::dynamic_pointer_cast<ip_option_impl>(option_1);
            auto ip_option_2 = std::dynamic_pointer_cast<ip_option_impl>(option_2);
            if ((ip_option_1 && ip_option_2) && (ip_option_1->get_port() == ip_option_2->get_port())
                && (ip_option_1->get_protocol() == ip_option_2->get_protocol())
                && (ip_option_1->get_IP_address_integer() == ip_option_2->get_IP_address_integer()))
            {
                is_equal = true;
            }
        }
    }

    return is_equal;
}

/**
 * \brief Compares values of two entries
 * \param[in] entry_1 First Entry to be compared
 * \param[in] entry_2 Second Entry to be compared
 * \return bool true is values are the same, otherwise false
 */
bool message_sd_impl::compare(const entry_ptr_t& entry_1, const entry_ptr_t& entry_2)
{
    bool is_equal = false;
    if (entry_1->get_type() == entry_2->get_type())
    {
        if ((entry_1->get_service_id() == entry_2->get_service_id())
            && (entry_1->get_instance_id() == entry_2->get_instance_id())
            && (entry_1->get_major_ver() == entry_2->get_major_ver()))
        {
            switch (entry_1->get_type())
            {
            case entry_type::FIND_SERVICE:
            case entry_type::OFFER_SERVICE:
            {
                auto service_entry_1 = std::dynamic_pointer_cast<service_entry_impl>(entry_1);
                auto service_entry_2 = std::dynamic_pointer_cast<service_entry_impl>(entry_2);
                if (service_entry_1 && service_entry_2
                    && (service_entry_1->get_minor_version() == service_entry_2->get_minor_version()))
                {
                    is_equal = true;
                }
            }
            break;
            case entry_type::SUBS_EVENT_GRP:
            case entry_type::SUBS_EVENT_GRP_ACK:
            {
                auto eventgroup_entry_1 = std::dynamic_pointer_cast<eventgroup_entry_impl>(entry_1);
                auto eventgroup_entry_2 = std::dynamic_pointer_cast<eventgroup_entry_impl>(entry_2);
                if (eventgroup_entry_1 && eventgroup_entry_2
                    && (eventgroup_entry_1->get_eventgroup_id() == eventgroup_entry_2->get_eventgroup_id()))
                {
                    is_equal = true;
                }
            }
            break;
            }
        }
    }
    return is_equal;
}

} // namespace someip
} // namespace com
} // namespace ara
