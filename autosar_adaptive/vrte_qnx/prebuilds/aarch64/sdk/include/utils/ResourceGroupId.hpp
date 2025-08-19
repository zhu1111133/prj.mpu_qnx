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

/// @file      ResourceGroupId.hpp
/// @brief     Type Definition: ResourceGroupId
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Jyothi Kuntegowda

#ifndef UTILS_RESOURCEGROUPID_HPP_INCLUDED
#define UTILS_RESOURCEGROUPID_HPP_INCLUDED

#include <cstdint>
#include "utils/String.hpp"
#include "utils/PrimaryConfig.hpp"

namespace exm
{

/// @brief    Representation of a Resource Group as Identifier
/// @details  Max number of resource groups must minor of the 32767.
enum class ResourceGroupId : int16_t
{
    INVALID = -1,                ///< @brief Invalid Resource Group ID.
    MACHINE_RESOURCEGROUP_ID = 0 ///< @brief First usable Resource Group ID.
};

static_assert(::exm::utils::MAX_RESOURCE_GROUP <= 32767U, "Max no. of resource groups must fit into a sint16 integer");

namespace resource_group_id
{

/// @brief Returns the Resource Group ID by index
/// @param index   Index of the Resource Group
/// @return ResourceGroupId
inline ResourceGroupId FromIndex(int16_t index)
{
    return static_cast< // PRQA S 3013 #  The enum is used as a type safe integer. We evaluated
                        // different options, such as storing the integer in a class. However we
                        // would need the class to be fully constexpr compatible, as we need the
                        // associated constants such as INVALID and co. to be compile time
                        // evaluated, as otherwise we have a race between the global constructors at
                        // runtime. However making the class fully constexpr compatible makes gcc
                        // consider the class to be an aggregate type. There however is an arcane
                        // flag in gcc called -Waggregate-return which was meant to forbid returning
                        // structs from functions in legacy C. gcc however marks modern C++
                        // aggregates the exact same way and thus if you have that flag set, it
                        // accidentally fires. Therefore the best solution for now is to simply keep
                        // the enum.
            ResourceGroupId>(index + static_cast<int16_t>(ResourceGroupId::MACHINE_RESOURCEGROUP_ID));
}
} // namespace resource_group_id

} /* namespace exm */

#endif
