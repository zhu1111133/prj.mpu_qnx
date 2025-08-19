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
/// @file      PosixProcess.hpp
/// @brief     EXM-PHM API structure PosixProcess
/// @copyright DENSO Corporation 2022
/// @author    Salvador Ruiz Cabrera
//=============================================================================

#ifndef _PROCESSSTATE_HPP_INCLUDED
#define _PROCESSSTATE_HPP_INCLUDED

#include "exm/psc/common.hpp"
#include <time.h>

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
    /// @brief Stores the FunctionGroupState ID in which the Process is active as int16_t. This is based on an enum class exm::FuncGroupStateId int16_t.
    /// @details This ID is assigned by the Execution Management at the config loading phase.
    ///          Values like INTRANSITION, CANCELED, ERROR, INVALID can be retrieved.
    int16_t funcGroupStateId;

    /// @traceid{SWS_EM_EXT_100169}@tracestatus{draft}
    /// @brief Stores the timestamp based on the system clock when storing the new change of this posix process.
    /// @details the timestamp is stored as timespec, since it can deliver precision in nanoseconds.
    timespec systemClockTimestamp;

    /// @traceid{SWS_EM_EXT_100169}@tracestatus{draft}
    /// @brief helper flag in order to identify if the information of this PosixProcess was already retrieved by PHM
    /// @details whenever a posix process state changes, the information is stored as a PosixProcess with parsedByPHM set to false.
    ///          when PHM retrieves this information, this flag is set to true.
    bool parsedByPHM;
};

} // namespace psc
} // namespace exm

#endif // _PROCESSSTATE_HPP_INCLUDED