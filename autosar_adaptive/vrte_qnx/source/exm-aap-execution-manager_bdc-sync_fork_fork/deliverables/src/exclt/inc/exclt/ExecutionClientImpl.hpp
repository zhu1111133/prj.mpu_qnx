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

/// @file      ExecutionClientImpl.hpp
/// @brief     ExecutionClient Class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Jyothi Kuntegowda

#ifndef _EXECUTIONCLIENTIMPL_HPP_INCLUDED
#define _EXECUTIONCLIENTIMPL_HPP_INCLUDED

#include "utils/EnVariables.hpp"
#include "utils/FileDesc.hpp"
#include "utils/StdReturnType.hpp"

#include "ara/core/string.h"
#include "utils/PipcChannel.hpp"

namespace exm
{
namespace exclt
{

/// @brief Enum Class to define the states of an Application
enum class ExecutionState : uint8_t
{
    kRunning = 0,    ///< Application in Running state
    kTerminating = 1 ///< Application in Terminating state
};

/// @class   ExecutionClientImpl
/// @brief   ExecutionClient Implementation class
class ExecutionClientImpl
{
public:
    /// @brief Destructor
    virtual ~ExecutionClientImpl() = default;

    /// @brief Constructor
    ExecutionClientImpl() noexcept;

    /// @brief No copy constructor needed.
    ExecutionClientImpl(const ExecutionClientImpl&) = delete;

    /// @brief Copy assignment operator not needed
    ExecutionClientImpl& operator=(const ExecutionClientImpl&) = delete;

    // rule of five
    ExecutionClientImpl(ExecutionClientImpl&&) = delete;
    ExecutionClientImpl& operator=(ExecutionClientImpl&&) = delete;

    /// @brief Report to EM the current application state.
    /// @param[in]  state        Internal application state
    /// @return   StdReturnType
    /// @retval  kSuccess        Success
    /// @retval  kGeneralError   General Error
    StdReturnType ReportExecutionState(const exm::exclt::ExecutionState state);

private:
    /// @brief  Environment variable used to create sockets name
    int32_t envVar;

    /// @brief  pipc channel
    exm::utils::PipcChannel pipcc;

}; /* class ExecutionClientImpl */
} /* namespace exclt*/
} // namespace exm
#endif
