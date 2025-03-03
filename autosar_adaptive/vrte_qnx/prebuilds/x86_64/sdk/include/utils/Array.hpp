//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file      array.hpp
/// @brief     Utility functions & classes related to array handling
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    crg2fe

#ifndef QNX_EXM_DELIVERABLES_SRC_UTILS_INC_UTILS_ARRAY_HPP_
#define QNX_EXM_DELIVERABLES_SRC_UTILS_INC_UTILS_ARRAY_HPP_

#include <cstddef>

namespace exm
{
namespace utils
{

/// @brief Return the distance (as in no. of elements) between two pointers of the same type
/// The value returned is unsigned, so it must be clear to the user which one is the 'left-hand'
/// pointer and which is the 'right-hand' pointer
template <typename T>
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
static inline size_t GetPtrDiffUnsigned(const T* ptrRight, const T* ptrLeft)
{
    /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The use of reinterpret_cast does not lead to a foreseeable safety risk.", true) */
    /* RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "The use of reinterpret_cast does not lead to a foreseeable safety risk.", true) */
    return ((reinterpret_cast<size_t>(ptrRight) - reinterpret_cast<size_t>(ptrLeft))
            / sizeof(T)); // PRQA S 3044 # Cast from pointer required to get the difference
}

/// @brief Generic array reference
template <typename T>
using array_ref = T (&)[];

/// @brief Transform a pointer into an array reference
/// Useful for handling MISRA warnings about indexing pointers, e.g. when working with older C style APIs
template <typename T>
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] This variable name overlaps with a variable defined in the conan package.
static inline array_ref<T> PtrToArrayRef(T ptr[])
{
    /* RULECHECKER_comment(2, 1, check_clang_warning, "The use of reinterpret_cast does not lead to a foreseeable safety risk.", true) */
    /* RULECHECKER_comment(1, 1, check_reinterpret_cast, "The use of reinterpret_cast does not lead to a foreseeable safety risk.", true) */
    return reinterpret_cast<array_ref<T>>(*ptr);
}

} // namespace utils
} // namespace exm

#endif // QNX_EXM_DELIVERABLES_SRC_UTILS_INC_UTILS_ARRAY_HPP_