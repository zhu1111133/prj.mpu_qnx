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

/// @file      ResourceGroupDynId.hpp
/// @brief     Type Definition: ResourceGroupDynId
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Jyothi Kuntegowda

#ifndef UTILS_RESOURCEGROUPDYNID_HPP_INCLUDED
#define UTILS_RESOURCEGROUPDYNID_HPP_INCLUDED

namespace exm
{

/// @brief    Representation of a Resource Group as Dynamic Identifier
enum class ResourceGroupDynId : int16_t
{
    INVALID = -1,                    ///< @brief Invalid Resource Group Dyn ID.
    MACHINE_RESOURCEGROUP_DYN_ID = 0 ///< @brief First usable Resource Group Dyn ID.
};

} /* namespace exm */

#endif
