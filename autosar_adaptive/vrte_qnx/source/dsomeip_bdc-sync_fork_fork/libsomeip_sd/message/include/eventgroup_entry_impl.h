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
/**
 * \brief Message class used for methods used for entry implementation for eventgroups
 */
class eventgroup_entry_impl : public entry_impl
{
public:
    /**
     * \brief Constructor
     */
    eventgroup_entry_impl();
    /**
     * \brief Constructor
     * \param[in] stream[]
     * \param[in] size
     */
    eventgroup_entry_impl(uint8_t stream[], int size);
    /**
     * \brief Destructor
     * \brief This function is deleted
     */
    ~eventgroup_entry_impl() override;
    // rule of five
    eventgroup_entry_impl(const eventgroup_entry_impl&) = delete;
    eventgroup_entry_impl(eventgroup_entry_impl&&)      = delete;
    eventgroup_entry_impl& operator=(const eventgroup_entry_impl&) = delete;
    eventgroup_entry_impl& operator=(eventgroup_entry_impl&&) = delete;
    /**
     * \brief Sets the Minor Version
     * \param[in] minor_v Minor version of the service or service instance
     */
    void set_minor_version(uint32_t minor_v);
    /**
     * \brief Sets the Evengroup Conter in Eventgroup Entry
     * \param[in] counter Eventgroup Counter as uint8_t
     */
    void set_counter(uint8_t counter);
    /**
     * \brief Sets the Eventgroup ID
     * \param[in] eventgroup_id Eventgroup ID of the service or service instance
     */
    void set_eventgroup_id(uint16_t eventgroup_id);
    /**
     * \brief Sets the Reserved value
     * \param[in] reserved Reserved value of subscribe eventgroup entry
     */
    void set_reserved(uint8_t reserved);
    /**
     * \brief Sets the Reserved2 value
     * \param[in] reserved_second Reserved2 value of subscribe eventgroup entry
     */
    void set_reserved_second(uint8_t reserved_second);
    /**
     * \brief Gets the Eventgroup Entry Counter
     * \return Eventgroup Entry Counter as uint8_t
     */
    uint8_t get_counter() const;
    /**
     * \brief Gets the Eventgroup ID
     * \return Eventgroup ID as uint16_t
     */
    uint16_t get_eventgroup_id() const;
    /**
     * \brief Gets the Minor Version
     * \return Minor Version as minor_version_t
     */
    minor_version_t get_minor_version() const;
    /**
     * \brief Gets the Reserved value
     * \return Reserved value as uint8_t
     */
    uint8_t get_reserved() const;
    /**
     * \brief Gets the Reserved2 value
     * \return Reserved2 value as uint8_t
     */
    uint8_t get_reserved_second() const;
    /**
     * \brief Converts Eventgroup Entry to bytes
     * \param[in] p_vecotr Vector that will be converted to bytes
     * \return Eventgroup Entry bytes as vector of uint8_t
     */
    void convert_to_bytes(ara::core::Vector<uint8_t>& p_vector) override;

    /**
     * \brief Converts Eventgroup Entry object to bytes
     * \param[out] entry_byte_vector (vector_converter_impl) converter of object to bytes
     */
    void vector_set_eventgroup_entry(vector_converter_impl& entry_byte_vector) const;
    /**
     * \brief Converts Eventgroup Entry from bytes to object
     * \param[out] entry_byte_vector (vector_converter_impl) converter of bytes to object
     */
    void vector_get_eventgroup_entry(vector_converter_impl& entry_byte_vector);

private:
    uint8_t m_counter = 0;
    uint16_t m_eventgroup_id;
    uint8_t m_reserved        = 0;
    uint8_t m_reserved_second = 0;
    minor_version_t m_minor_version;
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
