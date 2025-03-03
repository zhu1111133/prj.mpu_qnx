//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ApplicationLauncherConfig.hpp
/// @brief     Configuration of the application launcher
/// @copyright Robert Bosch GmbH  2018
/// @author    Arnaud Riess

#ifndef _APPLICATIONLAUNCHERCONFIG_HPP_INCLUDED
#define _APPLICATIONLAUNCHERCONFIG_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"
#include <stdint.h>

namespace exm
{
namespace apl
{
/// @brief Max number of Processes supported by the APL component.
static constexpr uint32_t MAX_SUPPORTED_APP = utils::PROCESS_MAX;

/// @brief Max number of dependencies supported for each Process.
static constexpr uint32_t MAX_SUPPORTED_DEPENDENCIES = utils::MAX_PROCESS_DEPENDENCY;

/// @brief Max number of dependencies supported for each Process.
static constexpr uint32_t MAX_SUPPORTED_RESOLVERS = utils::MAX_PROCESS_RESOLVER;

} /* namespace apl */
} /* namespace exm */

#endif
