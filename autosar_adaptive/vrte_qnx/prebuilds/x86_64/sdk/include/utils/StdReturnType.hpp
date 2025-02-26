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

/// @file      StdReturnType.hpp
/// @brief     Type Definition: StdReturnType
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Jyothi Kuntegowda

#ifndef UTILS_STDRETURNTYPE_HPP_INCLUDED
#define UTILS_STDRETURNTYPE_HPP_INCLUDED

#include <cstdint>

namespace exm
{

/// @brief    Representation of Standard Return Type
enum class StdReturnType : uint8_t
{
    OK = 0,                 ///<  Return Success
    GENERAL_ERROR,          ///<  Return General Error
    FATAL_ERROR,            ///<  Fatal error occurred
    TIMEOUT,                ///<  Return Timeout
    INSUFFICIENT_RESOURCES, ///<  Resource not available
    INVALID_ARGUMENTS,      ///<  Some argument is invalid
    INVALID_STATE,          ///<  Some state is invalid
    NOT_APPLICABLE          ///<  Returned parameters can be ignored
};

} // namespace exm

#endif
