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

class message_sd_impl : public message_impl, public std::enable_shared_from_this<message_sd_impl>
{
public:
    message_sd_impl();
    ~message_sd_impl() override;
    // rule of five
    message_sd_impl(const message_sd_impl&)            = delete;
    message_sd_impl(message_sd_impl&&)                 = delete;
    message_sd_impl& operator=(const message_sd_impl&) = delete;
    message_sd_impl& operator=(message_sd_impl&&)      = delete;

    void convert_message(ara::core::Vector<uint8_t>& stream);
    static entry_ptr_t create_entry(uint8_t* data, int size);
    static option_ptr_t create_option(uint8_t* data, int size);
    void set_reboot_flag(bool enabled);
    void set_unicast_flag(bool enabled);
    length_t get_length() override;
    uint32_t get_recv_length_of_entries() const;
    uint32_t get_recv_length_of_options() const;
    void set_length_of_entries(uint32_t entries_length);
    void set_length_of_options(uint32_t options_length);
    bool get_reboot_flag() const;
    bool get_unicast_flag() const;
    uint32_t get_length_of_entries();
    uint32_t get_length_of_options();
    void insert(const option_ptr_t& option);
    void insert(const entry_ptr_t& entry);
    void insert(const ara::core::Vector<option_ptr_t>& rx_options);
    void insert(const entry_ptr_t& entry, const ara::core::Vector<option_ptr_t>& rx_options);
    bool get_option_index(const option_ptr_t& option, uint16_t& option_index);
    ara::core::Vector<option_ptr_t> get_options();
    ara::core::Vector<entry_ptr_t> get_entries();
    ara::core::Vector<uint8_t> convert_to_bytes();

private:
    static bool compare(const option_ptr_t& option_1, const option_ptr_t& option_2);
    static bool compare(const entry_ptr_t& entry_1, const entry_ptr_t& entry_2);

    bool m_reboot_enabled;
    bool m_unicast_enabled;
    uint32_t m_length_of_entries;
    uint32_t m_length_of_options;

    ara::core::Vector<entry_ptr_t> entries{};
    ara::core::Vector<option_ptr_t> options{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIPSD_MESSAGE_SD_IMPL_H
