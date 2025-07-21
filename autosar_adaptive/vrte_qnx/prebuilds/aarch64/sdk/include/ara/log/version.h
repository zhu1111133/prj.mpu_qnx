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

#ifndef LIBRB_ARA_LOG_VERSION_H
#define LIBRB_ARA_LOG_VERSION_H

#include "ara/core/extension/version_info.h"

#define LIBRB_ARA_LOG_VERSION_MAJOR 5
#define LIBRB_ARA_LOG_VERSION_MINOR 6
#define LIBRB_ARA_LOG_VERSION_PATCH 0
#define LIBRB_ARA_LOG_VERSION_STRING "5.6.0"
<<<<<<< HEAD
#define LIBRB_ARA_LOG_VERSION_CONTROL_ID "8d2f305351d92a1150e591964d27d292a93f2be0"
=======
#define LIBRB_ARA_LOG_VERSION_CONTROL_ID "46448bfbf60de7baf18c7c33cad0d240d0b9fcbe"
>>>>>>> b736d092a (MPCGIV-2908 Integrate VRTEB and QNX prebuild files from VRTE 25_04)

namespace apext {
namespace log {

/// Get version information
inline ara::core::extension::VersionInfoView Version() noexcept
{
    return ara::core::extension::VersionInfoView(LIBRB_ARA_LOG_VERSION_MAJOR,
                                                 LIBRB_ARA_LOG_VERSION_MINOR,
                                                 LIBRB_ARA_LOG_VERSION_PATCH,
                                                 LIBRB_ARA_LOG_VERSION_STRING,
                                                 LIBRB_ARA_LOG_VERSION_CONTROL_ID);
}

}  // namespace log
}  // namespace apext

#endif // LIBRB_ARA_LOG_VERSION_H
