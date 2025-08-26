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

#include "option_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
option_impl::option_impl() : m_type(option_type::UNKNOWN), m_enabled(false), m_length(0)
{
}

option_impl::~option_impl()
{
}

void option_impl::set_length(uint16_t length)
{
    m_length = length;
}

void option_impl::set_discardable_flag(bool enabled)
{
    m_enabled = enabled;
}

void option_impl::set_type(option_type type)
{
    m_type = type;
}

option_type option_impl::get_type() const
{
    return m_type;
}

bool option_impl::get_discardable_flag() const
{
    return m_enabled;
}

uint16_t option_impl::get_length() const
{
    return m_length;
}

bool option_impl::vector_set_option_common_fields(vector_converter_impl& option_byte_vector) const
{
    uint8_t reserve_first = static_cast<uint8_t>(static_cast<uint8_t>(get_discardable_flag()) << 7U);

    // set data to byte vector
    option_byte_vector.convert_to_bytes(static_cast<uint16_t>(m_length));
    option_byte_vector.convert_to_bytes(static_cast<uint8_t>(m_type));
    option_byte_vector.convert_to_bytes(reserve_first);

    return true;
}

void option_impl::vector_get_option_common_fields(vector_converter_impl& option_byte_vector)
{
    uint8_t type;
    uint8_t reserve_first = 0U;
    bool discardable;

    // get data from byte vector
    option_byte_vector.convert_to_object(m_length);
    option_byte_vector.convert_to_object(type);
    option_byte_vector.convert_to_object(reserve_first);

    set_type(static_cast<option_type>(type));
    discardable = (static_cast<uint8_t>(reserve_first >> 7U) > 0U) ? true : false;
    set_discardable_flag(discardable);
}

} // namespace someip
} // namespace com
} // namespace ara
