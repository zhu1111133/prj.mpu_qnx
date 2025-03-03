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

#ifndef SOMEIP_ENTRY_IMPL_H
#define SOMEIP_ENTRY_IMPL_H

#include "ara/core/vector.h"
#include "enumeration_types.h"
#include "message_component_impl.h"
#include "option_impl.h"
#include "vector_converter_impl.h"

#include <iostream>

namespace ara
{
namespace com
{
namespace someip
{
struct option_s
{
    uint8_t m_num_of_options  = 0;
    uint8_t m_index_of_option = 0;
    option_type m_option_type{};
};

class entry_impl : public message_component_impl
{
public:
    entry_impl();
    virtual ~entry_impl();
    // rule of five
    entry_impl& operator=(const entry_impl&) = delete;
    entry_impl& operator=(entry_impl&&)      = delete;

    void set_type(entry_type type);
    void set_service_id(uint16_t svc_id);
    void set_instance_id(uint16_t inst_id);

    void set_major_ver(uint8_t mjr_ver);
    void set_ttl(uint32_t ttl);

    entry_type get_type() const;
    uint8_t get_first_option_run() const;
    uint8_t get_second_option_run() const;
    uint8_t get_num_first_option() const;
    uint8_t get_num_second_option() const;

    uint16_t get_service_id() const;
    uint16_t get_instance_id() const;

    uint8_t get_major_ver() const;
    uint32_t get_ttl() const;

    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_option(std::shared_ptr<option_impl> option);
    void add_option(int parent_options_size, const ara::core::Vector<std::shared_ptr<option_impl>>& options);
    void clear_options();

    virtual void convert_to_bytes(ara::core::Vector<uint8_t>& p_vector) = 0;
    static allowed_option_type get_allowed_option_type(option_type option);

    // byte vector accessors
    void vector_set_entry_common_fields(vector_converter_impl& entry_byte_vector) const;
    void vector_get_entry_common_fields(vector_converter_impl& entry_byte_vector);

protected:
    /* RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "The default constructor member initialization is not required.", false) */
    entry_impl(const entry_impl&) = default;
    entry_impl(entry_impl&&)      = default;

private:
    entry_type m_type;
    option_s m_first_option{};
    option_s m_second_option{};

    uint16_t m_service_id;
    uint16_t m_instance_id;

    uint8_t m_major_version_id;
    uint32_t m_ttl;
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
