//===================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------
/// \copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===================================================================================
/// @file      version_ara-phm-recovery-notification.h
/// @brief     Version information for ara-phm-recovery-notification binary

#ifndef ARA_PHM_RECOVERY_NOTIFICATION_VERSION_H
#define ARA_PHM_RECOVERY_NOTIFICATION_VERSION_H

#include "ara/core/extension/version_info.h"

namespace apext
{
namespace phm
{

// coverity[autosar_cpp14_m3_4_1_violation] Header structure is defined centrally in ADR_BINARY_VERSIONING
static constexpr int ARA_PHM_RECOVERY_NOTIFICATION_VERSION_MAJOR = 14;
// coverity[autosar_cpp14_m3_4_1_violation] Header structure is defined centrally in ADR_BINARY_VERSIONING
static constexpr int ARA_PHM_RECOVERY_NOTIFICATION_VERSION_MINOR = 4;
// coverity[autosar_cpp14_m3_4_1_violation] Header structure is defined centrally in ADR_BINARY_VERSIONING
static constexpr int ARA_PHM_RECOVERY_NOTIFICATION_VERSION_PATCH = 0;
// coverity[autosar_cpp14_m3_4_1_violation] Header structure is defined centrally in ADR_BINARY_VERSIONING
static constexpr char ARA_PHM_RECOVERY_NOTIFICATION_VERSION_STRING[] = "ara-phm-recovery-notification_version14.4.0";
// coverity[autosar_cpp14_m3_4_1_violation] Header structure is defined centrally in ADR_BINARY_VERSIONING
<<<<<<< HEAD
static constexpr char ARA_PHM_RECOVERY_NOTIFICATION_VERSION_CONTROL_ID[] = "930433c5217e59c1fac9c477947441cba4427b17";
=======
static constexpr char ARA_PHM_RECOVERY_NOTIFICATION_VERSION_CONTROL_ID[] = "b5d382e3b61113e363a3742d3cb596cacd3388d0";
>>>>>>> b736d092a (MPCGIV-2908 Integrate VRTEB and QNX prebuild files from VRTE 25_04)

/// @brief Access version information of ara-phm-recovery-notification
/// @return VersionInfoView
ara::core::extension::VersionInfoView version_ara_phm_recovery_notification() noexcept;

}  // namespace phm
}  // namespace apext

#endif
