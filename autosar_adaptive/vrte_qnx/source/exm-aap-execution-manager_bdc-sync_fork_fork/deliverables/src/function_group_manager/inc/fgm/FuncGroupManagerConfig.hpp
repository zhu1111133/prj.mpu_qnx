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

/// @file      FuncGroupManagerConfig.hpp
/// @brief     Function Group Container Header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#ifndef _FUNCGROUPMANAGERCONFIG_HPP_INCLUDED
#define _FUNCGROUPMANAGERCONFIG_HPP_INCLUDED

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
/*  Twice the maximum number of processes is required 
    because process stop instruction and start instruction are set when restarting.*/
static constexpr uint32_t noOfSupportedApplicationInstances = utils::PROCESS_MAX*2U;

} // namespace config
} // namespace fgm
} // namespace exm

#endif
