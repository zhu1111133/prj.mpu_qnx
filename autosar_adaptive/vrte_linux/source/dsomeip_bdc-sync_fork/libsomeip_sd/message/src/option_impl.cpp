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
/**
 * \brief Constructor
 */
option_impl::option_impl() : m_type(option_type::UNKNOWN), m_enabled(false), m_length(0)
{
}

/**
 * \brief Destructor
 */
option_impl::~option_impl()
{
}

/**
 * \brief Sets the Length
 * \param[in] length Length in uint16_t format
 */
void option_impl::set_length(uint16_t length)
{
    m_length = length;
}

/**
 * \brief Sets the Discardable Flag
 * \param[in] enabled Discardable Flag in bool format
 */
void option_impl::set_discardable_flag(bool enabled)
{
    m_enabled = enabled;
}

/**
 * \brief Sets the Option Type
 * \param[in] type Option type in option_type format
 */
void option_impl::set_type(option_type type)
{
    m_type = type;
}

/**
 * \brief Gets the Option Type
 * \return Option Type in option_type format
 */
option_type option_impl::get_type() const
{
    return m_type;
}

/**
 * \brief Gets the Discardable Flag
 * \return Discardable Flag in bool format
 */
bool option_impl::get_discardable_flag() const
{
    return m_enabled;
}

/**
 * \brief Gets the Length
 * \return Length in int format
 */
uint16_t option_impl::get_length() const
{
    return m_length;
}

/**
 * \brief Converts Option into Bytes
 * \param[out] option_byte_vector (vector_converter_impl) converter of object to bytes
 * \return bool true
 */
bool option_impl::vector_set_option_common_fields(vector_converter_impl& option_byte_vector) const
{
    uint8_t reserve_first = static_cast<uint8_t>(static_cast<uint8_t>(get_discardable_flag()) << 7U);

    // set data to byte vector
    option_byte_vector.convert_to_bytes(static_cast<uint16_t>(m_length));
    option_byte_vector.convert_to_bytes(static_cast<uint8_t>(m_type));
    option_byte_vector.convert_to_bytes(reserve_first);

    return true;
}

/**
 * \brief Converts Option from bytes to object
 * \param[out] option_byte_vector (vector_converter_impl) converter of bytes to object
 */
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
