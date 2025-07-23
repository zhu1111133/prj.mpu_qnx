//==============================================================================
//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

/// @file matcher_operators.h
/// @brief overload operators for LogLevel, LogMode and DLT ID
//==============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_MATCHER_OPERATORS_H_
#define BOSCH_VRTE_LOG_CORE_MATCHER_OPERATORS_H_

#include "ara/log/common.h"
#include "core/log_level_conversion.h"

// Required for the definition of DLT_ID_SIZE from the implicit include to dlt.h
#include "dlt/dlt_msg_hdr.h"

namespace ara {
namespace log {

inline std::ostream& operator<<(std::ostream& os, ara::log::LogLevel level) {
    return os << internal::GetLogLevelString(level);
}

inline typename std::underlying_type<ara::log::LogMode>::type operator&(ara::log::LogMode lhs, ara::log::LogMode rhs) {
    return (static_cast<typename std::underlying_type<ara::log::LogMode>::type>(lhs) &
            static_cast<typename std::underlying_type<ara::log::LogMode>::type>(rhs));
}

/// @brief Provide overload to log the ara::log::LogMode to streams
inline std::ostream &operator<<(std::ostream& out, ara::log::LogMode mode) {
    out << "[";
    if (mode & ara::log::LogMode::kRemote) {
        out << " kRemote";
    }
    if (mode & ara::log::LogMode::kFile) {
        out << " kFile";
    }
    if (mode & ara::log::LogMode::kConsole) {
        out << " kConsole";
    }
    out << " ]";

    return out;
}

namespace internal {

/// @brief To be used whenever a DLT ID is requested, to avoid malformed naming.
// coverity[exn_spec_violation] An exception of type std::out_of_range is never thrown by design, due to size limit checks on the substring creation.
constexpr ara::core::StringView dltId(ara::core::StringView id) noexcept {
    // coverity[fun_call_w_exception] An exception of type std::out_of_range is never thrown by design, due to size limit checks on the substring creation.
    return (!id.empty() ? id.substr(0U, std::min(static_cast<size_t>(id.length()), static_cast<size_t>(DLT_ID_SIZE))) : "XXXX");
}

}  // namespace internal

}  // namespace log
}  // namespace ara

#endif  // BOSCH_VRTE_LOG_CORE_MATCHER_OPERATORS_H_
