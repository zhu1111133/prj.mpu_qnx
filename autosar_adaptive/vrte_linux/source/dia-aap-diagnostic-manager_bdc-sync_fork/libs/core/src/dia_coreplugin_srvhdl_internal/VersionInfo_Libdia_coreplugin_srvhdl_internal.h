//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      VersionInfo_Libdia_coreplugin_srvhdl_internal.h
/// @brief     VersionInfo Interface to be used internally. This is a private header-file!
/// @copyright Robert Bosch GmbH  2019

#ifndef VersionInfo_Libdia_coreplugin_srvhdl_internal_H
#define VersionInfo_Libdia_coreplugin_srvhdl_internal_H

#ifdef __cplusplus
extern "C" {
#endif

/// @brief VersionInfo_Libdia_coreplugin_srvhdl_internal
/// Get version information and dependencies.
/// @return char *
/// @retval null terminated version information
const char* VersionInfo_Libdia_coreplugin_srvhdl_internal( void );

#ifdef __cplusplus
}
#endif

#endif
