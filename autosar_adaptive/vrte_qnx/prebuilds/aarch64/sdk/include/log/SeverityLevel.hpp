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

/// @file      SeverityLevel.hpp
/// @brief     Type Definition: Severity
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Jyothi Kuntegowda

#ifndef LOG_SEVERITYLEVEL_HPP_INCLUDED
#define LOG_SEVERITYLEVEL_HPP_INCLUDED

#include <cstdint>

namespace exm
{
/// @brief    Representation of error severity
enum class Severity : int8_t
{
    CT_DEBUG = -1, ///< Debug information used only for CTs
    DEBUG,         ///< Debug information
    INFO,          ///< Generic information
    WARN,          ///< Debug warning
    ERROR          ///< Error information
};
} // namespace exm

#endif
