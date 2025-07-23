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

#ifndef PIPC_SA_UTILS_CACHELINESIZE_HPP
#define PIPC_SA_UTILS_CACHELINESIZE_HPP

#include <cstddef>
#include <new>

namespace pipc_sa
{
/** @brief Definition of the required size if we want variables to be
 * cache-aligned. */
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
static constexpr size_t cacheLineSize = 64UL;

namespace utils
{
/**
 * @brief Return the required alignment of a type.
 *
 * Returns either the natural alignment of a given type, or
 * an increased alignment in case cache line alignment is desired.
 */
template<typename T, bool CacheAligned>
constexpr size_t GetAlignment()
{
    if (CacheAligned)
    {
        return ((alignof(T) < cacheLineSize) ? cacheLineSize : alignof(T));
    }
    else
    {
        return alignof(T);
    }
}

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_CACHELINESIZE_HPP
