//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc/ipc_server.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_IPC__UCM_IPC__IPC_SERVER__H_
#define UCM_AAP_IPC__UCM_IPC__IPC_SERVER__H_

#include "ucm/ipc/pipc.h"

#include <atomic>
#include <utility>
#include <functional>
#include <array>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/ipc/message.h"
#include "ucm/ipc/ipc_error.h"
#include "ucm/ipc/pipc.h"
#include "ucm/ipc/lib/fun/string.h"

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc {

/// @brief IPC server implementation
class IPC_Server
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_ipc__IPC_Server, CTor_Config_Error);
    FRIEND_TEST(Test__ucm_lib_ipc__IPC_Server, stop_listen);
#endif

public:
    /// @brief Call back function type
    using callback_type =
        std::function<bool(const Message::Action, const Message::UpdateContext,
                           const lib::fun::string&)>;

    /// @brief IPC Server constructor
    /// @param[in] name IPC name.
    /// @param[in] callback callback for the rpc
    /// @param[in] socket_mode mode of the socket that is created
    explicit IPC_Server(const lib::fun::string& name, callback_type&& callback,
                        mode_t socket_mode = SOCKET_MODE) noexcept;

    IPC_Server(IPC_Server&&)                 = delete;
    IPC_Server(IPC_Server const&)            = delete;
    IPC_Server& operator=(IPC_Server&&)      = delete;
    IPC_Server& operator=(IPC_Server const&) = delete;

    /// @brief Destructor
    virtual ~IPC_Server()                    = default;

    /// @brief IPC server listener function
    IPC_ErrorCode listen() noexcept;

    /// @brief Stop listening
    void stop_listen() noexcept;

private:
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    static constexpr mode_t SOCKET_MODE = 432U;  ///< mode for pipc socket 0660
    callback_type callback_{};                   ///< IPC_Message object
    PIPC_SOCKET pipc_;                           ///< PIPC socket
    std::atomic<bool> listen_{false};            ///< condition for listen loop
    IPC_ErrorCode init_success_{
        IPC_ErrorCode::
            kUcmsIpcNotInitialized};  ///< initialization was successfull
};

}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_IPC__UCM_IPC__IPC_SERVER__H_
