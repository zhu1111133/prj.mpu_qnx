//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef S2S_TYPE_CONVERT_HPP
#define S2S_TYPE_CONVERT_HPP

#include "s2s/s2s_types.hpp"
#include "s2s/s2s_utils.hpp"

namespace com
{
namespace s2s
{
/**
 * @brief Function that converts a vector of uint8 to a primitive signed type. This function will
 * be generated for types which are signed and integrals. If the bit at iSignalLength is 1, then
 * the number will be interpreted as negative
 * @param iSignalData Vector to be converted
 * @param iSignalLength Length of the signal. If the value of this bit is 1, then the number will be
 * interpreted as negative
 * @return Primitive signed type
 */
template<typename T>
typename std::enable_if<std::is_integral<T>::value && std::is_signed<T>::value && !(std::is_enum<T>::value), T>::type
    convert(const std::vector<uint8_t>& iSignalData, const uint32_t iSignalLength)
{
    T convertValue{0};
    /*
    Rationale for RULECHECKER_comment check_reinterpret_cast below:
    The check 'sizeof(T) > iSignalData.size()' ensures that the number of bytes in 'iSignalData' is sufficient to
    interpret them as an object of type 'T'. If the number of bytes is insufficient, the remaining bytes must be filled
    with zeros depending on the byte order. Therefore, the following reinterpret-cast is well defined.
    */
    if (sizeof(T) > iSignalData.size())
    {
        // Pad 0 at beginning or end of value depending on endianness.
        // Big = beginning, Little = end
        std::array<uint8_t, sizeof(T)> fullData{};
        if (isBig())
        {
            static_cast<void>(std::copy(iSignalData.begin(),
                                        iSignalData.end(),
                                        std::next(fullData.begin(), static_cast<std::ptrdiff_t>(sizeof(T) - iSignalData.size()))));
        }
        else
        {
            static_cast<void>(std::copy(iSignalData.begin(), iSignalData.end(), fullData.begin()));
        }
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The pointer to the byte vector fullData object is reinterpreted as a data object T*. See rationale.", true) */
        // clang-format on
        convertValue = *reinterpret_cast<const T*>(fullData.data());
    }
    else
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The pointer to the byte vector iSignalData object is reinterpreted as a data object T*. See rationale.", true) */
        // clang-format on
        convertValue = *reinterpret_cast<const T*>(iSignalData.data());
    }

    bool isNegative = (convertValue >> (iSignalLength - 1u)) & 0x01u;

    if (isNegative)
    {
        T mask = static_cast<T>((~0u) << (iSignalLength - 1u));
        convertValue |= mask;
    }

    return convertValue;
}

/**
 * @brief Function that converts a vector of uint8 to a primitive type. This function will
 * be generated for all other types which are not signed and integrals
 * @param iSignalData Vector to be converted
 * @param iSignalLength Unused
 * @return Primitive type
 */
template<typename T>
typename std::enable_if<!(std::is_integral<T>::value && std::is_signed<T>::value) && !(std::is_enum<T>::value), T>::type
    convert(const std::vector<uint8_t>& iSignalData, const uint32_t iSignalLength)
{
    /*
    Rationale for RULECHECKER_comment check_reinterpret_cast below:
    The check 'sizeof(T) > iSignalData.size()' ensures that the number of bytes in 'iSignalData' is sufficient to
    interpret them as an object of type 'T'. If the number of bytes is insufficient, the remaining bytes must be filled
    with zeros depending on the byte order. Therefore, the following reinterpret-cast is well defined.
    */
    (void)iSignalLength;
    if (sizeof(T) > iSignalData.size())
    {
        std::array<uint8_t, sizeof(T)> fullData{};
        if (isBig())
        {
            static_cast<void>(std::copy(iSignalData.begin(),
                                        iSignalData.end(),
                                        std::next(fullData.begin(), static_cast<std::ptrdiff_t>(sizeof(T) - iSignalData.size()))));
        }
        else
        {
            static_cast<void>(std::copy(iSignalData.begin(), iSignalData.end(), fullData.begin()));
        }
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The pointer to the byte vector fullData object is reinterpreted as a data object T*. See rationale.", true) */
        // clang-format on
        return *reinterpret_cast<const T*>(fullData.data());
    }
    else
    {
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The pointer to the byte vector iSignalData object is reinterpreted as a data object T*. See rationale.", true) */
        // clang-format on
        return *reinterpret_cast<const T*>(iSignalData.data());
    }
}

/**
 * @brief Function that converts a vector of uint8 to a primitive enum type. This function will
 * be generated for all enum types. It redirects to another convert function depending on the underlying type.
 * @param iSignalData Vector to be converted
 * @param iSignalLength Unused
 * @return Primitive type
 */
template<typename T>
typename std::enable_if<std::is_enum<T>::value, T>::type convert(const std::vector<uint8_t>& iSignalData,
                                                                 const uint32_t iSignalLength)
{
    using typeUnder = typename std::underlying_type<T>::type;
    return static_cast<T>(convert<typeUnder>(iSignalData, iSignalLength));
}
} // namespace s2s
} // namespace com

#endif
