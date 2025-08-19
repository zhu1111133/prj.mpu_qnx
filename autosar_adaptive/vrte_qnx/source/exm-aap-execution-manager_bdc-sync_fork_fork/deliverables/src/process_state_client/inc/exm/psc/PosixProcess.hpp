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
/// @file      PosixProcess.hpp
/// @brief     EXM-PHM API structure PosixProcess
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Salvador Ruiz Cabrera
//====================================================================================

#ifndef _PROCESSSTATE_HPP_INCLUDED
#define _PROCESSSTATE_HPP_INCLUDED

#include "exm/psc/common.hpp"

namespace exm
{
namespace psc
{

/// @traceid{SWS_EM_EXT_100169}@tracestatus{draft}
/// @brief Structure containing the Process's current state, its mapped FunctionGroupState and the timestamp when the process state changed.
/// @details this structure will be probably populated in steps, since some Software Components know about the current FunctionGroupStateId
///          and Process Modelled Id (like FunctionGroupManager); meanwhile others know about the process state changes from a specific
///          posix process (like application launcher). The timestamp shall show when the process state changed.
///          Finally the ProcessStateClient knows if the PosixProcess was already read by PHM or not.
///
/* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "wi 45913 - The coding rule mentions a constructor of a class, not
 * mentioning struct.", false); */
struct PosixProcess
{
    /// @traceid{SWS_EM_EXT_100169}@tracestatus{draft}
    /// @brief Stores the Modelled Process ID as int16_t. This is based on an enum class exm::AppInstId int16_t.
    /// @details This ID is assigned by the Execution Management at the config loading phase.
    ///          Invalid ID gets the value INVALID (-1)
    int16_t id;

    /// @traceid{SWS_EM_EXT_100169}@tracestatus{draft}
    /// @brief Stores the current ProcessState of the posix process as an enum class uint8_t.
    /// @details This state is assigned by the Execution Management whenever the posix process changes it current state.
    ///          e.g. IDLE, STARTING, INITIALIZING, RUNNING, TERMINATING, TERMINATED
    exm::apl::State processStateId;

    /// @traceid{SWS_EM_EXT_100169}@tracestatus{draft}
    /// @brief Stores the FunctionGroupState ID in which the Process is active as int16_t. This is based on an enum class
    /// exm::FuncGroupStateId int16_t.
    /// @details This ID is assigned by the Execution Management at the config loading phase.
    ///          Values like INTRANSITION, CANCELED, ERROR, INVALID can be retrieved.
    int16_t funcGroupStateId;

    /// @traceid{SWS_EM_EXT_100169}@tracestatus{draft}
    /// @brief Stores the timestamp based on the system clock when storing the new change of this posix process.
    /// @details the timestamp is stored as timespec, since it can deliver precision in nanoseconds.
    timespec systemClockTimestamp;
};

} // namespace psc
} // namespace exm

#endif // _PROCESSSTATE_HPP_INCLUDED