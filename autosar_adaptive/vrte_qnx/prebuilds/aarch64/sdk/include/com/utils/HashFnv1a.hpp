//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2025 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_UTILS_HASH_FNV_1A_HPP
#define COM_UTILS_HASH_FNV_1A_HPP

#include <cstdint>

namespace com
{
namespace utils
{
/**
 * @brief Function to hash a C string using FNV algorithm variant 1A.
 *
 * @param str Null terminated C string
 * @return uint32_t Hashed value
 */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used for testing.
static inline uint32_t HashFnv1a32(const char str[])
{
    uint32_t hash{0x811c9dc5};

    if (str != nullptr)
    {
        while (*str != static_cast<char>(0))
        {
            hash ^= static_cast<uint32_t>(*str);
            str = &str[1U];
            const uint32_t prime{0x01000193U};
            // coverity[autosar_cpp14_a4_7_1_violation] wrapping is intended
            hash *= prime;
        }
    }
    return hash;
}

/**
 * @brief Function to hash a C string using FNV algorithm variant 1A.
 *
 * @param str Null terminated C string
 * @return uint64_t Hashed value
 */
static inline uint64_t HashFnv1a64(const char str[])
{
    uint64_t hash{0xcbf29ce484222325};
    if (str != nullptr)
    {
        while (*str != static_cast<char>(0))
        {
            hash ^= static_cast<uint64_t>(*str);
            str = &str[1U];
            const uint64_t prime{0x00000100000001B3UL};
            // coverity[autosar_cpp14_a4_7_1_violation] wrapping is intended
            hash *= prime;
        }
    }
    return hash;
}

} // namespace utils
} // namespace com

#endif // COM_UTILS_HASH_FNV_1A_HPP
