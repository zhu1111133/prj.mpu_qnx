//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FuncGroupManagerConfig.hpp
/// @brief     Function Group Container Header
/// @copyright Robert Bosch GmbH  2018
/// @author    Christopher Schwager

#ifndef _FUNCGROUPMANAGERCONFIG_HPP_INCLUDED
#define _FUNCGROUPMANAGERCONFIG_HPP_INCLUDED

#include <stdint.h>
#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace fgm
{
namespace config
{

    /// @brief Total number of supported function groups
    static constexpr uint32_t noOfSupportedFunctionGroups = utils::MAX_FUNC_GROUP;

    /// @brief Total number of supported application instances
    static constexpr uint32_t noOfSupportedApplicationInstances = utils::PROCESS_MAX;

} // namespace config
} // namespace fgm
} // namespace exm

#endif
