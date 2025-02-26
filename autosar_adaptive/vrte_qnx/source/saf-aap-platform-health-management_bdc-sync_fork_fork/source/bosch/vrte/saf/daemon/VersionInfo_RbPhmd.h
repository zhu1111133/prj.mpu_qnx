//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      VersionInfo_RbPhmd.h
/// @brief     VersionInfo Interface to be used interally. This is a private header-file!
/// @copyright Robert Bosch GmbH  2018

#ifndef VersionInfo_RbPhmd_H
#define VersionInfo_RbPhmd_H

#ifdef __cplusplus
extern "C"
{
#endif

    /// @brief VersionInfo_RbPhmd
    /// Get version information and dependencies.
    /// @return char *
    /// @retval null terminated version information
    const char* VersionInfo_RbPhmd(void);

#ifdef __cplusplus
}
#endif

#endif
