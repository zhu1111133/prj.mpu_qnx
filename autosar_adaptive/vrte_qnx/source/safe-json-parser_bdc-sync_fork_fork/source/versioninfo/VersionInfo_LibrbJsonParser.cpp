//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      VersionInfo_LibrbJsonParser.cpp
/// @brief     VersionInfo to be used interally
/// @copyright Robert Bosch GmbH  2020

#include "VersionInfo_LibrbJsonParser.h"

#ifdef __GNUC__
// locate to .VersionInfo section
#define RB_VERSIONINFO_SEC __attribute__((section(".VersionInfo")))
#else
// char field will be located to .rodata section
#define RB_VERSIONINFO_SEC
#endif //__GNUC__

#ifdef __cplusplus
extern "C"
{
#endif

    const char* VersionInfo_LibrbJsonParser(void) 
    {
        // Null terminated version info
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__
        static const char VersionInfo[] RB_VERSIONINFO_SEC { "{\"name\":\"librb-json-parser\",\"version\":\"1.0.0\"}" };

        return VersionInfo;
    }

#ifdef __cplusplus
}
#endif
