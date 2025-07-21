// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/ipc/ipc_client.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_IPC__UCM_IPC__IPC_CLIENT__H_
#define UCM_AAP_IPC__UCM_IPC__IPC_CLIENT__H_

#include "ucm/ipc/message.h"
#include "ucm/ipc/pipc.h"
#include "ucm/ipc/ipc_error.h"
#include "ucm/ipc/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc {

/// @brief IPC client implementation
class IPC_Client
{
#if defined(UCMS_GTEST_SOURCES)
    friend class Test__ucm_lib_ipc__IPC_Client;
#endif

public:
    /// @brief IPC client constructor
    /// @param[in] name name of the pipc socket
    explicit IPC_Client(const lib::fun::string& name) noexcept;

    IPC_Client(IPC_Client&&)                 = delete;
    IPC_Client(IPC_Client const&)            = delete;
    IPC_Client& operator=(IPC_Client&&)      = delete;
    IPC_Client& operator=(IPC_Client const&) = delete;

    /// @brief Destructor
    virtual ~IPC_Client()                    = default;

    /// @brief Sends a request message
    /// @param action Action to be performed
    /// @param swc Softwarecluster
    /// @return ErrorCode
    IPC_ErrorCode request(const Message::Action action,
                          const Message::UpdateContext update_context,
                          const lib::fun::string& swc) noexcept;

    /// @brief Receive a response message
    /// @param action Action that was performed
    /// @param result Result of the action
    /// @param swc Softwarecluster
    /// @return ErrorCode
    IPC_ErrorCode response(Message::Action& action,
                           Message::UpdateContext& update_context,
                           Message::Result& result, lib::fun::string& swc) noexcept;

protected:
    /// @brief Waiting time till rety of connect
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    static constexpr unsigned int CONNECT_RETRY_TIME_MS{100U};

    /// @brief Timeout for receive
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    static constexpr unsigned int TIMEOUT_MS{10000U};

    /// @brief Sleep time for waiting for response
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    static constexpr unsigned int SLEEPTIME_MS{50U};
    PIPC_SOCKET pipc_{};
};

}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_IPC__UCM_IPC__IPC_CLIENT__H_
