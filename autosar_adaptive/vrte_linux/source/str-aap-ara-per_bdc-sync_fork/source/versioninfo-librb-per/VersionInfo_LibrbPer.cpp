/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

/// @file      VersionInfo_LibrbPer.cpp
/// @brief     VersionInfo to be used interally

#include "VersionInfo_LibrbPer.h"

#include "utils/chrono_measurement.h"

#ifdef __GNUC__
    // locate to .VersionInfo section
    #define RB_VERSIONINFO_SEC __attribute__((section(".VersionInfo")))
#else
    // char field will be located to .rodata section
    #define RB_VERSIONINFO_SEC
#endif  //__GNUC__

#ifdef __cplusplus
extern "C"
{
#endif

    // Null terminated version info
    const char VersionInfo[] RB_VERSIONINFO_SEC = { "{\"name\":\"librb-Per\",\"version\":\"1.0.0\"}" };

    const char*
    VersionInfo_LibrbPer(void)
    {
        CHRONO_MEASUREMENT;
        return VersionInfo;
    }

#ifdef __cplusplus
}
#endif
