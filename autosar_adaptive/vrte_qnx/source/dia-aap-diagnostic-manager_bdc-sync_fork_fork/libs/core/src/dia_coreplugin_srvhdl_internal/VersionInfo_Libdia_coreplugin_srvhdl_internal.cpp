//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      VersionInfo_Libdia_coreplugin_srvhdl_internal.cpp
/// @brief     VersionInfo to be used internally
/// @copyright Robert Bosch GmbH  2019

// depending on location of Header-File the include path needs to be adapted manually
#include "VersionInfo_Libdia_coreplugin_srvhdl_internal.h"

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
   "{\"name\":\"libdia_coreplugin_srvhdl_internal\",\"version\":\"1.0.0\"}"
};


const char* VersionInfo_Libdia_coreplugin_srvhdl_internal( void )
{
   return VersionInfo;
}

#ifdef __cplusplus
}
#endif
