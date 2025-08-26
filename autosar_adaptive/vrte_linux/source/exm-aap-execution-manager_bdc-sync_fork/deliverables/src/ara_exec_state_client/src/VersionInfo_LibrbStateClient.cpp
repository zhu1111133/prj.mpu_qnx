//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      VersionInfo_LibrbStateClient.cpp
/// @brief     VersionInfo to be used interally
/// @copyright Robert Bosch GmbH  2018

#include "ara_exec_state_client/VersionInfo_LibrbStateClient.h"

#ifndef EXM_AR_VERSION_R2011
#define EXM_AR_VERSION_R2011 0
#endif

#ifndef EXM_AR_VERSION_R1911
#define EXM_AR_VERSION_R1911 0
#endif

#ifndef EXM_AR_VERSION_R2111
#define EXM_AR_VERSION_R2111 0
#endif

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

#if(EXM_AR_VERSION_R1911)
// Null terminated version info
static const char VersionInfo[] RB_VERSIONINFO_SEC = "{\"name\":\"librb-ara-exec-state-client-r1911\",\"version\":\"1.0.0\"}";

#elif(EXM_AR_VERSION_R2011)
// Null terminated version info
static const char VersionInfo[] RB_VERSIONINFO_SEC = "{\"name\":\"librb-ara-exec-state-client-r2011\",\"version\":\"1.0.0\"}";

#elif(EXM_AR_VERSION_R2111)
// Null terminated version info
static const char VersionInfo[] RB_VERSIONINFO_SEC = "{\"name\":\"librb-ara-exec-state-client-r2111\",\"version\":\"1.0.0\"}";
#endif

const char* VersionInfo_LibrbStateClient(void)
{
    return VersionInfo; 
}

#ifdef __cplusplus
}
#endif
