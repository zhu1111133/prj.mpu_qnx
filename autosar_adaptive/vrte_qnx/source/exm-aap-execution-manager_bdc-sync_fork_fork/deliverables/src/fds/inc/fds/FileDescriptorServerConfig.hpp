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

/// @file      FileDescriptorServerConfig.hpp
/// @brief     Configuration header of the FDS.
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#ifndef _FILEDESCRIPTORSERVERCONFIG_HPP_INCLUDED
#define _FILEDESCRIPTORSERVERCONFIG_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace fds
{

static constexpr uint32_t ENV_VAR_NAME_MAX_SIZE = 30U;                         ///< Maximum size of environment variable name
static constexpr uint32_t ENV_VAR_MAX_SIZE = ENV_VAR_NAME_MAX_SIZE + 19U + 5U; ///< Maximum size of environment variable
static constexpr uint32_t MAX_ENV_VAR = 4U;                                    ///< Maximum number of environment variables
static constexpr uint32_t MAX_PROCESSES = utils::PROCESS_MAX;                  ///< Maximum number of processes

/// Maximum number of processes
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
static constexpr uint32_t MAX_CLOSE_ACTION_PER_PROCESS = MAX_PROCESSES // one fd per Process for reporting
                                                         + 2U          // 2 fds for SM
                                                         + 2U          // 2 fds for PHM
                                                         + 2U;         // 2 fds for ECUCFG

} /* namespace fds */
} /* namespace exm */

#endif