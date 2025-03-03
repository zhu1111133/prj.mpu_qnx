//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      VersionInfo_LibrbDmServiceInterfacesVrte.h
/// @brief     VersionInfo Interface to be used interally. This is a private header-file!
/// @copyright Robert Bosch GmbH  2018

#ifndef VersionInfo_LibrbDmServiceInterfacesVrte_H
#define VersionInfo_LibrbDmServiceInterfacesVrte_H

#ifdef __cplusplus
extern "C" {
#endif

/// @brief VersionInfo_LibrbDmServiceInterfacesVrte
/// Get version information and dependencies.
/// @return char *
/// @retval null terminated version information
const char* VersionInfo_LibrbDmServiceInterfacesVrte( void );

#ifdef __cplusplus
}
#endif

#endif
