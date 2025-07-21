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

#ifndef LIBRB_ARA_TSYNC_VERSION_H
#define LIBRB_ARA_TSYNC_VERSION_H

#include "ara/core/extension/version_info.h"

#define LIBRB_ARA_TSYNC_VERSION_MAJOR 6
#define LIBRB_ARA_TSYNC_VERSION_MINOR 2
#define LIBRB_ARA_TSYNC_VERSION_PATCH 4
#define LIBRB_ARA_TSYNC_VERSION_STRING "6.2.4"
<<<<<<< HEAD
#define LIBRB_ARA_TSYNC_VERSION_CONTROL_ID "fbd4a090ab2405523ce9a1d25820929b71b01c93"
=======
#define LIBRB_ARA_TSYNC_VERSION_CONTROL_ID "d94761c8381e947cfb5bcea1df1d1de13ab61e0d"
>>>>>>> b736d092a (MPCGIV-2908 Integrate VRTEB and QNX prebuild files from VRTE 25_04)

namespace apext {
namespace tsync {

/// Get version information
inline ara::core::extension::VersionInfoView Version() noexcept
{
    return ara::core::extension::VersionInfoView(LIBRB_ARA_TSYNC_VERSION_MAJOR,
                                                 LIBRB_ARA_TSYNC_VERSION_MINOR,
                                                 LIBRB_ARA_TSYNC_VERSION_PATCH,
                                                 LIBRB_ARA_TSYNC_VERSION_STRING,
                                                 LIBRB_ARA_TSYNC_VERSION_CONTROL_ID);
}

}  // namespace tsync
}  // namespace apext

#endif // LIBRB_ARA_TSYNC_VERSION_H
