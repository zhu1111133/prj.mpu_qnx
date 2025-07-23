//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      VersionInfo_LibrbDmVrteDmConfig.h
/// @brief     VersionInfo Interface to be used internally. This is a private header-file!
/// @copyright Robert Bosch GmbH  2022

#ifndef VersionInfo_LibrbDmVrteDmConfig_H
#define VersionInfo_LibrbDmVrteDmConfig_H

#ifdef __cplusplus
extern "C" {
#endif

/// @brief VersionInfo_LibrbDmDcmVrte
/// Get version information and dependencies.
/// @return char *
/// @retval null terminated version information
const char* VersionInfo_LibrbDmVrteDmConfig( void );

#ifdef __cplusplus
}
#endif

#endif
