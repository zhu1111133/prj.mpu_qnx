//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc/ipc_server.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_IPC__UCM_IPC__IPC_SERVER__H_
#define UCM_AAP_IPC__UCM_IPC__IPC_SERVER__H_

#include "ucm/ipc/pipc.h"

#include <utility>
#include <functional>
#include <system_error>
#include <array>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/ipc/message.h"
#include "ucm/ipc/pipc.h"

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc {

/// @brief Wrapper around IPC server implementation
class IPC_Server
{
public:
    /// @brief Call back function type
    using callback_type =
        std::function<bool(const Message::Action, const Message::UpdateContext,
                           const ucm::ipc::lib::fun::string&)>;

    /// @brief IPC Server constructor
    /// @param[in] name IPC name.
    /// @param[in] callback callback for the rpc
    explicit IPC_Server(const ucm::ipc::lib::fun::string& name, callback_type&& callback,
                        mode_t socket_mode = SOCKET_MODE)
    {}

    IPC_Server(IPC_Server&&)                 = delete;
    IPC_Server(IPC_Server const&)            = delete;
    IPC_Server& operator=(IPC_Server&&)      = delete;
    IPC_Server& operator=(IPC_Server const&) = delete;

    /// @brief Destructor
    virtual ~IPC_Server() = default;

    /// @brief IPC server listener function
    void listen() noexcept {}

    /// @brief Stop listening
    void stop_listen() noexcept {}

    const char* error_str() noexcept { return ""; }

private:
    static constexpr mode_t SOCKET_MODE = 432U;  ///< mode for pipc socket 0660
};

}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_IPC__UCM_IPC__IPC_SERVER__H_
