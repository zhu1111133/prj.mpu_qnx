//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/tar/fun/safe_stdlib.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_tar_fun

#ifndef SAFE_TAR__UCM_TAR_FUN__SAFE_STDLIB_H_
#define SAFE_TAR__UCM_TAR_FUN__SAFE_STDLIB_H_

#include <cerrno>

#include <limits>
#include <cstdlib>
#include <type_traits>

#include "ucm/tar/fun/cpputils.h"

/// @addtogroup bosch_vrte_ucm_tar_fun
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace fun {

// clang-format off
/// @brief Safe wrapper around std::stroul
/// @return true on success, false on failure
template<typename T,
    std::enable_if_t<std::is_integral<T>::value, bool> = true>
constexpr inline static bool
// RULECHECKER_comment(1, 2, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] wi 56899 - The identifier name is not reused
safe_strtoul(const char* str, char** str_end, int base, T* res) noexcept
{
    if ((str == nullptr) or (res == nullptr)) {
        return false;
    }

    errno = 0;
    char* ptr_end{nullptr};
    // coverity[autosar_cpp14_m0_3_2_violation:FALSE] #62175 - No need to check for errno, return value indicates error status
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
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif /* SAFE_TAR__UCM_TAR_FUN__SAFE_STDLIB_H_ */
