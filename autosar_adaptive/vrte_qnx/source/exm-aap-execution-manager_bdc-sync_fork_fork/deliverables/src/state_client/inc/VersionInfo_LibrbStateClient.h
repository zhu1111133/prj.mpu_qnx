//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      VersionInfo_LibrbStateClient.h
/// @brief     VersionInfo Interface to be used interally. This is a private header-file!
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation

#ifndef VersionInfo_LibrbStateClient_H
#define VersionInfo_LibrbStateClient_H

#ifdef __cplusplus
extern "C"
{
#endif

    /// @brief VersionInfo_Librb_StateClient
    /// Get version information and dependencies.
    /// @return char *
    /// @retval null terminated version information
    const char* VersionInfo_Librb_StateClient(void);

#ifdef __cplusplus
}
#endif

#endif
