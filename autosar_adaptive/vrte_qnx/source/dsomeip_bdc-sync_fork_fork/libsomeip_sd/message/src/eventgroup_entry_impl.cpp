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

#include "primitive_types.h"

#include <eventgroup_entry_impl.h>

namespace ara
{
namespace com
{
namespace someip
{
eventgroup_entry_impl::eventgroup_entry_impl()
    : m_counter(0), m_eventgroup_id(0), m_reserved(0), m_reserved_second(0), m_minor_version(0)
{
}

eventgroup_entry_impl::eventgroup_entry_impl(uint8_t stream[], int size)
    : m_counter(0), m_eventgroup_id(0), m_reserved(0), m_reserved_second(0), m_minor_version(0)
{
    vector_converter_impl bytes;
    static_cast<void>(bytes.base_vector_.insert(bytes.base_vector_.cend(), stream, stream + size));

    vector_get_eventgroup_entry(bytes);
}

eventgroup_entry_impl::~eventgroup_entry_impl()
{
}

void eventgroup_entry_impl::set_minor_version(uint32_t minor_v)
{
    this->m_minor_version = minor_v;
}

void eventgroup_entry_impl::set_counter(uint8_t counter)
{
    // Accept only up to 4 bits
    if (counter <= 0x0FU)
    {
        m_counter = counter;
    }
}

void eventgroup_entry_impl::set_eventgroup_id(uint16_t eventgroup_id)
{
    m_eventgroup_id = eventgroup_id;
}

void eventgroup_entry_impl::set_reserved(uint8_t reserved)
{
    m_reserved = reserved;
}

void eventgroup_entry_impl::set_reserved_second(uint8_t reserved_second)
{
    m_reserved_second = reserved_second;
}

uint8_t eventgroup_entry_impl::get_counter() const
{
    return m_counter;
}

uint16_t eventgroup_entry_impl::get_eventgroup_id() const
{
    return m_eventgroup_id;
}

minor_version_t eventgroup_entry_impl::get_minor_version() const
{
    return m_minor_version;
}

uint8_t eventgroup_entry_impl::get_reserved() const
{
    return m_reserved;
}

uint8_t eventgroup_entry_impl::get_reserved_second() const
{
    return m_reserved_second;
}

void eventgroup_entry_impl::convert_to_bytes(ara::core::Vector<uint8_t>& p_vector)
{
    vector_converter_impl bytes;

    vector_set_eventgroup_entry(bytes);

    bytes.get_converted(p_vector);
}

void eventgroup_entry_impl::vector_set_eventgroup_entry(vector_converter_impl& entry_byte_vector) const
{
    vector_set_entry_common_fields(entry_byte_vector);

    uint8_t reserve_second = static_cast<uint8_t>(m_reserved_second << 4U) | m_counter;

    entry_byte_vector.convert_to_bytes(m_reserved);
    entry_byte_vector.convert_to_bytes(reserve_second);
    entry_byte_vector.convert_to_bytes(m_eventgroup_id);
}

void eventgroup_entry_impl::vector_get_eventgroup_entry(vector_converter_impl& entry_byte_vector)
{
    vector_get_entry_common_fields(entry_byte_vector);

    uint8_t reserve_second;

    entry_byte_vector.convert_to_object(m_reserved);
    entry_byte_vector.convert_to_object(reserve_second);
    entry_byte_vector.convert_to_object(m_eventgroup_id);

    m_reserved_second = (reserve_second >> 4U) & 0x07U;
    m_counter         = reserve_second & 0x0fU;
}
} // namespace someip
} // namespace com
} // namespace ara
