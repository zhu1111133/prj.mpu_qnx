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
/**
 * \brief Constructor
 */
message_sd_impl::message_sd_impl()
    : m_reboot_enabled(true), m_unicast_enabled(true), m_length_of_entries(0), m_length_of_options(0)
{
}

/**
 * \brief Destructor
 */
message_sd_impl::~message_sd_impl()
{
}

/**
 * \brief Converts vector message to object
 * \param[out] stream
 */
void message_sd_impl::convert_message(ara::core::Vector<uint8_t>& stream)
{
    convert_to_message(stream);

    if (stream.size() > SOMEIP_MSG_HEADER_BYTES)
    {
        m_reboot_enabled  = (stream[16U] & 0x80U) > 0U;
        m_unicast_enabled = (stream[16U] & 0x40U) > 0U;

        m_length_of_entries = someip_utility::get_uint32_value(stream, SD_LENGTH_OF_ENTRIES_IDX);

        size_t entries_last_idx = SD_ENTRIES_ARRAY_IDX + m_length_of_entries;
        m_length_of_options     = someip_utility::get_uint32_value(stream, static_cast<uint32_t>(entries_last_idx));

        entry_ptr_t entry_ptr;

        for (size_t idx = SD_ENTRIES_ARRAY_IDX; idx < entries_last_idx; idx += static_cast<size_t>(SD_ENTRY_SIZE))
        {
            entry_ptr = create_entry(&stream[idx], SD_ENTRY_SIZE);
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
            if (stream.size() < (idx + 1U))
            {
                LOG_DEBUG("stopped parsing Option Array : unable to get Option Length")
                break;
            }

            uint16_t len = static_cast<uint16_t>((static_cast<uint16_t>(static_cast<uint16_t>(stream[idx]) << 8U)
                                                  | static_cast<uint16_t>(stream[idx + 1U]))
                                                 + (SD_OPTION_LENGTH_SIZE + SD_OPTION_TYPE_SIZE));

            if (stream.size() < (idx + len))
            {
                LOG_DEBUG(
                    "stopped parsing Option Arvray : message size less than expected option last index { message_size:"
                    << stream.size() << "expected_option_last_index:" << stream.size() << "}")
                break;
            }
            else if (options_last_idx < (idx + len))
            {
                LOG_DEBUG("stopped parsing Option Array : option last index less than expected { expected:"
                          << (idx + len) << "actual:" << options_last_idx << "}")
                break;
            }

            option_ptr = create_option(&stream[idx], static_cast<int>(len));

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

/**
 * \brief Converts data to Entry Object
 * \param[in] data
 * \param[in] size
 * \return Entry as entry_ptr_t format
 */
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

/**
 * \brief Converts data into option object
 * \param[in] data
 * \param[in] size
 * \return Option as option_ptr_t format
 */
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

/**
 * \brief Sets the Reboot Flag
 * \param[in] enabled boolean value for Reboot Flag
 */
void message_sd_impl::set_reboot_flag(bool enabled)
{
    m_reboot_enabled = enabled;
}

/**
 * \brief Sets the Unicast Flag
 * \param[in] enabled boolean value for Unicast Flag
 */
void message_sd_impl::set_unicast_flag(bool enabled)
{
    m_unicast_enabled = enabled;
}

/**
 * \brief Gets the Message Length
 * \return Message Length in length_t format
 */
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

/**
 * \brief Sets the Length of Entries
 * \param[in] entries_length Length of Entries in uint32_t format
 */
void message_sd_impl::set_length_of_entries(uint32_t entries_length)
{
    m_length_of_entries = entries_length;
}

/**
 * \brief Gets the Received Length of Entries
 * \return Length of Entries in uint32_t format
 */
uint32_t message_sd_impl::get_recv_length_of_entries() const
{
    return m_length_of_entries;
}

/**
 * \brief Gets the Received Length of Options
 * \return Length of Options in uint32_t format
 */
uint32_t message_sd_impl::get_recv_length_of_options() const
{
    return m_length_of_options;
}

/**
 * \brief Sets the Length of Options
 * \param[in] options_length Length of Options in uint32_t format
 */
void message_sd_impl::set_length_of_options(uint32_t options_length)
{
    m_length_of_options = options_length;
}

/**
 * \brief Gets the Reboot Flag
 * \return Reboot Flag in boolean format
 */
bool message_sd_impl::get_reboot_flag() const
{
    return m_reboot_enabled;
}

/**
 * \brief Gets the Unicast Flag
 * \return Unicast Flag in boolean format
 */
bool message_sd_impl::get_unicast_flag() const
{
    return m_unicast_enabled;
}

/**
 * \brief Gets the Length of Entries
 * \return length of entries in uint32_t format
 */
uint32_t message_sd_impl::get_length_of_entries()
{
    return static_cast<uint32_t>(shared_from_this()->entries.size() * static_cast<uint32_t>(SD_ENTRY_SIZE));
}

/**
 * \brief Gets the Length of Options
 * \return length of options in uint32_t format
 */
uint32_t message_sd_impl::get_length_of_options()
{
    uint32_t retval = 0U;

    for (option_ptr_t member : options)
    {
        retval += static_cast<uint32_t>(member->get_length()) + 3U;
    }

    return retval;
}

/**
 * \brief Inserts Option into SD Message
 * \param[in] rx_options options as vector of option_ptr_t
 */
void message_sd_impl::insert(const ara::core::Vector<option_ptr_t>& rx_options)
{
    static_cast<void>(options.insert(options.cend(), rx_options.begin(), rx_options.end()));
}

/**
 * \brief Inserts Option into SD Message
 * \param[in] option Option as option_ptr_t
 */
void message_sd_impl::insert(const option_ptr_t& option)
{
    options.emplace_back(option);
}

/**
 * \brief Insert Entry into SD Message
 * \param[in] entry Entry as entry_ptr_t
 * \return bool true if entry is inserted, otherwise false
 */
void message_sd_impl::insert(const entry_ptr_t& entry)
{
    entries.emplace_back(entry);
}

/**
 * \brief Insert Entry into SD Message
 * \param[in] entry Entry as entry_ptr_t
 * \param[in] rx_options options as vector of option_ptr_t
 * \return bool true if entry is inserted, otherwise false
 */
void message_sd_impl::insert(const entry_ptr_t& entry, const ara::core::Vector<option_ptr_t>& rx_options)
{
    entries.emplace_back(entry);
    static_cast<void>(options.insert(options.cend(), rx_options.begin(), rx_options.end()));
}

/**
 * \brief Converts to big Endian
 * \param[in] value Value to be converted
 * \return Big Endian as vector of uint8_t
 */
template<typename T>
static ara::core::Vector<uint8_t> big_endian(T value)
{
    size_t ctr = sizeof(value);

    ara::core::Vector<uint8_t> output(ctr);

    while (ctr > 0U)
    {
        /* RULECHECKER_comment(1, 1, check_bitop_type, "since the only argument types are unsigned", false) */
        output[--ctr] = static_cast<uint8_t>(value & 0xFFU);
        /* RULECHECKER_comment(1, 1, check_bitop_type, "since the only argument types are unsigned", false) */
        value = value >> 8U;
    }

    return output;
}

/**
 * \brief Converts SD Message to bytes
 * \return bytes as vector of uint8_t
 */
ara::core::Vector<uint8_t> message_sd_impl::convert_to_bytes()
{
    ara::core::Vector<uint8_t> bytearray;

    shared_from_this()->set_length(shared_from_this()->get_length());
    message_impl::convert_to_bytes(bytearray);

    bytearray.emplace_back(static_cast<uint8_t>(static_cast<uint8_t>(static_cast<uint8_t>(m_reboot_enabled) << 7U)
                                                | static_cast<uint8_t>(static_cast<uint8_t>(m_unicast_enabled) << 6U)));
    bytearray.emplace_back(0);
    bytearray.emplace_back(0);
    bytearray.emplace_back(0);

    ara::core::Vector<uint8_t> temp = big_endian(get_length_of_entries());
    for (uint8_t val : temp)
    {
        bytearray.push_back(val);
    }

    for (entry_ptr_t entry : entries)
    {
        entry->convert_to_bytes(bytearray);
    }

    temp = big_endian(get_length_of_options());

    bytearray.emplace_back(temp[0U]);
    bytearray.emplace_back(temp[1U]);
    bytearray.emplace_back(temp[2U]);
    bytearray.emplace_back(temp[3U]);

    for (option_ptr_t option : options)
    {
        option->convert_to_bytes(bytearray);
    }

    return bytearray;
}

/**
 * \brief Gets Index of specified option
 * \param[in] option Option to be searched
 * \param[out] Index of Option in uint16_t format
 * \return true - If Index of option is found
 *         false - If Index of option is not found
 */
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

/**
 * \brief Gets all Options of an SD Message
 * \return Options as vector of option_ptr_t
 */
ara::core::Vector<option_ptr_t> message_sd_impl::get_options()
{
    return shared_from_this()->options;
}

/**
 * \brief Gets all Entries of an SD Message
 * \return Entries as vector of entry_ptr_t
 */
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
            if ((ip_option_1->get_port() == ip_option_2->get_port())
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
                if (std::dynamic_pointer_cast<service_entry_impl>(entry_1)->get_minor_version()
                    == std::dynamic_pointer_cast<service_entry_impl>(entry_2)->get_minor_version())
                {
                    is_equal = true;
                }
                break;
            case entry_type::SUBS_EVENT_GRP:
            case entry_type::SUBS_EVENT_GRP_ACK:
                if (std::dynamic_pointer_cast<eventgroup_entry_impl>(entry_1)->get_eventgroup_id()
                    == std::dynamic_pointer_cast<eventgroup_entry_impl>(entry_2)->get_eventgroup_id())
                {
                    is_equal = true;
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
