//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_UTILS_TAGS_HPP
#define PIPC_SA_UTILS_TAGS_HPP

namespace pipc_sa
{
namespace utils
{
/**
 * @brief Call a function without lock.
 *
 * This tag is used to call a member function of an object
 * without locking its associated mutex.
 */
struct NoLock
{
    /** @brief Comparison operator (required for testing). */
    constexpr bool operator==(NoLock) const
    {
        return true;
    }
};

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_TAGS_HPP
