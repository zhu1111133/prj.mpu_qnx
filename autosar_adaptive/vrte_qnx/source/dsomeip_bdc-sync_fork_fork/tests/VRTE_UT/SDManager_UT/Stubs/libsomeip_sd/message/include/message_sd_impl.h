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

#ifndef SOMEIPSD_MESSAGE_SD_IMPL_H
#define SOMEIPSD_MESSAGE_SD_IMPL_H

#include "ara/core/vector.h"
#include "defines.h"
#include "entry_impl.h"
#include "log_manager.h"
#include "message_impl.h"
#include "option_impl.h"
#include "someip_utility.h"

namespace ara
{
namespace com
{
namespace someip
{
using option_ptr_t = std::shared_ptr<option_impl>;
using entry_ptr_t  = std::shared_ptr<entry_impl>;
using option_arr_t = ara::core::Vector<option_ptr_t>;

/**
 * \brief Message class used for methods used for sd message implementation
 */
class message_sd_impl : public message_impl, public std::enable_shared_from_this<message_sd_impl>
{
public:
    /**
     * \brief Constructor
     */
    message_sd_impl();
    /**
     * \brief Constructor
     */
    message_sd_impl(ara::core::Vector<uint8_t>&& stream);
    /**
     * \brief Destructor
     * \brief This function is deleted
     */
    ~message_sd_impl() override;
    // rule of five
    message_sd_impl(const message_sd_impl&) = delete;
    message_sd_impl(message_sd_impl&&)      = delete;
    message_sd_impl& operator=(const message_sd_impl&) = delete;
    message_sd_impl& operator=(message_sd_impl&&) = delete;
    /**
     * \brief Converts vector message to object
     * \param[out] stream
     */
    void deserialize_message();
    /**
     * \brief Converts data to Entry Object
     * \param[in] data
     * \param[in] size
     * \return Entry as entry_ptr_t format
     */
    static entry_ptr_t create_entry(uint8_t* data, int size);
    /**
     * \brief Converts data into option object
     * \param[in] data
     * \param[in] size
     * \return Option as option_ptr_t format
     */
    static option_ptr_t create_option(uint8_t* data, int size);
    /**
     * \brief Sets the Reboot Flag
     * \param[in] enabled boolean value for Reboot Flag
     */
    void set_reboot_flag(bool enabled);
    /**
     * \brief Sets the Unicast Flag
     * \param[in] enabled boolean value for Unicast Flag
     */
    void set_unicast_flag(bool enabled);
    /**
     * \brief Gets the Message Length
     * \return Message Length in length_t format
     */
    length_t get_length() override;
    /**
     * \brief Gets the Received Length of Entries
     * \return Length of Entries in uint32_t format
     */
    uint32_t get_recv_length_of_entries() const;
    /**
     * \brief Gets the Received Length of Options
     * \return Length of Options in uint32_t format
     */
    uint32_t get_recv_length_of_options() const;
    /**
     * \brief Sets the Length of Entries
     * \param[in] entries_length Length of Entries in uint32_t format
     */
    void set_length_of_entries(uint32_t entries_length);
    /**
     * \brief Sets the Length of Options
     * \param[in] options_length Length of Options in uint32_t format
     */
    void set_length_of_options(uint32_t options_length);
    /**
     * \brief Gets the Reboot Flag
     * \return Reboot Flag in boolean format
     */
    bool get_reboot_flag() const;
    /**
     * \brief Gets the Unicast Flag
     * \return Unicast Flag in boolean format
     */
    bool get_unicast_flag() const;
    /**
     * \brief Gets the Length of Entries
     * \return length of entries in uint32_t format
     */
    uint32_t get_length_of_entries();
    /**
     * \brief Gets the Length of Options
     * \return length of options in uint32_t format
     */
    uint32_t get_length_of_options();
    /**
     * \brief Inserts Option into SD Message
     * \param[in] rx_options options as vector of option_ptr_t
     */
    void insert(const option_ptr_t& option);
    /**
     * \brief Insert Entry into SD Message
     * \param[in] entry Entry as entry_ptr_t
     */
    void insert(const entry_ptr_t& entry);
    /**
     * \brief Inserts Option into SD Message
     * \param[in] option Option as option_ptr_t
     */
    void insert(const ara::core::Vector<option_ptr_t>& rx_options);
    /**
     * \brief Insert Entry into SD Message
     * \param[in] entry Entry as entry_ptr_t
     * \param[in] rx_options options as vector of option_ptr_t
     */
    void insert(const entry_ptr_t& entry, const ara::core::Vector<option_ptr_t>& rx_options);
    /**
     * \brief Gets Index of specified option
     * \param[in] option Option to be searched
     * \param[out] Index of Option in uint16_t format
     * \return true - If Index of option is found
     *         false - If Index of option is not found
     */
    bool get_option_index(const option_ptr_t& option, uint16_t& option_index);
    /**
     * \brief Gets all Options of an SD Message
     * \return Options as vector of option_ptr_t
     */
    ara::core::Vector<option_ptr_t> get_options();
    /**
     * \brief Gets all Entries of an SD Message
     * \return Entries as vector of entry_ptr_t
     */
    ara::core::Vector<entry_ptr_t> get_entries();
    /**
     * \brief Adds entries and options to SD message and adjust length
     */
    void serialize_message();

private:
    static bool compare(const option_ptr_t& option_1, const option_ptr_t& option_2);
    static bool compare(const entry_ptr_t& entry_1, const entry_ptr_t& entry_2);

    bool m_reboot_enabled;
    bool m_unicast_enabled;
    uint32_t m_length_of_entries;
    uint32_t m_length_of_options;

public:
    static ara::core::Vector<entry_ptr_t> m_entries;
    static ara::core::Vector<option_ptr_t> m_options;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIPSD_MESSAGE_SD_IMPL_H
