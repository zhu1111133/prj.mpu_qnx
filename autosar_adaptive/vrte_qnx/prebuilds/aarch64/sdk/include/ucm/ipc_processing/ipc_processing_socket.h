//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc_processing/ipc_processing_socket.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING__PROCESSING_SOCKET_H_
#define UCMS_IPC__UCM_IPC_PROCESSING__PROCESSING_SOCKET_H_

// RULECHECKER_comment(1, 6, check_pragma_usage, "suppressed warnings from auto generated files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wswitch-default"
#pragma GCC diagnostic ignored "-Wmissing-braces"
#include "pipc_sa/pimp/Socket.hpp"
#pragma GCC diagnostic pop

#include "ucm/ipc_processing/acl.h"
#include "ucm/ipc_processing/ipc_error.h"
#include "ucm/ipc_processing/ipc_error_priv.h"
#include "ucm/ipc_processing/flatcfg.h"
#include "ucm/ipc_processing/lib/fun/span.h"
#include "ucm/ipc_processing/lib/fun/string_view.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

/// @brief Helper class for pipc
/// @tparam MSG_CMD The message command type
template <typename MSG_CMD>
class IpcProcessingSocket
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_ipc__Pipc, set_acl_positive);
    FRIEND_TEST(Test__ucm_lib_ipc__Pipc, set_acl_negative_acl_user);
    FRIEND_TEST(Test__ucm_lib_ipc__Pipc, set_acl_negative_acl_user_obj);
    FRIEND_TEST(Test__ucm_lib_ipc__Pipc, set_acl_negative_acl_group);
    FRIEND_TEST(Test__ucm_lib_ipc__Pipc, set_acl_negative_acl_other);
    FRIEND_TEST(Test__ucm_lib_ipc__Pipc, set_acl_negative_write_permissions);
#endif

private:
    /// @brief pipc_sa::Socket max payload size
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    static constexpr unsigned long PIPC_MAXPAYLOAD = sizeof(MSG_CMD);

    /// @brief pipc_sa::Socket queue size
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    static constexpr unsigned long PIPC_QUEUE_SIZE = 4UL;

    using PIPC_SOCKET =
        pipc_sa::pimp::Socket<PIPC_MAXPAYLOAD, PIPC_QUEUE_SIZE, true>;

public:
    /// @brief Connects the server socket
    /// @param name The name of the socket
    /// @param socket_mode The mode of the socket
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode server_connect(const lib::fun::string_view name,
                                 mode_t socket_mode) noexcept;

    /// @brief Connects the client socket
    /// @param name The name of the socket
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode client_connect(const lib::fun::string_view name) noexcept;

    /// @brief Waits for a message
    void wait() noexcept;

    /// @brief Notifies the socket itself
    void notifySelf() noexcept;

    /// @brief Tries to send a message
    /// @param msg The message to send
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode trySend(const MSG_CMD& msg) noexcept;

    /// @brief Tries to receive a message
    /// @param msg The message to receive
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode tryReceive(MSG_CMD& msg) noexcept;

private:
    PIPC_SOCKET socket_{};  ///< PIPC socket
};

// static member initialization
template <typename MSG_CMD>
constexpr unsigned long IpcProcessingSocket<MSG_CMD>::PIPC_MAXPAYLOAD;

template <typename MSG_CMD>
constexpr unsigned long IpcProcessingSocket<MSG_CMD>::PIPC_QUEUE_SIZE;

// Function implementations
template <typename MSG_CMD>
IPC_ErrorCode IpcProcessingSocket<MSG_CMD>::server_connect(
    const lib::fun::string_view name, mode_t socket_mode) noexcept
{
    // try to connect to existing socket
    pipc_sa::ReturnCode err =
        socket_.connect(name.data(), pipc_sa::pimp::ConnectionMode::kCrossover);

    if (err != pipc_sa::ReturnCode::kOk) {
        // connection not possible, try to create new socket
        err = socket_.create(name.data(), socket_mode);
    }

    if (err == pipc_sa::ReturnCode::kOk) {
        uid_t uid = static_cast<uid_t>(FlatCfg::getInstance().uid());
        int fd    = socket_.getFd();
        err       = Acl::pipc_set_acl(uid, fd);
    }

    return from_pipc_error(err);
}

template <typename MSG_CMD>
IPC_ErrorCode IpcProcessingSocket<MSG_CMD>::client_connect(
    const lib::fun::string_view name) noexcept
{
    return from_pipc_error(socket_.connect(name.data()));
}

template <typename MSG_CMD>
void IpcProcessingSocket<MSG_CMD>::wait() noexcept
{
    socket_.wait();
}

template <typename MSG_CMD>
void IpcProcessingSocket<MSG_CMD>::notifySelf() noexcept
{
    socket_.notifySelf();
}

template <typename MSG_CMD>
IPC_ErrorCode IpcProcessingSocket<MSG_CMD>::trySend(const MSG_CMD& msg) noexcept
{
    return from_pipc_error(socket_.trySend(msg));
}

template <typename MSG_CMD>
IPC_ErrorCode IpcProcessingSocket<MSG_CMD>::tryReceive(MSG_CMD& msg) noexcept
{
    return from_pipc_error(socket_.tryReceive(msg));
}

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__UCMSIPC_H_
