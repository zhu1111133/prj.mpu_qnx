//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file VersionInfo_LibrbAralog.cpp
/// @brief VersionInfo to be used interally
//==============================================================================

#include "ara/log/VersionInfo_LibrbAralog.h"

#ifdef __GNUC__
// locate to .VersionInfo section
#define RB_VERSIONINFO_SEC __attribute__((section(".VersionInfo"))) __attribute__((used))
#else
// char field will be located to .rodata section
#define RB_VERSIONINFO_SEC
#endif  // __GNUC__

#ifdef __cplusplus
extern "C" {
#endif

// Null terminated version info
static const char kVersionInfo[] RB_VERSIONINFO_SEC = {"{\"name\":\"librb-aralog\",\"version\":\"1.0.0\"}"};

const char* VersionInfo_LibrbAralog(void) {
    return kVersionInfo;
}

#ifdef __cplusplus
}
#endif
