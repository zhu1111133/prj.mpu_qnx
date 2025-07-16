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

/// @file      AppInstStatus.hpp
/// @brief     Type Definition: AppInstStatus
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#ifndef UTILS_IAPPINSTSTATUS_HPP_INCLUDED
#define UTILS_IAPPINSTSTATUS_HPP_INCLUDED

#include <cstdint>

namespace exm
{
/// @brief   Representation of an Application Instance Status

enum class AppInstStatus : int8_t
{
    CANCELLED = -2, ///< Request cancelled
    ERROR = -1,     ///< Error encountered
    RUNNING = 0,    ///< Application Instance is running
    TERMINATED = 1  ///< Application Instance was terminated
};
} /* namespace exm */

#endif
