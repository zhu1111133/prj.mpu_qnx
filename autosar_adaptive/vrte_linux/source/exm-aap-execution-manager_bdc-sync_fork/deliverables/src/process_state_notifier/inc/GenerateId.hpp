//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      GenerateId.hpp
/// @brief     Function to generate an id based on a pair of numbers
/// @copyright DENSO Corporation 2022
/// @author    Iulian Roman
//=============================================================================
#ifndef _GENERATORID_HPP_INCLUDED
#define _GENERATORID_HPP_INCLUDED

#include <cstdint>

namespace exm
{
namespace generateId
{
/// @brief Function to generate an id based on a pair of numbers
/// @details Because EXM stores the Function Group States in a 2D array in memory, we use this function to convert the position of a Function Group State in array in a unique id
///          using the Cantor Function
inline int16_t GenerateId(int16_t firstNumber, int16_t secondNumber)
{
    return (firstNumber + secondNumber) * (firstNumber + secondNumber + 1) / 2 + firstNumber;
}
}
}
#endif // _GENERATORID_HPP_INCLUDED