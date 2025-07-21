//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_LOAN_ADJUSTSTRIDE_HPP
#define PIPC_LOAN_ADJUSTSTRIDE_HPP

#include "pipc/logger/Logger.hpp"

namespace pipc
{
namespace loan
{
/**
 * @brief Return the required stride of a type with sizeof(T)=size and alignof(T)=align.
 *
 * Returns a stride that is aligned to the alignment requirement of a given type T
 * If stride needs to be altered, a log message is printed with context string to indicate that stride
 * was changed by the respective class depicted by the context string
 */
template<typename T>
inline size_t adjustStride(size_t stride)
{
    size_t ret = stride % 8UL;
    if (ret != 0UL)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        return stride + (8UL - ret);
    }

    return stride;
}

/**
 * @brief Return the required stride of a type with sizeof(T)=size and alignof(T)=align.
 *
 * Returns a stride that is aligned to the alignment requirement of a given type T
 */
template<typename T>
inline size_t calcStride()
{
    return ((sizeof(T) + alignof(T) - 1U) / alignof(T)) * alignof(T);
}

} // namespace loan
} // namespace pipc

#endif // PIPC_LOAN_ADJUSTSTRIDE_HPP
