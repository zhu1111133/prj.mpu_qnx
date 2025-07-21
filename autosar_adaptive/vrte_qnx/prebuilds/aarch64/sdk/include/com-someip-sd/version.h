//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

/**
 * \file
 */

#ifndef LIBSOMEIP_SD__VERSION_H_
#define LIBSOMEIP_SD__VERSION_H_

// clang-format off
#define COM_SOMEIP_SD_VERSION_MAJOR 12
#define COM_SOMEIP_SD_VERSION_MINOR 2
<<<<<<< HEAD
<<<<<<< HEAD
#define COM_SOMEIP_SD_VERSION_PATCH 3
#define COM_SOMEIP_SD_VERSION_STRING "12.2.3"
#define COM_SOMEIP_SD_VERSION_CONTROL_ID "d3ca9675ceeeeb22c67e6def27db6ef6795b861c"
=======
#define COM_SOMEIP_SD_VERSION_PATCH 2
#define COM_SOMEIP_SD_VERSION_STRING "12.2.2"
#define COM_SOMEIP_SD_VERSION_CONTROL_ID "6ebd210d23b533dbaabc1f3b651ffbb7f3668d18"
>>>>>>> b736d092a (MPCGIV-2908 Integrate VRTEB and QNX prebuild files from VRTE 25_04)
=======
#define COM_SOMEIP_SD_VERSION_PATCH 3
#define COM_SOMEIP_SD_VERSION_STRING "12.2.3"
#define COM_SOMEIP_SD_VERSION_CONTROL_ID "b36ece02ae47823bc0cef0c20ced99e34d85cde6"
>>>>>>> 8ea022cf3 (MPCGIV-2908 integrate vrte 20.1.0 from etas)
// clang-format on

#include <ara/core/extension/version_info.h>

namespace apext
{
namespace com
{
namespace someip_sd
{

ara::core::extension::VersionInfoView Version() noexcept
{
    return ara::core::extension::VersionInfoView(COM_SOMEIP_SD_VERSION_MAJOR,
                                                 COM_SOMEIP_SD_VERSION_MINOR,
                                                 COM_SOMEIP_SD_VERSION_PATCH,
                                                 COM_SOMEIP_SD_VERSION_STRING,
                                                 COM_SOMEIP_SD_VERSION_CONTROL_ID);
}

} // namespace someip_sd
} // namespace com
} // namespace apext

#endif // LIBSOMEIP_SD__VERSION_H_
