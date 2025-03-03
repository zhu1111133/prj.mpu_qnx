//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      IFuncGroupUniqueIdTranslator.hpp
/// @brief     Interface between FuncGroupController and Manifest Frontend
/// @author    baetz
//=============================================================================

#ifndef EXM_FGA_FUNCGROUPNAME_HPP_INCLUDED
#define EXM_FGA_FUNCGROUPNAME_HPP_INCLUDED

#include "utils/String.hpp"
#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace fga
{

    /// @brief String type for representing a function group name
    typedef utils::String<utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME> FuncGroupName;

    /// @brief String type for representing a function group state name
    typedef utils::String<utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME> FuncGroupStateName;

} // namespace fga
} // namespace exm
#endif // EXM_FGA_FUNCGROUPNAME_HPP_INCLUDED
