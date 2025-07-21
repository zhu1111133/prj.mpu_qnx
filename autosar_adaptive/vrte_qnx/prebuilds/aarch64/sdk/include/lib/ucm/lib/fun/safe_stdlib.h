// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/fun/safe_stdlib.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN__SAFE_STDLIB_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN__SAFE_STDLIB_H_

#include <cerrno>

#include <limits>
#include <cstdlib>
#include <type_traits>
#include "ucm/lib/fun/string_view.h"
#include "ucm/lib/fun/cpputils.h"

/// @addtogroup bosch_vrte_ucm_lib_fun
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

// clang-format off
/// @brief Safe wrapper around std::stroul
/// @return true on success, false on failure
template<typename T,
    std::enable_if_t<std::is_integral<T>::value, bool> = true>
constexpr inline static bool
// RULECHECKER_comment(1, 3, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused
// coverity[autosar_cpp14_a0_1_3_violation] This Static function is used in other source code of this project
safe_strtoul(const char* str, char** str_end, int base, T* res) noexcept
{
    if ((str == nullptr) or (res == nullptr)) {
        return false;
    }

    errno = 0;
    char* ptr_end{nullptr};
    // coverity[autosar_cpp14_m0_3_2_violation:FALSE] #62175: errno is only set when return value is -1. Here there are no special cases for different errno
    unsigned long lll{std::strtoul(str, &ptr_end, base)};
    if(lll == 0U or lll == std::numeric_limits<decltype(lll)>::max()) {
        if (errno == ERANGE) {
            return false;
        }
    }
    if (str_end != nullptr) {
        *str_end = ptr_end;
    }
    if (ptr_end == str) {
        return false;
    }

    return safe_cast(*res, lll);
}
// clang-format on

// clang-format off
/// @brief Safe wrapper around std::stroul
/// @return true on success, false on failure
template<typename T,
    std::enable_if_t<std::is_integral<T>::value, bool> = true>
// RULECHECKER_comment(1, 2, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
constexpr inline static bool
safe_strtoull(const char* str, char** str_end, int base, T* res) noexcept
{
    if ((str == nullptr) or (res == nullptr)) {
        return false;
    }

    errno = 0;
    char* ptr_end{nullptr};
    unsigned long long lll{std::strtoull(str, &ptr_end, base)};
    if(lll == 0U or lll == std::numeric_limits<decltype(lll)>::max()) {
        if (errno == ERANGE) {
            return false;
        }
    }
    if (str_end != nullptr) {
        *str_end = ptr_end;
    }
    if (ptr_end == str) {
        return false;
    }
    return safe_cast(*res, lll);
}
// clang-format on

// clang-format off
template<typename U,
    std::enable_if_t<std::is_integral<U>::value, bool> = true>
unsigned count_digits(U number, int base = 10) noexcept
{
    if (base < 2) {
        return 0U;
    }

   unsigned count{1U};
   while(number >= static_cast<U>(base)) {
      number = number / static_cast<U>(base);
      count++;
   }
   return count;
}
// clang-format on

/// @brief Covert an ASCII representation of HEX sequence to binary sequence.
/// The sbuff is assumed to hold a '\0' terminated ASCII representation of a
/// HEX sequence. The dbuff will hold the result of the conversion from ASCII
/// to binary and is at lease size bytes large.
/// @param[out] dbuff Buffer to hold the binary representation of the sequence.
/// @param[in] sbuff '\0' terminated string holding the ASCII sequence.
/// @param[in] size The size of the binary sequence buffer (dbuff)
/// @return true when conversion is successful, false otherwise.
bool convertTEXTto16(void* dbuff, const char* sbuff, std::size_t size) noexcept;

/// @brief Covert a binary HEX sequence to ASCII representation.
/// The sbuff is assumed to hold a HEX binary sequence.
/// The dbuff will hold the result of the conversion from HEX binary to ASCII.
/// The dbuff is expected to be 2*size + 1 bytes large.
/// @param[out] dbuff Buffer to hold the binary representation of the sequence.
/// @param[in] sbuff '\0' terminated string holding the ASCII sequence.
/// @param[in] size The size of the binary sequence buffer (dbuff)
/// @return true when conversion is successful, false otherwise.
bool convert16toTEXT(char* dbuff, const void* sbuff, std::size_t size) noexcept;

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif /* UCM_AAP_LIBRARY__UCM_LIB_FUN__SAFE_STDLIB_H_ */
