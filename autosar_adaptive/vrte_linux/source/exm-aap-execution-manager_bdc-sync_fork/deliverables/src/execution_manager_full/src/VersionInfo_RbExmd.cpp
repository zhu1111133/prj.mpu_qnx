//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      VersionInfo_RbExmd.cpp
/// @brief     VersionInfo to be used interally
/// @copyright Robert Bosch GmbH  2018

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

// Null terminated version info
static const char VersionInfo[] RB_VERSIONINFO_SEC = "{\"name\":\"rb-exmd\",\"version\":\"1.0.0\"}";  //PRQA S 2300 #it is a generated file required for version info 


const char* VersionInfo_RbExmd(void)
{
    return VersionInfo; 
}

#ifdef __cplusplus
}
#endif
