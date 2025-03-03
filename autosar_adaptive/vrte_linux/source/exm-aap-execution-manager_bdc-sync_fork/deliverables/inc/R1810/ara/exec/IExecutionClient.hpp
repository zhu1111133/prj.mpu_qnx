//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      IExecutionClient.hpp
/// @brief     ExecutionClient Interface to ExecutionClient implementation to report the App state
/// @copyright Robert Bosch GmbH  2018
/// @author    Jyothi Kuntegowda
//=============================================================================

#ifndef _IEXECUTIONCLIENT_HPP_INCLUDED
#define _IEXECUTIONCLIENT_HPP_INCLUDED

#include <stdint.h>  // uint8_t

namespace ara
{
namespace exec
{

    /// @brief Enum Class to define the states of an Application
    /// @traceid{SWS_EM_02000}
    /// @uptrace{RS_EM_00103}
    enum class ExecutionState:uint8_t
    {
        kRunning = 0,         ///< Application in Running state 
        kTerminating = 1      ///< Application in Terminating state
    };

    /// @brief Enum Class to define the Execution Return type
    /// @traceid{SWS_EM_02070}
    enum class ExecutionReturnType:uint8_t
    {
        kSuccess = 0,         ///< Return Success
        kGeneralError = 1     ///< Return General Error
    };

    /// @brief Interface to ExecutionClient class
    /// @version IEXECUTIONCLIENT_MAJOR 1
    /// @version IEXECUTIONCLIENT_MINOR 0
    class IExecutionClient
    {
        public :
            /// @brief Destructor
             virtual ~IExecutionClient()
             { } // Not covered: Deleting destructors of pure virtual base classes can not be called.

            /// @brief ReportExecutionState
            ///
            /// Report to EM the current application state.
            /// @param  state                   Execution State
            /// @return   ExecutionReturnType
            /// @retval  kSuccess              Success
            /// @retval  kGeneralError         General Error
            virtual ExecutionReturnType ReportExecutionState(ExecutionState state) const = 0;

    }; // class IExecutionClient
} // namespace exec
} // namespace ara
#endif
