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

#include <service_entry_impl.h>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
service_entry_impl::service_entry_impl() : m_minor_version(0)
{
}

/**
 * \brief Constructor
 * \param[in] stream[]
 * \param[in] size
 */
service_entry_impl::service_entry_impl(uint8_t stream[], int size) : m_minor_version(0)
{
    vector_converter_impl bytes;
    static_cast<void>(bytes.base_vector_.insert(bytes.base_vector_.cend(), stream, stream + size));

    vector_get_service_entry(bytes);
}

/**
 * \brief Destructor
 */
service_entry_impl::~service_entry_impl()
{
}

/**
 * \brief Sets the minor version
 * \param[in] minor_v Value of minor version
 */
void service_entry_impl::set_minor_version(minor_version_t minor_v)
{
    m_minor_version = minor_v;
}

/**
 * \brief Retrieves the minor version
 * \return minor_v Value of minor version in uint32_t format
 */
minor_version_t service_entry_impl::get_minor_version() const
{
    return m_minor_version;
}

/**
 * \brief Converts Service Entry into Bytes
 * \return bytes as vector of uint8_t
 */
void service_entry_impl::convert_to_bytes(ara::core::Vector<uint8_t>& p_vector)
{
    vector_converter_impl bytes;

    vector_set_service_entry(bytes);

    bytes.get_converted(p_vector);
}

/**
 * \brief Converts Service Entry Object into Bytes
 * \param[out] entry_byte_vector (vector_converter_impl) converter of object to bytes
 */
void service_entry_impl::vector_set_service_entry(vector_converter_impl& entry_byte_vector) const
{
    vector_set_entry_common_fields(entry_byte_vector);

    entry_byte_vector.convert_to_bytes(m_minor_version);
}

/**
 * \brief Converts Service Entry Bytes into Object
 * \param[out] entry_byte_vector (vector_converter_impl) converter of bytes to object
 */
void service_entry_impl::vector_get_service_entry(vector_converter_impl& entry_byte_vector)
{
    vector_get_entry_common_fields(entry_byte_vector);

    entry_byte_vector.convert_to_object(m_minor_version);
}

} // namespace someip
} // namespace com
} // namespace ara
