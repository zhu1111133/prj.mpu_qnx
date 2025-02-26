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
/// @file      execution_client.h
/// @brief     ExecutionClient Class
/// @copyright Robert Bosch GmbH  2018
/// @author    Jyothi Kuntegowda
//=============================================================================

#ifndef _EXECUTION_CLIENT_H_INCLUDED
#define _EXECUTION_CLIENT_H_INCLUDED

#ifdef __cplusplus
#include "ara/exec/IExecutionClient.hpp"

namespace exm
{
namespace exclt
{
class ExecutionClientImpl;
}
}

namespace ara
{
namespace exec
{

/// @brief forward declaration of ExecutionClientImpl  to reduce include dependencies
/// @brief ExecutionClient class
/// @version EXECUTIONCLIENT_MAJOR 1
/// @version EXECUTIONCLIENT_MINOR 0
/// @traceid{SWS_EM_02001}
/// @uptrace{RS_EM_00103}
class ExecutionClient : public IExecutionClient
{
public:
    /// @brief Destructor
    /// @traceid{SWS_EM_02002}
    /// @uptrace{RS_EM_00103}
    ~ExecutionClient() noexcept;

    /// @brief Constructor
    /// @traceid{SWS_EM_02030}
    /// @uptrace{RS_EM_00103}
    ExecutionClient() noexcept;

    /// @brief copy constructor
    ExecutionClient(const ExecutionClient&);

    ///@brief copy assignment operator
    ExecutionClient& operator=(const ExecutionClient&);

    /// @brief ReportExecutionState
    ///
    /// Report to EM the current application state.
    /// @param[in] state        Internal application state
    /// @return  ExecutionReturnType
    /// @retval  kSuccess              Success
    /// @retval  kGeneralError         General Error
    /// @traceid{SWS_EM_02003}
    /// @uptrace{RS_EM_00103}
    ExecutionReturnType ReportExecutionState(ExecutionState state) const noexcept;
private:
    /// @brief Reference to ExecutionClientImpl class
    exm::exclt::ExecutionClientImpl& impl;

}; // class ExecutionClient
} // namespace exec
} // namespace ara

extern "C"
{
#else // C-style
#include <stdint.h>
#endif

    /// @brief ara_exec_ReportExecutionStateRunning
    ///
    /// Report to EM the application state running - C style
    ///
    /// @return  int8_t
    /// @retval  0              Success
    /// @retval  -1             General Error
    int8_t ara_exec_ReportExecutionStateRunning(void);

    /// @brief ara_exec_ReportExecutionStateTerminating
    ///
    /// Report to EM current application state terminating - C style
    ///
    /// @return  int8_t
    /// @retval  0              Success
    /// @retval  -1             General Error
    int8_t ara_exec_ReportExecutionStateTerminating(void);

#ifdef __cplusplus
}
#endif

#endif
