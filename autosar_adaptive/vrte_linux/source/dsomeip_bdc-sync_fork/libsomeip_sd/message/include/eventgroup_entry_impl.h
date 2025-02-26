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

#ifndef SOMEIP_EVENTGROUP_ENTRY_IMPL_H
#define SOMEIP_EVENTGROUP_ENTRY_IMPL_H

#include "entry_impl.h"
#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{
class eventgroup_entry_impl : public entry_impl
{
public:
    eventgroup_entry_impl();
    eventgroup_entry_impl(uint8_t stream[], int size);
    ~eventgroup_entry_impl() override;
    // rule of five
    eventgroup_entry_impl(const eventgroup_entry_impl&)            = delete;
    eventgroup_entry_impl(eventgroup_entry_impl&&)                 = delete;
    eventgroup_entry_impl& operator=(const eventgroup_entry_impl&) = delete;
    eventgroup_entry_impl& operator=(eventgroup_entry_impl&&)      = delete;
    void set_minor_version(uint32_t minor_v);
    void set_counter(uint8_t counter);
    void set_eventgroup_id(uint16_t eventgroup_id);
    void set_reserved(uint8_t reserved);
    void set_reserved_second(uint8_t reserved_second);

    uint8_t get_counter() const;
    uint16_t get_eventgroup_id() const;
    minor_version_t get_minor_version() const;
    uint8_t get_reserved() const;
    uint8_t get_reserved_second() const;

    void convert_to_bytes(ara::core::Vector<uint8_t>& p_vector) override;

    // byte vector accessors
    void vector_set_eventgroup_entry(vector_converter_impl& entry_byte_vector) const;
    void vector_get_eventgroup_entry(vector_converter_impl& entry_byte_vector);

private:
    uint8_t m_counter          = 0;
    uint16_t m_eventgroup_id;
    uint8_t m_reserved        = 0;
    uint8_t m_reserved_second = 0;
    minor_version_t m_minor_version;
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
