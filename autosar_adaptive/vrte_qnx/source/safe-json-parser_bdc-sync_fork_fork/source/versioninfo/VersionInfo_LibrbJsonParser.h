//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      VersionInfo_LibrbJsonParser.h
/// @brief     VersionInfo Interface to be used interally. This is a private header-file!
/// @copyright Robert Bosch GmbH  2020

#ifndef VersionInfo_LibrbJsonParser_H
#define VersionInfo_LibrbJsonParser_H

#include <json/_export.h>

#ifdef __cplusplus
extern "C"
{
#endif

    /// @brief VersionInfo_LibrbPer
    /// Get version information and dependencies.
    /// @return char *
    /// @retval null terminated version information
    VRTE_JSON_EXPORT const char* VersionInfo_LibrbJsonParser(void);

#ifdef __cplusplus
}
#endif

#endif
