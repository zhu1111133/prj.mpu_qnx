//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ResourceGroupDynId.hpp
/// @brief     Type Definition: ResourceGroupDynId
/// @copyright Robert Bosch GmbH  2018
/// @author    Jyothi Kuntegowda

#ifndef UTILS_RESOURCEGROUPDYNID_HPP_INCLUDED
#define UTILS_RESOURCEGROUPDYNID_HPP_INCLUDED

namespace exm
{

/// @brief    Representation of a Resource Group as Dynamic Identifier
enum class ResourceGroupDynId : int16_t
{
    INVALID = -1,  ///< @brief Invalid Resource Group Dyn ID.
    MACHINE_RESOURCEGROUP_DYN_ID = 0 ///< @brief First usable Resource Group Dyn ID.
};

} /* namespace exm */

#endif
