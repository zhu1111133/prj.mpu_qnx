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
/**
 * \brief Struct used for keeping information of entry options
 */
struct option_s
{
    uint8_t m_num_of_options  = 0;
    uint8_t m_index_of_option = 0;
    option_type m_option_type{};
};

/**
 * \brief Message class used for methods used for entry implementation
 */
class entry_impl : public message_component_impl
{
public:
    /**
     * \brief Constructor
     */
    entry_impl();
    /**
     * \brief Destructor
     * \brief This function is deleted
     */
    virtual ~entry_impl();
    // rule of five
    entry_impl& operator=(const entry_impl&) = delete;
    entry_impl& operator=(entry_impl&&) = delete;
    /**
     * \brief Set Entry Type
     * \param[in] type of Entry as entry_type
     */
    void set_type(entry_type type);
    /**
     * \brief Sets the Service ID
     * \param[in] svc_id Service ID of the service or service instance
     */
    void set_service_id(uint16_t svc_id);
    /**
     * \brief Sets the Instance ID
     * \param[in] inst_id Instance ID of the service or service instance
     */
    void set_instance_id(uint16_t inst_id);
    /**
     * \brief Sets the Major version
     * \param[in] mjr_ver Major version of the service or service instance
     */
    void set_major_ver(uint8_t mjr_ver);
    /**
     * \brief Sets Entry TTL
     * \param[in] ttl TTL of Entry as uint32_t
     */
    void set_ttl(uint32_t ttl);
    /**
     * \brief Gets Entry Type
     * \return Entry type as entry_type format
     */
    entry_type get_type() const;
    /**
     * \brief Gets index of First Option in Entry Options
     * \return index of first option as uint8_t format
     */
    uint8_t get_first_option_run() const;
    /**
     * \brief Gets index of Second Option in Entry Options
     * \return index of second option as uint8_t format
     */
    uint8_t get_second_option_run() const;
    /**
     * \brief Gets Number of First Option
     * \return number of first option as uint8_t format
     */
    uint8_t get_num_first_option() const;
    /**
     * \brief Gets Number of Second Option
     * \return number of second option as uint8_t format
     */
    uint8_t get_num_second_option() const;
    /**
     * \brief Gets Service ID
     * \return Service ID in uint16_t format
     */
    uint16_t get_service_id() const;
    /**
     * \brief Gets Instance ID
     * \return Instance ID in uint16_t format
     */
    uint16_t get_instance_id() const;
    /**
     * \brief Gets Major version
     * \return Major version in uint8_t format
     */
    uint8_t get_major_ver() const;
    /**
     * \brief Gets Entry TTL
     * \return Entry TTL in uint32_t format
     */
    uint32_t get_ttl() const;

    /**
     * \brief Adds option in Entry Options
     * \param[in] option as option_impl
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void add_option(std::shared_ptr<option_impl> option);
    /**
     * \brief Adds option in Entry Options
     * \param[in] option as option_impl
     */
    void add_option(int parent_options_size, const ara::core::Vector<std::shared_ptr<option_impl>>& options);
    /**
     * \brief Clears number of options for first and second options
     */
    void clear_options();
    /**
     * \brief Converts number to bytes
     * \param[in] p_vector Number that is converted
     */
    virtual void convert_to_bytes(ara::core::Vector<uint8_t>& p_vector) = 0;
    /**
     * \brief Gets the allowed option type based on Autosar Table 4.1
     * \param[in] option as option_type Type of option
     */
    static allowed_option_type get_allowed_option_type(option_type option);

    /**
     * \brief Converts common entry fields in all types of entries to bytes
     * \param[in] entry_byte_vector (vector_converter_impl) converter of object to convert to bytes
     */
    void vector_set_entry_common_fields(vector_converter_impl& entry_byte_vector) const;
    /**
     * \brief Converts common entry fields in all types of entries to object
     * \param[out] entry_byte_vector (vector_converter_impl) converter of bytes to convert to object
     */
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
