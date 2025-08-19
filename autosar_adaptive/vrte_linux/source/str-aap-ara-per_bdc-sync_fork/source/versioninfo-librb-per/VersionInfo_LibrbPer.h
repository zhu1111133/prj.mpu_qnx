/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

/// @file      VersionInfo_LibrbPer.h
/// @brief     VersionInfo Interface to be used interally. This is a private header-file!

#ifndef VERSIONINFO_LIBRB_PER_VERSIONINFO_LIBRBPER_H
#define VERSIONINFO_LIBRB_PER_VERSIONINFO_LIBRBPER_H

#ifdef __cplusplus
extern "C"
{
#endif

    /// @brief VersionInfo_LibrbPer
    /// Get version information and dependencies.
    /// @return char *
    /// @retval null terminated version information
    const char*
    VersionInfo_LibrbPer(void);

#ifdef __cplusplus
}
#endif

#endif  // VERSIONINFO_LIBRB_PER_VERSIONINFO_LIBRBPER_H
