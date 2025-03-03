//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      VersionInfo_RbDm.cpp
/// @brief     VersionInfo to be used internally
/// @copyright Robert Bosch GmbH  2019

// depending on location of Header-File the include path needs to be adapted manually
#include "VersionInfo_RbDm.h"

#define STRINGIFY2( x )   #x
#define STRINGIFY( x )    STRINGIFY2( x )

#ifdef __GNUC__
// locate to .VersionInfo section
    #define RB_VERSIONINFO_SEC   __attribute__( ( section( ".VersionInfo" ) ) ) __attribute__( ( used ) )
#else
// char field will be located to .rodata section
    #define RB_VERSIONINFO_SEC
#endif //__GNUC__


#ifdef __cplusplus
extern "C" {
#endif

// Null terminated version info
static const char VersionInfo[] RB_VERSIONINFO_SEC = {
   "{\"name\":\"rb-dm\",\"version\":\"" STRINGIFY( RB_DIAGNOSTIC_MANAGER_SEMANTIC_VERSION ) "\"}"
};


const char* VersionInfo_RbDm( void )
{
   return VersionInfo;
}

#ifdef __cplusplus
}
#endif
