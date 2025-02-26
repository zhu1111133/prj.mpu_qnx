//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
/// @file      VersionInfo_LibrbPhmRecoveryNotification.h
/// @brief     VersionInfo Interface to be used interally. This is a private header-file!
/// @copyright Robert Bosch GmbH  2021

#ifndef VersionInfo_LibrbPhmRecoveryNotification_H
#define VersionInfo_LibrbPhmRecoveryNotification_H

#ifdef __cplusplus
extern "C"
{
#endif

    /// @brief VersionInfo_LibrbPhmRecoveryNotification
    /// Get version information and dependencies.
    /// @return char *
    /// @retval null terminated version information
    const char* VersionInfo_LibrbPhmRecoveryNotification(void);

#ifdef __cplusplus
}
#endif

#endif
