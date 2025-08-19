//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_UTILS_PERMISSION_HPP
#define PIPC_SA_UTILS_PERMISSION_HPP

#include <cstddef>
#include <cstdint>

namespace pipc_sa
{
namespace utils
{
/**
 * @brief Permission.
 *
 * Used whenever access permissions need to be defined.
 */
enum class Permission : uint8_t
{
    kNone      = 0,
    kRead      = 1, /**< Read permission */
    kWrite     = 2, /**< Write permission */
    kReadWrite = 3  /**< Read & Write permission */
};

/**
 * @brief Perform bitwise OR on two Permission values.
 */
inline Permission bitwise_or(Permission a, Permission b)
{
    return static_cast<Permission>(static_cast<size_t>(a) | static_cast<size_t>(b));
}

/**
 * @brief Perform bitwise AND on two Permission values.
 */
inline Permission bitwise_and(Permission a, Permission b)
{
    return static_cast<Permission>(static_cast<size_t>(a) & static_cast<size_t>(b));
}

/**
 * @brief Perform bitwise OR-assign on a Permission value.
 */
inline Permission& bitwise_or_assign(Permission& a, Permission b)
{
    a = static_cast<Permission>(static_cast<size_t>(a) | static_cast<size_t>(b));
    return a;
}

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_PERMISSION_HPP
