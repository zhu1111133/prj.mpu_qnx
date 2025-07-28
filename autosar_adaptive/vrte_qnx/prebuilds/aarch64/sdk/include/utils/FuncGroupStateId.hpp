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

/// @file      FuncGroupStateId.hpp
/// @brief     Type Definition: FuncGroupStateId
/// @author    Christopher Schwager

#ifndef UTILS_IFUNCGROUPSTATEID_HPP_INCLUDED
#define UTILS_IFUNCGROUPSTATEID_HPP_INCLUDED

#include <cstdint>

namespace exm
{

/// @brief    Representation of a Function Group State as Identifier
enum class FuncGroupStateId : int16_t
{
    INTRANSITION = -4,  ///< @brief In Transition
    CANCELED = -3,      ///< @brief Current state transition was canceled due to a net SetState call
    ERROR = -2,         ///< @brief Error State
    INVALID = -1,       ///< @brief Invalid Function Group State Id
    OFF = 0,            ///< @brief Off State
    FIRST_VALID_ID = 1, ///< @brief Alias for the first ID that is not OFF and valid.

};

namespace func_group_state_id
{
/// @brief Returns the Function Group State ID by index
/// @param index   Index of the Function Group State
/// @return FuncGroupId
inline FuncGroupStateId FromIndex(uint32_t index)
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
            FuncGroupStateId>(index + static_cast<uint32_t>(FuncGroupStateId::FIRST_VALID_ID));
}
} // namespace func_group_state_id

} /* namespace exm */

#endif
