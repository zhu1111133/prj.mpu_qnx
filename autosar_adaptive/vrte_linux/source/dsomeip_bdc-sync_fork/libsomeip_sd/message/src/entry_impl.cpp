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

#include "entry_impl.h"

#include "enumeration_types.h"
#include "message_sd_impl.h"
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
entry_impl::entry_impl()
    : m_type(entry_type::FIND_SERVICE), m_service_id(0), m_instance_id(0), m_major_version_id(0), m_ttl(0)
{
}

/**
 * \brief Destructor
 */
entry_impl::~entry_impl()
{
}

/**
 * \brief Set Entry Type
 * \param[in] type of Entry as entry_type
 */
void entry_impl::set_type(entry_type type)
{
    m_type = type;
}

/**
 * \brief Sets the Service ID
 * \param[in] svc_id Service ID of the service or service instance
 */
void entry_impl::set_service_id(uint16_t svc_id)
{
    m_service_id = svc_id;
}

/**
 * \brief Sets the Instance ID
 * \param[in] inst_id Instance ID of the service or service instance
 */
void entry_impl::set_instance_id(uint16_t inst_id)
{
    m_instance_id = inst_id;
}

/**
 * \brief Sets the Major version
 * \param[in] mjr_ver Major version of the service or service instance
 */
void entry_impl::set_major_ver(uint8_t mjr_ver)
{
    m_major_version_id = mjr_ver;
}

/**
 * \brief Sets Entry TTL
 * \param[in] ttl TTL of Entry as uint32_t
 */
void entry_impl::set_ttl(uint32_t ttl)
{
    // Allow only up to 24bits
    if (ttl <= 0x00FFFFFFU)
    {
        m_ttl = ttl;
    }
}

/**
 * \brief Gets Entry Type
 * \return Entry type as entry_type format
 */
entry_type entry_impl::get_type() const
{
    return m_type;
}

/**
 * \brief Gets index of First Option in Entry Options
 * \return index of first option as uint8_t format
 */
uint8_t entry_impl::get_first_option_run() const
{
    return m_first_option.m_index_of_option;
}

/**
 * \brief Gets index of Second Option in Entry Options
 * \return index of second option as uint8_t format
 */
uint8_t entry_impl::get_second_option_run() const
{
    return m_second_option.m_index_of_option;
}

/**
 * \brief Gets Number of First Option
 * \return number of first option as uint8_t format
 */
uint8_t entry_impl::get_num_first_option() const
{
    return m_first_option.m_num_of_options;
}

/**
 * \brief Gets Number of Second Option
 * \return number of second option as uint8_t format
 */
uint8_t entry_impl::get_num_second_option() const
{
    return m_second_option.m_num_of_options;
}

/**
 * \brief Gets Service ID
 * \return Service ID in uint16_t format
 */
uint16_t entry_impl::get_service_id() const
{
    return m_service_id;
}

/**
 * \brief Gets Instance ID
 * \return Instance ID in uint16_t format
 */
uint16_t entry_impl::get_instance_id() const
{
    return m_instance_id;
}

/**
 * \brief Gets Major version
 * \return Major version in uint8_t format
 */
uint8_t entry_impl::get_major_ver() const
{
    return m_major_version_id;
}

/**
 * \brief Gets Entry TTL
 * \return Entry TTL in uint32_t format
 */
uint32_t entry_impl::get_ttl() const
{
    return m_ttl;
}

/**
 * \brief Adds option in Entry Options
 * \param[in] option as option_impl
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void entry_impl::add_option(std::shared_ptr<option_impl> option)
{
    uint16_t index_input       = static_cast<uint16_t>(FAIL_VALUE);
    bool is_option_index_exist = false;

    if (auto parent = this->get_parent_message().lock())
    {
        is_option_index_exist = parent->get_option_index(option, index_input);
    }

    if (is_option_index_exist)
    {
        bool for_second_option = false;
        if (m_first_option.m_num_of_options == 0U)
        {
            m_first_option.m_num_of_options++;
            m_first_option.m_index_of_option = static_cast<uint8_t>(index_input);
            m_first_option.m_option_type     = option->get_type();
        }
        else
        {
            if (get_allowed_option_type(m_first_option.m_option_type) == get_allowed_option_type(option->get_type()))
            {
                m_first_option.m_num_of_options++;
            }
            else
            {
                for_second_option = true;
            }
        }

        if (for_second_option)
        {
            if (m_second_option.m_num_of_options == 0U)
            {
                m_second_option.m_num_of_options++;
                m_second_option.m_index_of_option = static_cast<uint8_t>(index_input);
                m_second_option.m_option_type     = option->get_type();
            }
            else
            {
                if (get_allowed_option_type(m_second_option.m_option_type)
                    == get_allowed_option_type(option->get_type()))
                {
                    m_second_option.m_num_of_options++;
                }
            }
        }
    }
}

/**
 * \brief Adds option in Entry Options
 * \param[in] option as option_impl
 */
