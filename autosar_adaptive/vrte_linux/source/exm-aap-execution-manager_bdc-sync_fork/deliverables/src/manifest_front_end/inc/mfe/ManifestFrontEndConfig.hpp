//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ManifestFrontEndConfig.hpp
/// @brief     Execution Manager configuration
/// @copyright Robert Bosch GmbH  2018
/// @author    Arnaud Riess

#ifndef _MANIFESTFRONTENDCONFIG_HPP_INCLUDED
#define _MANIFESTFRONTENDCONFIG_HPP_INCLUDED

#include <stdint.h>
#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace mfe
{

    static constexpr uint32_t   INSTANCE_NAME_SIZE = 128U;                                                  ///< Size of instance name
    static constexpr uint32_t   MAX_INSTANCES = utils::PROCESS_MAX;                                         ///< Maximum instances in a system
    static constexpr uint8_t    DEPENDENCY_MAX = utils::MAX_PROCESS_DEPENDENCY;                             ///< Maximum number of dependencies allowed for an instance
    static constexpr uint8_t    RESOLVER_MAX = utils::MAX_PROCESS_RESOLVER;                                 ///< Maximum number of resolvers allowed for an instance
    static constexpr int32_t    SCHED_DEFAULT_PRIO = 10;                                                    ///< Default schedulig priority  in the system
    static constexpr uint32_t   FUNC_GROUP_NAME_SIZE = utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME;             ///< Maximum size of a Function Group name.
    static constexpr uint32_t   FUNC_GROUP_STATE_NAME_SIZE = utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME;       ///< Maximum size of a Function Group State name.
    static constexpr uint32_t   MAX_STATES_PER_FG = utils::MAX_FUNC_GROUP_STATE_PER_FG;                     ///< Number of configurable states per Function Group.
    static constexpr uint32_t   MAX_APPLICATIONS_PER_FG_STATE = utils::MAX_PROCESS_PER_FUNC_GROUP_STATE;    ///< Number of configurable application instances per Function Group State.
    static constexpr uint32_t   MAX_FG_STATES_PER_APPLICATION= utils::MAX_FUNC_GROUP_STATE_PER_PROCESS;     ///< Number of configurable Function Group States per application instance.
}
}
#endif
