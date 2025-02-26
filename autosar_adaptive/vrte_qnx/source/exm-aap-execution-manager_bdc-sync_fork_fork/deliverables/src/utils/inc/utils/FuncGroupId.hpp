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

/// @file      FuncGroupId.hpp
/// @brief     Type Definition: FuncGroupId
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#ifndef UTILS_IFUNCGROUPID_HPP_INCLUDED
#define UTILS_IFUNCGROUPID_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"
#include "utils/vector.hpp"

#include <cstdint>

namespace exm
{

/// @brief    Representation of a Function Group as Identifier
enum class FuncGroupId : int16_t
{
    INVALID = -1,  ///< @brief Invalid Function Group ID.
    FIRST_VALID_ID ///< @brief First usable Function Group ID.
};

using FuncGroupIds = utils::vector<FuncGroupId, utils::MAX_FUNC_GROUP>;

namespace func_group_id
{

/// @brief Returns the Function Group ID by index
/// @param index   Index of the Function Group
/// @return FuncGroupId
inline FuncGroupId FromIndex(uint32_t index)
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
            FuncGroupId>(index + static_cast<uint32_t>(FuncGroupId::FIRST_VALID_ID));
}
} // namespace func_group_id

} /* namespace exm */

#endif