void entry_impl::add_option(int parent_options_size, const ara::core::Vector<std::shared_ptr<option_impl>>& options)
{
    clear_options();

    for (auto option : options)
    {
        bool for_second_option = false;
        if (m_first_option.m_num_of_options == 0U)
        {
            m_first_option.m_num_of_options++;
            m_first_option.m_index_of_option = static_cast<uint8_t>(parent_options_size);
            m_first_option.m_option_type     = option->get_type();
        }
        else
        {
            if (get_allowed_option_type(m_first_option.m_option_type) == get_allowed_option_type(option->get_type()))
            {
                m_first_option.m_num_of_options++;
            }
            else
            {
                for_second_option = true;
            }

            if (for_second_option)
            {
                if (m_second_option.m_num_of_options == 0U)
                {
                    m_second_option.m_num_of_options++;
                    m_second_option.m_index_of_option = static_cast<uint8_t>(static_cast<uint8_t>(parent_options_size)
                                                                             + m_first_option.m_num_of_options);
                    m_second_option.m_option_type     = option->get_type();
                }
                else
                {
                    if (get_allowed_option_type(m_second_option.m_option_type)
                        == get_allowed_option_type(option->get_type()))
                    {
                        m_second_option.m_num_of_options++;
                    }
                }
            }
        }
    }
}

/**
 * \brief Clears number of options for first and second options
 */
void entry_impl::clear_options()
{
    m_first_option.m_num_of_options  = 0U;
    m_second_option.m_num_of_options = 0U;
}

/**
 * \brief Gets the allowed option type based on Autosar Table 4.1
 * \param[in] option as option_type Type of option
 */
allowed_option_type entry_impl::get_allowed_option_type(option_type option)
{
    allowed_option_type ret = allowed_option_type::UNKNOWN;
    switch (option)
    {
    case option_type::IPv4_ENDPOINT:
        ret = allowed_option_type::ENDPOINT;
        break;
    case option_type::IPv4_MULTICAST:
        ret = allowed_option_type::MULTICAST;
        break;
    default:
        break;
    }
    return ret;
}

/**
 * \brief Converts common entry fields in all types of entries to bytes
 * \param[in] entry_byte_vector (vector_converter_impl) converter of object to convert to bytes
 */
void entry_impl::vector_set_entry_common_fields(vector_converter_impl& entry_byte_vector) const
{
    uint8_t number_of_options = static_cast<uint8_t>(
        static_cast<uint8_t>(static_cast<uint8_t>(m_first_option.m_num_of_options) << 4U)
        | (m_second_option.m_num_of_options));
    // TTL uses 3 bytes of space
    uint8_t ttl1  = static_cast<uint8_t>(m_ttl >> 16U);
    uint16_t ttl2 = static_cast<uint16_t>(m_ttl & 0x0000ffffU);

    // set data to byte vector
    entry_byte_vector.convert_to_bytes(static_cast<uint8_t>(m_type));
    entry_byte_vector.convert_to_bytes(m_first_option.m_index_of_option);
    entry_byte_vector.convert_to_bytes(m_second_option.m_index_of_option);
    entry_byte_vector.convert_to_bytes(number_of_options);
    entry_byte_vector.convert_to_bytes(m_service_id);
    entry_byte_vector.convert_to_bytes(m_instance_id);
    entry_byte_vector.convert_to_bytes(m_major_version_id);
    entry_byte_vector.convert_to_bytes(ttl1);
    entry_byte_vector.convert_to_bytes(ttl2);
}

/**
 * \brief Converts common entry fields in all types of entries to object
 * \param[out] entry_byte_vector (vector_converter_impl) converter of bytes to convert to object
 */
void entry_impl::vector_get_entry_common_fields(vector_converter_impl& entry_byte_vector)
{
    uint8_t type;
    uint8_t number_of_options;
    // TTL uses 3 bytes of space
    uint8_t ttl1;
    uint16_t ttl2;

    // get data from byte vector
    entry_byte_vector.convert_to_object(type);
    entry_byte_vector.convert_to_object(m_first_option.m_index_of_option);
    entry_byte_vector.convert_to_object(m_second_option.m_index_of_option);
    entry_byte_vector.convert_to_object(number_of_options);
    entry_byte_vector.convert_to_object(m_service_id);
    entry_byte_vector.convert_to_object(m_instance_id);
    entry_byte_vector.convert_to_object(m_major_version_id);
    entry_byte_vector.convert_to_object(ttl1);
    entry_byte_vector.convert_to_object(ttl2);

    m_first_option.m_num_of_options  = static_cast<uint8_t>(number_of_options >> 4U);
    m_second_option.m_num_of_options = number_of_options & 0x0fU;
    m_ttl                            = (static_cast<uint32_t>(ttl1) << 16U) | static_cast<uint32_t>(ttl2);
    m_type                           = static_cast<entry_type>(type);
}

} // namespace someip
} // namespace com
} // namespace ara
