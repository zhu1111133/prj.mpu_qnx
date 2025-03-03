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

#ifndef SOMEIP_SERVICE_ENTRY_IMPL_H
#define SOMEIP_SERVICE_ENTRY_IMPL_H

#include "entry_impl.h"
#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Message class used for methods used for service entry implementation
 */
class service_entry_impl : public entry_impl
{
public:
    /**
     * \brief Constructor
     */
    service_entry_impl();
    /**
     * \brief Constructor
     * \param[in] stream[]
     * \param[in] size
     */
    service_entry_impl(uint8_t stream[], int size);
    /**
     * \brief Destructor
     * \brief This function is deleted
     */
    ~service_entry_impl() override;
    // rule of five
    service_entry_impl(const service_entry_impl&) = delete;
    service_entry_impl(service_entry_impl&&)      = delete;
    service_entry_impl& operator=(const service_entry_impl&) = delete;
    service_entry_impl& operator=(service_entry_impl&&) = delete;
    /**
     * \brief Sets the minor version
     * \param[in] minor_v Value of minor version
     */
    void set_minor_version(minor_version_t minor_v);
    /**
     * \brief Retrieves the minor version
     * \return minor_v Value of minor version in uint32_t format
     */
    minor_version_t get_minor_version() const;
    /**
     * \brief Converts Service Entry into Bytes
     * \param[in] p_vecotr Vector that will be converted to bytes
     * \return bytes as vector of uint8_t
     */
    void convert_to_bytes(ara::core::Vector<uint8_t>& p_vector) override;
    /**
     * \brief Converts Service Entry Object into Bytes
     * \param[out] entry_byte_vector (vector_converter_impl) converter of object to bytes
     */
    void vector_set_service_entry(vector_converter_impl& entry_byte_vector) const;
    /**
     * \brief Converts Service Entry Bytes into Object
     * \param[out] entry_byte_vector (vector_converter_impl) converter of bytes to object
     */
    void vector_get_service_entry(vector_converter_impl& entry_byte_vector);

private:
    minor_version_t m_minor_version;
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
