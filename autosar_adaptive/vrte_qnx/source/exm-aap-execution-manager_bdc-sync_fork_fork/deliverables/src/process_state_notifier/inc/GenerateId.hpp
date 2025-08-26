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
//
/// @file      GenerateId.hpp
/// @brief     Function to generate an id based on a pair of numbers
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Iulian Roman
//====================================================================================
#ifndef _GENERATORID_HPP_INCLUDED
#define _GENERATORID_HPP_INCLUDED

#include <cstdint>
#include "log/Log.hpp"

namespace exm
{
namespace generateId
{
/// @brief Function to generate an id based on a pair of numbers
/// @details Because EXM stores the Function Group States in a 2D array in memory, we use this function to convert the position of a
/// Function Group State in array in a unique id
///          using the Cantor Function
inline int16_t GenerateId(int16_t firstNumber, int16_t secondNumber)
{
    // Check that calculation results do not overflow
    const int64_t firstNumber64  = static_cast<int64_t >(firstNumber);
    const int64_t secondNumber64  = static_cast<int64_t >(secondNumber);
    if (((firstNumber64 + secondNumber64) * (firstNumber64 + secondNumber64 + 1) / 2 + firstNumber64)
        > std::numeric_limits<int16_t>::max())
    {
        ::exm::log::Log(exm::Severity::ERROR, "GenerateId() - The calculation result overflow.");
        return -1;
    }
    else
    {
        // coverity[autosar_cpp14_a4_7_1_violation] In the design, it is ensured that overflows do not occur.
        return (firstNumber + secondNumber) * (firstNumber + secondNumber + 1) / 2 + firstNumber;
    }
}
} // namespace generateId
} // namespace exm
#endif // _GENERATORID_HPP_INCLUDED