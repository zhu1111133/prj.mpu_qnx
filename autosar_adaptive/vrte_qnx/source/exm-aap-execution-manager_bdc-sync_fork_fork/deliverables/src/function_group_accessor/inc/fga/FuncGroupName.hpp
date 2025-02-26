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
/// @file      IFuncGroupUniqueIdTranslator.hpp
/// @brief     Interface between FuncGroupController and Manifest Frontend
/// @author    baetz
//====================================================================================

#ifndef EXM_FGA_FUNCGROUPNAME_HPP_INCLUDED
#define EXM_FGA_FUNCGROUPNAME_HPP_INCLUDED

#include "utils/String.hpp"
#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace fga
{

/// @brief String type for representing a function group name
using FuncGroupName = utils::String<utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME>;
using FuncGroupArPath = utils::String<utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH>;

/// @brief String type for representing a function group state name
using FuncGroupStateName = utils::String<utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME>;
using FuncGroupStateArPath = utils::String<utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH>;

} // namespace fga
} // namespace exm
#endif // EXM_FGA_FUNCGROUPNAME_HPP_INCLUDED
