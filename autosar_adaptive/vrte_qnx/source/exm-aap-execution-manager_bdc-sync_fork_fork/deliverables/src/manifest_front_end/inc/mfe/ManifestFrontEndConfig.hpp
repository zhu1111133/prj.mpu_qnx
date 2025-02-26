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
/// @file      ManifestFrontEndConfig.hpp
/// @brief     Execution Manager configuration
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#ifndef _MANIFESTFRONTENDCONFIG_HPP_INCLUDED
#define _MANIFESTFRONTENDCONFIG_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace mfe
{

// coverity[autosar_cpp14_m3_4_1_violation] Because of the global Config values used throughout the project
static constexpr uint32_t INSTANCE_NAME_SIZE = 128U;                              ///< Size of instance name
static constexpr uint32_t MAX_INSTANCES = utils::PROCESS_MAX;                     ///< Maximum instances in a system
static constexpr uint32_t MAX_STATES_PER_FG = utils::MAX_FUNC_GROUP_STATE_PER_FG; ///< Number of configurable states per Function Group.
static constexpr uint32_t MAX_APPLICATIONS_PER_FG_STATE =
        utils::MAX_PROCESS_PER_FUNC_GROUP_STATE; ///< Number of configurable application instances per Function Group State.
} // namespace mfe
} // namespace exm
#endif
