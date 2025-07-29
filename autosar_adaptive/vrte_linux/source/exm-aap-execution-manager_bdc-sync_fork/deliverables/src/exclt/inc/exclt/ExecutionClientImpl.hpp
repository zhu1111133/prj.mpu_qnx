//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ExecutionClientImpl.hpp
/// @brief     ExecutionClient Class
/// @copyright Robert Bosch GmbH  2018
/// @author    Jyothi Kuntegowda

#ifndef _EXECUTIONCLIENTIMPL_HPP_INCLUDED
#define _EXECUTIONCLIENTIMPL_HPP_INCLUDED

#include "utils/EnVariables.hpp"
#include "utils/FileDesc.hpp"
#include "utils/StdReturnType.hpp"

namespace exm
{
namespace exclt
{

/// @brief Enum Class to define the states of an Application
enum class ExecutionState:uint8_t
{
    kRunning = 0,         ///< Application in Running state 
    kTerminating = 1      ///< Application in Terminating state
};

/// @class   ExecutionClientImpl
/// @brief   ExecutionClient Implementation class
class ExecutionClientImpl
{
public:
    /// @brief Destructor
    ~ExecutionClientImpl();

    /// @brief Constructor
    ExecutionClientImpl();

    /// @brief No copy constructor needed.
    ExecutionClientImpl(const ExecutionClientImpl&) = delete;

    /// @brief Copy assignment operator not needed
    ExecutionClientImpl& operator=(const ExecutionClientImpl&) = delete;

    // rule of five
    ExecutionClientImpl(ExecutionClientImpl&&) = delete;
    ExecutionClientImpl& operator=(ExecutionClientImpl&&) = delete;

    /// @brief Report to EM the current application state.
    /// @param[in]  state        Internal application state
    /// @return   ExecutionReturnType
    /// @retval  kSuccess        Success
    /// @retval  kGeneralError   General Error
    StdReturnType ReportExecutionState(const exm::exclt::ExecutionState state) const;

private:
    /// @brief  File descriptor
    ::exm::FileDesc fd;
    ::exm::FileDesc fdr;

}; /* class ExecutionClientImpl */
} /* namespace exclt*/
} // namespace exm
#endif
