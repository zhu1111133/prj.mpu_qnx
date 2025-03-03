//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020-2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file dlt_utils.h
/// @brief simple dlt helper funcs
//==============================================================================

#ifndef BOSCH_VRTE_LOG_DLT_DLT_UTILS_H_
#define BOSCH_VRTE_LOG_DLT_DLT_UTILS_H_

#include <ara/core/string_view.h>
#include <dlt/dlt.h>

namespace bosch {
namespace vrte {
namespace log {

/* To be used whenever a DLT ID is requested, to avoid malformed naming. */
constexpr ara::core::StringView dltId(ara::core::StringView id) noexcept {
    // substr usage might not be no-throw guaranteed - implementation not to be used for series SW
    return (!id.empty() ? id.substr(0U, 4U) : "XXXX");
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_DLT_DLT_UTILS_H_
