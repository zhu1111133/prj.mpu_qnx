//=============================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------------------
// (c) 2018-2024 by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================================
//
/// @file VersionInfo_LibrbAralog.cpp
/// @brief Version Information written into the VersionInfo section of the ELF.
//==============================================================================

#include "VersionInfo_LibrbAralog.h"

#define STRINGIFY2( x )   #x
#define STRINGIFY( x )    STRINGIFY2( x )

#ifdef __GNUC__
// locate to .VersionInfo section
#define RB_VERSIONINFO_SEC __attribute__((section(".VersionInfo"))) __attribute__((used))
#else
// char field will be located to .rodata section
#define RB_VERSIONINFO_SEC
#endif  // __GNUC__

#ifdef __cplusplus
extern "C" {
#endif

// Null terminated version info
// coverity[autosar_cpp14_a1_1_1_violation] This is a product level requirement that needed to be fulfilled using the following approach.
// coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
static const char kVersionInfo[] RB_VERSIONINFO_SEC = {
    "{\"name\":\"librb-aralog\",\"version\":\"" STRINGIFY( LOG_SEMANTIC_VERSION ) "\"}"
};

const char* VersionInfo_LibrbAralog(void) {
    return kVersionInfo;
}

#ifdef __cplusplus
}
#endif
