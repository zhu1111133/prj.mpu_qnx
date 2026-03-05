//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2025] ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#ifndef LIB_CORE_TYPES_VERSION_H
#define LIB_CORE_TYPES_VERSION_H

#include "ara/core/extension/version_info.h"

#define LIB_CORE_TYPES_VERSION_MAJOR 7
#define LIB_CORE_TYPES_VERSION_MINOR 0
#define LIB_CORE_TYPES_VERSION_PATCH 3
#define LIB_CORE_TYPES_VERSION_STRING "7.0.3"
#define LIB_CORE_TYPES_VERSION_CONTROL_ID "a13b0ac52a106e98ebdb4f4801aa1aefe7125850"

namespace apext {
namespace core {

/// Get version information
inline ara::core::extension::VersionInfoView Version() noexcept
{
    return ara::core::extension::VersionInfoView(LIB_CORE_TYPES_VERSION_MAJOR,
                                                 LIB_CORE_TYPES_VERSION_MINOR,
                                                 LIB_CORE_TYPES_VERSION_PATCH,
                                                 LIB_CORE_TYPES_VERSION_STRING,
                                                 LIB_CORE_TYPES_VERSION_CONTROL_ID);
}

}  // namespace core
}  // namespace apext

#endif // LIB_CORE_TYPES_VERSION_H
