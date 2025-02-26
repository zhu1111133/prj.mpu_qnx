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

#include <cstring>
#include <vector_converter_impl.h>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
vector_converter_impl::vector_converter_impl()
{
}
/**
 * \brief Destructor
 */
vector_converter_impl::~vector_converter_impl()
{
}

/**
 * \brief Set vector data to byte vector
 * \param[in] new_value Vector data
 */
void vector_converter_impl::convert_to_bytes(ara::core::Vector<uint8_t>& new_value)
{
    size_t prev_size = base_vector_.size();
    try
    {
        base_vector_.resize(prev_size + new_value.size());
    }
    catch (std::exception& e)
    {
        LOG_ERROR("exception occurred:" << e.what())
    }
    static_cast<void>(memcpy(base_vector_.data() + prev_size, new_value.data(), new_value.size()));
}

/**
 * \brief Sets uint8_t/uint16_t/uint32_t data to byte vector
 * \param[in] new_value Vector template
 */
template<typename T>
void vector_converter_impl::convert_to_bytes(T new_value)
{
    for (int i = static_cast<int>(sizeof(T)) - 1; i >= 0; i--)
    {
        /* RULECHECKER_comment(1, 1, check_bitop_type, "since the only argument types are unsigned", false) */
        base_vector_.emplace_back(static_cast<uint8_t>(new_value >> (static_cast<uint32_t>(i) * 8U)));
    }
}
void vector_converter_impl::convert_to_bytes(bool new_value)
{
    base_vector_.emplace_back(static_cast<uint8_t>(new_value));
}
template void vector_converter_impl::convert_to_bytes<uint8_t>(uint8_t new_value);
template void vector_converter_impl::convert_to_bytes<uint16_t>(uint16_t new_value);
template void vector_converter_impl::convert_to_bytes<uint32_t>(uint32_t new_value);
// template void vector_converter_impl::convert_to_bytes<bool>(bool new_value);

/**
 * \brief uint8_t/uint16_t/uint32_t data from byte vector
 * \param[out] new_value Vector template
 */
template<typename T>
void vector_converter_impl::convert_to_object(T& new_value)
{
    size_t size = sizeof(T);

    new_value = 0U;

    if ((iterator + size) <= base_vector_.size())
    {
        for (size_t i = 0U; i < size; i++)
        {
            /* RULECHECKER_comment(1, 2, check_bitop_type, "since the only argument types are unsigned", false) */
            new_value = static_cast<T>(
                new_value | static_cast<T>(static_cast<T>(base_vector_[iterator + i]) << ((size - 1U - i) * 8U)));
        }
        iterator += sizeof(T);
    }
}
void vector_converter_impl::convert_to_object(bool& new_value)
{
    size_t size = sizeof(bool);

    new_value = 0;

    if ((iterator + size) <= base_vector_.size())
    {
        new_value = static_cast<bool>((base_vector_[iterator]));
        iterator += sizeof(bool);
    }
}
template void vector_converter_impl::convert_to_object<uint8_t>(uint8_t& new_value);
template void vector_converter_impl::convert_to_object<uint16_t>(uint16_t& new_value);
template void vector_converter_impl::convert_to_object<uint32_t>(uint32_t& new_value);
// template void vector_converter_impl::convert_to_object<bool>(bool& new_value);

} // namespace someip
} // namespace com
} // namespace ara
