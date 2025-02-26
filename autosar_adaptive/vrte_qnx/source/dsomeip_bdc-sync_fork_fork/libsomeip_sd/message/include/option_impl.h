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

#ifndef SOMEIP_OPTION_IMPL_H
#define SOMEIP_OPTION_IMPL_H

#include "ara/core/vector.h"
#include "enumeration_types.h"
#include "message_component_impl.h"
#include "vector_converter_impl.h"

#include <iostream>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Message class used for methods used for implementation of options
 */
class option_impl : public message_component_impl
{
public:
    /**
     * \brief Constructor
     */
    option_impl();
    /**
     * \brief Destructor
     * \brief This function is deleted
     */
    virtual ~option_impl();
    // rule of five
    option_impl& operator=(const option_impl&) = delete;
    option_impl& operator=(option_impl&&) = delete;
    /**
     * \brief Sets the Length
     * \param[in] length Length in uint16_t format
     */
    void set_length(uint16_t length);
    /**
     * \brief Sets the Discardable Flag
     * \param[in] enabled Discardable Flag in bool format
     */
    void set_discardable_flag(bool enabled);
    /**
     * \brief Sets the Option Type
     * \param[in] type Option type in option_type format
     */
    void set_type(option_type type);
    /**
     * \brief Gets the Option Type
     * \return Option Type in option_type format
     */
    option_type get_type() const;
    /**
     * \brief Gets the Discardable Flag
     * \return Discardable Flag in bool format
     */
    bool get_discardable_flag() const;
    /**
     * \brief Gets the Length
     * \return Length in int format
     */
    uint16_t get_length() const;
    /**
     * \brief Converts number to bytes
     * \param[in] p_vecotr Vector that will be converted to bytes
     * \param[in] p_vector Number that is converted
     */
    virtual void convert_to_bytes(ara::core::Vector<uint8_t>& p_vector) = 0;
    /**
     * \brief Converts Option into Bytes
     * \param[out] option_byte_vector (vector_converter_impl) converter of object to bytes
     * \return bool true
     */
    bool vector_set_option_common_fields(vector_converter_impl& option_byte_vector) const;
    /**
     * \brief Converts Option from bytes to object
     * \param[out] option_byte_vector (vector_converter_impl) converter of bytes to object
     */
    void vector_get_option_common_fields(vector_converter_impl& option_byte_vector);

private:
    option_type m_type;
    bool m_enabled;

protected:
    /* RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "The default constructor member initialization is not required.", false) */
    option_impl(const option_impl&) = default;
    option_impl(option_impl&&)      = default;
    /* RULECHECKER_comment(1, 1, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    uint16_t m_length;
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
