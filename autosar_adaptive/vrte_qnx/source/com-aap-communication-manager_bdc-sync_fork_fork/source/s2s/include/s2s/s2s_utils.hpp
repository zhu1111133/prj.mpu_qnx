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

#ifndef S2S_UTILS_HPP
#define S2S_UTILS_HPP

#include "s2s/s2s_types.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace s2s
{
/**
 * @brief Function that returns the byte order of the machine
 * @return TRUE if the byte order of the machine is BigEndian
 */
bool isBig();

/**
 * @brief Function that returns the position of a event config. It will return
 * a PduPosition based on the input
 * @param position Value used to create the PDU Position
 * @return PduPosition
 */
PduPosition getPosition(const uint32_t position);

/**
 * @brief Function to return a new position based on byte order
 * @param startPosition Current start position
 * @param length Value that will be added to the startPosition
 * @param order Byte order that will be used to create the new position
 * @return The new position
 */
PduPosition getNewPosition(const uint32_t startPosition,
                           const uint32_t length,
                           const COMCLIENTFlatBuffer::ByteOrderEnum order);

/**
 * @brief Function that prints S2S information
 * @param buffer Content to be printed
 * @param size Size of the buffer
 * @param desc Short description that is placed before the buffer content
 */
void printS2SBuffer(const uint8_t* buffer, size_t size, const char* desc);

/**
 * @brief Overload operator to log a object of type ISignalConfig
 * @param stream Logging object
 * @param cfg ISignalConfig object
 * @return Logging object reference
 */
ara::log::LogStream& operator<<(ara::log::LogStream& stream, const ISignalConfig& cfg);

/**
 * @brief Overload operator to log a object of type PduPosition
 * @param stream Logging object
 * @param pos PduPosition object
 * @return Logging object reference
 */
ara::log::LogStream& operator<<(ara::log::LogStream& stream, PduPosition pos);

/**
 * @brief Calculate the maximum of one or more size_t values.
 * @param arg The first value.
 * @return The calculated maximum.
 */
// clang-format off
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline constexpr size_t maxOf(size_t arg)
// clang-format on
{
    return arg;
}

/**
 * @brief Calculate the maximum of one or more size_t values.
 * @tparam T Types of the arguments. Should all be size_t.
 * @param arg The first value.
 * @param args The remaining values.
 * @return The calculated maximum.
 */
template<typename... T>
// clang-format off
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: This function is template function, so there is no problem.
constexpr size_t maxOf(size_t arg0, T... args)
// clang-format on
{
    return std::max(arg0, maxOf(args...));
}

} // namespace s2s
} // namespace com

#endif
