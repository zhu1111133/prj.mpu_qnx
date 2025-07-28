//===================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------
// Copyright (c) 2021-2024, by Robert Bosch GmbH and ETAS GmbH.. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===================================================================================
/// @file      VersionInfo_LibrbPhmRecoveryNotification.cpp
/// @brief     VersionInfo to be used internally
/// @copyright Robert Bosch GmbH  2023

#include "VersionInfo_LibrbPhmRecoveryNotification.h"

#ifdef __GNUC__
// locate to .VersionInfo section
#    define RB_VERSIONINFO_SEC __attribute__((section(".VersionInfo"))) __attribute__((used))
#else
// char field will be located to .rodata section
#    define RB_VERSIONINFO_SEC
#endif  //__GNUC__

#ifdef __cplusplus
extern "C"
{
#endif

    // coverity[autosar_cpp14_a1_1_1_violation:FALSE] GNU extension only us in case of if __GNUC__ is defined
    // coverity[autosar_cpp14_a2_10_4_violation:FALSE] VersionInfo only exists once per binary
    // coverity[autosar_cpp14_m3_4_1_violation] block scope definition not possible as code is in C
    static const char* VersionInfo RB_VERSIONINFO_SEC{
        "{\"name\":\"librb-phm-recovery-notification\",\"version\":\"12.3.2\"}"};

    const char* VersionInfo_LibrbPhmRecoveryNotification(void)
    {
        return VersionInfo;
    }

#ifdef __cplusplus
}
#endif
