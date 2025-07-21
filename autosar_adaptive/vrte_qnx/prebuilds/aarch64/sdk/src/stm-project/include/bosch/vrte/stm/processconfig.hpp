//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/processconfig.hpp
/// @brief     Process config of StateManagement
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_PROCESSCONFIG_HPP_INCLUDED
#define BOSCH_VRTE_STM_PROCESSCONFIG_HPP_INCLUDED

#include <chrono>
#include <string>

namespace bosch
{
namespace vrte
{
namespace stm
{

/// @brief Short name of the RootSwComponentPrototype configured for the Executable. This name is configured in the
/// execution manifest of StateManagement process.
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME{"RootSwComponentPrototype_stm"};

/// @brief Short name of the Software Component Prototype for PHM related ports
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* SW_COMPONENT_PROTOTYPE_PHM_SHORT_NAME{"SwComponentPrototype_stm_phm"};

/// @brief Short name of the Software Component Prototype for PHM related ports
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* SW_COMPONENT_PROTOTYPE_DIAG_SHORT_NAME{"SwComponentPrototype_stm_diag"};

/// @brief Short name of the Software Component Prototype for NM related ports
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* SW_COMPONENT_PROTOTYPE_NM_SHORT_NAME{"SW_Component_NM"};

// Disabled due to ecu reset not being implemented with the state machine concept yet. Details in feature #63946.
/// @brief Short name of the Software Component Prototype for EcuResetRequest related ports
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] variable is used, but Coverity does not detect all references
static constexpr const char* SW_COMPONENT_PROTOTYPE_ECURESET_SHORT_NAME{"SwComponentPrototype_stm_ecureset"};

/// @brief Short name of the Executable defined for state management in execution manifest
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* STM_EXECUTABLE_SHORT_NAME{"rb_stm"};

/// @brief Name of port used to access persistency
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] variable is used, but Coverity does not detect all references
static constexpr const char* PER_RPORT_NAME{"stm_db_port"};

/// @brief Name of Key to store the current status of an update session [true|false]
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* PER_KEY_UPDATE_SESSION{"update_session"};

/// @brief Value for update_session Key when update session is active
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* PER_VALUE_UPDATE_SESSION_ACTIVE{"true"};

/// @brief Value for update_session Key when update session is inactive
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* PER_VALUE_UPDATE_SESSION_INACTIVE{"false"};

/// @brief timeout for each retry finding NM service
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const std::chrono::milliseconds RETRY_TIMEOUT{std::chrono::milliseconds(500)};

/// @brief Maximum number of time retry finding NM service
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
constexpr const uint8_t MAX_RETRY{2U};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_PROCESSCONFIG_HPP_INCLUDED
