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

/// @file      ApplicationLauncherConfig.hpp
/// @brief     Configuration of the application launcher
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#ifndef _APPLICATIONLAUNCHERCONFIG_HPP_INCLUDED
#define _APPLICATIONLAUNCHERCONFIG_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace apl
{
/// @brief Max number of Processes supported by the APL component.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
static constexpr uint32_t MAX_SUPPORTED_APP = utils::PROCESS_MAX;

/// @brief Max number of dependencies supported for each Process.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
static constexpr uint32_t MAX_SUPPORTED_DEPENDENCIES = utils::MAX_PROCESS_DEPENDENCY;

/// @brief Max number of dependencies supported for each Process.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
static constexpr uint32_t MAX_SUPPORTED_RESOLVERS = utils::MAX_PROCESS_RESOLVER;

} /* namespace apl */
} /* namespace exm */

#endif
