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

#ifndef SOMEIP_VECTOR_CONVERTER_IMPL_H
#define SOMEIP_VECTOR_CONVERTER_IMPL_H

#include "log_manager.h"

#include <ara/core/vector.h>
#include <cstdint>
#include <cstring>
#include <exception>
#include <utility>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Vector converter class used to convert objects(template T) to bytes and add them to base_vector_
 */
class vector_converter_impl
{
public:
    /**
     * \brief Constructor
     */
    vector_converter_impl();
    /**
     * \brief Destructor
     */
    virtual ~vector_converter_impl();
    // rule of five
    /**
     * \brief This function is deleted
     */
    vector_converter_impl(const vector_converter_impl&) = delete;
    /**
     * \brief This function is deleted
     */
    vector_converter_impl(vector_converter_impl&&) = delete;
    /**
     * \brief This function is deleted
     */
    vector_converter_impl& operator=(const vector_converter_impl&) = delete;
    /**
     * \brief This function is deleted
     */
    vector_converter_impl& operator=(vector_converter_impl&&) = delete;

    /**
     * \brief Set vector data to byte vector
     * \param[in] new_value Vector data
     */
    void convert_to_bytes(ara::core::Vector<uint8_t>& new_value);
    /**
     * \brief Sets uint8_t/uint16_t/uint32_t data to byte vector
     * \param[in] new_value Vector template
     */
    template<typename T>
    void convert_to_bytes(T new_value);
    /**
     * \brief Sets uint8_t data to byte vector
     * \param[in] new_value bool value
     */
    void convert_to_bytes(bool new_value);

    /**
     * \brief uint8_t/uint16_t/uint32_t data from byte vector
     * \param[out] new_value Vector template
     */
    template<typename T>
    void convert_to_object(T& new_value);
    /**
     * \brief uint8_t/uint16_t/uint32_t data from byte vector
     * \param[out] new_value bool value
     */
    void convert_to_object(bool& new_value);

    /**
     * \brief Getter for converted vector
     * \param[out] p_vector vector resized and values of base_vector_ copied in it
     */
    inline void get_converted(ara::core::Vector<uint8_t>& p_vector)
    {
        size_t orig_size = p_vector.size();

        p_vector.resize(base_vector_.size() + orig_size);

        static_cast<void>(memcpy(p_vector.data() + orig_size, base_vector_.data(), base_vector_.size()));
    }
    /**
     * \brief Setter for converted vector
     * \param[in] p_vector vector to be copied in base_vector_
     */
    inline void set_converted(ara::core::Vector<uint8_t>& p_vector)
    {
        p_vector.resize(base_vector_.size());

        static_cast<void>(std::move(base_vector_.begin(), base_vector_.end(), p_vector.begin()));
    }
    /* RULECHECKER_comment(1, 2, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ara::core::Vector<uint8_t> base_vector_{};
    size_t iterator = 0;
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
