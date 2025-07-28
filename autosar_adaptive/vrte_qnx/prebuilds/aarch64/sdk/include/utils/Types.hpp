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

/// @file      Types.hpp
/// @brief     Generic type definition
/// @author    Arnaud Riess

#ifndef UTILS_TYPES_HPP_INCLUDED
#define UTILS_TYPES_HPP_INCLUDED

namespace exm
{
/// @brief Representation of an integer (int)
using Integer = int;
/// @brief Representation of an unsigned integer (unsigned)
using UnsignedInt = unsigned;

/// @brief Representation of an Short (short)
// coverity[autosar_cpp14_m3_4_1_violation] Because of the global type used throughout the project
using Short = short;

/// @brief Representation of a long integer (long int)
using Longint = long int;

/// @brief Representation of a long integer (long)
using Long = long;

} /* namespace exm */

#endif
