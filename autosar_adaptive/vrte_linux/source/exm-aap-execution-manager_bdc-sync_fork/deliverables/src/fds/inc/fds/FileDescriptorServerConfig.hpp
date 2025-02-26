//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FileDescriptorServerConfig.hpp
/// @brief     Configuration header of the FDS.
/// @copyright Robert Bosch GmbH  2018
/// @author    Arnaud Riess

#ifndef _FILEDESCRIPTORSERVERCONFIG_HPP_INCLUDED
#define _FILEDESCRIPTORSERVERCONFIG_HPP_INCLUDED

#include <stdint.h>
#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace fds
{

    static constexpr uint32_t ENV_VAR_NAME_MAX_SIZE = 30U;                          ///< Maximum size of environment variable name
    static constexpr uint32_t ENV_VAR_MAX_SIZE = ENV_VAR_NAME_MAX_SIZE + 19U + 5U;  ///< Maximum size of environment variable
    static constexpr uint32_t MAX_ENV_VAR = 4U;                                     ///< Maximum number of environment variables
    static constexpr uint32_t MAX_PROCESSES = utils::PROCESS_MAX;                   ///< Maximum number of processes

    /// Maximum number of processes
    static constexpr uint32_t MAX_CLOSE_ACTION_PER_PROCESS = MAX_PROCESSES  // one fd per Process for reporting
                                                             + 2U           // 2 fds for SM
                                                             + 2U           // 2 fds for PHM
                                                             + 2U;          // 2 fds for ECUCFG

} /* namespace fds */
} /* namespace exm */


#endif