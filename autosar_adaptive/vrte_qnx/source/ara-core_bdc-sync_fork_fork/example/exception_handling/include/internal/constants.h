// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
// @copyright (c) [2023] by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================================

#ifndef ARA_CORE_INTERNAL_CONSTANTS_H_
#define ARA_CORE_INTERNAL_CONSTANTS_H_

#include <unwind.h>

#include <cstdint>
#include <exception>
#include <typeinfo>

namespace ara {
namespace core {
namespace internal {
constexpr std::size_t MAX_MESSAGE_SZ = 128UL;

// Size of a __cxa_exception struct
constexpr std::size_t exception_size = sizeof(std::type_info *) + sizeof(void *) +
                                       2UL * sizeof(std::terminate_handler) + sizeof(void *) + sizeof(int)
#ifdef __ARM_EABI_UNWINDER__
                                       + sizeof(void *) + sizeof(int)
#else
                                       + sizeof(int) + 2UL * sizeof(const unsigned char *) + sizeof(_Unwind_Ptr) +
                                       sizeof(void *)
#endif
                                       + sizeof(_Unwind_Exception);

// Size of a __cxa_refcounted_exception, accounts for increased size of the struct due to alignment
constexpr std::size_t refcounted_exception_size =
    ((sizeof(int) + alignof(_Unwind_Exception) - 1UL) & ~(alignof(_Unwind_Exception) - 1UL)) + exception_size;

// Maximum size of an exception (minus exception_size in the beginning)
constexpr std::size_t buffer_size = 1024UL;
// Maximum number of simultaneuous exceptions
constexpr std::size_t number_exceptions = 1024UL;
}  // namespace internal

}  // namespace core

}  // namespace ara

#endif
