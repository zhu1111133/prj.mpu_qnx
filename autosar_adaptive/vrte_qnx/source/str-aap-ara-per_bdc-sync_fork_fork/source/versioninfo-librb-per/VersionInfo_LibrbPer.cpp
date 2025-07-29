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

    const char*
    VersionInfo_LibrbPer(void)
    {
        CHRONO_MEASUREMENT;
        // Null terminated version info
        // coverity[autosar_cpp14_a1_1_1_violation] there is no alternative using __attribute__
        static const char VersionInfo[] RB_VERSIONINFO_SEC { "{\"name\":\"librb-Per\",\"version\":\"1.0.0\"}" };
        return VersionInfo;
    }

#ifdef __cplusplus
}
#endif
