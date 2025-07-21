//===================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------
/// \copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===================================================================================
/// @file      version_com-communication-manager.hpp
/// @brief     Version information for com-communication-manager library

#ifndef COM_COMMUNICATION_MANAGER_VERSION_H
#define COM_COMMUNICATION_MANAGER_VERSION_H

#include "ara/core/extension/version_info.h"

namespace apext
{
namespace com
{

// coverity[autosar_cpp14_m3_4_1_violation] Header structure is defined centrally in ADR_BINARY_VERSIONING
static constexpr int ARA_COM_VERSION_MAJOR = 12;
// coverity[autosar_cpp14_m3_4_1_violation] Header structure is defined centrally in ADR_BINARY_VERSIONING
static constexpr int ARA_COM_VERSION_MINOR = 12;
// coverity[autosar_cpp14_m3_4_1_violation] Header structure is defined centrally in ADR_BINARY_VERSIONING
static constexpr int ARA_COM_VERSION_PATCH = 0;
// coverity[autosar_cpp14_m3_4_1_violation] Header structure is defined centrally in ADR_BINARY_VERSIONING
static constexpr char ARA_COM_VERSION_STRING[]
    = "ara-com-communication-manager_version12.12.0";
// coverity[autosar_cpp14_m3_4_1_violation] Header structure is defined centrally in ADR_BINARY_VERSIONING
<<<<<<< HEAD
static constexpr char ARA_COM_VERSION_CONTROL_ID[] = "42d9a289fe5f909277b7974587c7e27cbdb68726";
=======
static constexpr char ARA_COM_VERSION_CONTROL_ID[] = "088ea99612fe97fc06e8a63e89cae19a806b75f0";
>>>>>>> b736d092a (MPCGIV-2908 Integrate VRTEB and QNX prebuild files from VRTE 25_04)
 
/// @brief Access version information of ara-com
/// @return VersionInfoView
ara::core::extension::VersionInfoView version_ara_com() noexcept;

} // namespace com
} // namespace apext

#endif
