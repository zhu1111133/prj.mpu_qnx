//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      VersionInfo_RbExmd.cpp
/// @brief     VersionInfo to be used interally
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation

#include "VersionInfo_RbExmd.h"

#ifdef __GNUC__
// locate to .VersionInfo section
#define RB_VERSIONINFO_SEC __attribute__((section(".VersionInfo"))) __attribute__((used))
#else
// char field will be located to .rodata section
#define RB_VERSIONINFO_SEC
#endif //__GNUC__

#ifdef __cplusplus
extern "C"
{
#endif
    // TODO: If this file is indeed generated, the header should be in a
    // subdirectory, such as `em_base/VersionInfo.h`

    const char* VersionInfo_RbExmd(void)
    {
        // Null terminated version info
        // coverity[autosar_cpp14_a1_1_1_violation] There is no alternative to __attribute__((used)).
        static const char VersionInfo[] RB_VERSIONINFO_SEC =
                "{\"name\":\"rb-exmd\",\"version\":\"1.0.0\"}"; // PRQA S 2300 #it is a generated file required for version info

        return VersionInfo;
    }

#ifdef __cplusplus
}
#endif
