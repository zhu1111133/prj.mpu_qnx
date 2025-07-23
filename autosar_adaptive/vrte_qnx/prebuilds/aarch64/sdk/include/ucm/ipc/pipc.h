//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc/pipc.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCM_AAP_IPC__UCM_IPC__PIPC__H_
#define UCM_AAP_IPC__UCM_IPC__PIPC__H_

#include "ucm/ipc/message.h"
#include "ucm/ipc/lib/fun/string.h"

// RULECHECKER_comment(1, 6, check_pragma_usage, "suppressed warnings from auto generated files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wswitch-default"
#pragma GCC diagnostic ignored "-Wmissing-braces"
#include "pipc_sa/pimp/Socket.hpp"
#pragma GCC diagnostic pop

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc {

/// @brief pipc_sa::Socket max payload size
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr unsigned long PIPC_MAXPAYLOAD = sizeof(Message);
/// @brief pipc_sa::Socket queue size
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr unsigned long PIPC_QUEUE_SIZE = 8UL;

using PIPC_SOCKET =
    pipc_sa::pimp::Socket<PIPC_MAXPAYLOAD, PIPC_QUEUE_SIZE, true>;

/// @brief Helper class for pipc
class Pipc
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_ipc__Pipc, set_acl_positive);
    FRIEND_TEST(Test__ucm_lib_ipc__Pipc, set_acl_negative_acl_user);
    FRIEND_TEST(Test__ucm_lib_ipc__Pipc, set_acl_negative_acl_user_obj);
    FRIEND_TEST(Test__ucm_lib_ipc__Pipc, set_acl_negative_acl_group);
    FRIEND_TEST(Test__ucm_lib_ipc__Pipc, set_acl_negative_acl_other);
    FRIEND_TEST(Test__ucm_lib_ipc__Pipc, set_acl_negative_write_permissions);
#endif

public:
    /// @brief Connect the server over p-ipc
    /// @param socket p-ipc socket
    /// @param name Name of the socket
    /// @param socket_mode Permissions for the socket
    /// @return
    static pipc_sa::ReturnCode pipc_server_connect(PIPC_SOCKET& socket,
                                                   const lib::fun::string& name,
                                                   mode_t socket_mode) noexcept;

private:
    /// @brief Set the ACL for the socket
    /// @param fd fd of the socket
    /// @param uid User id for which access right should be granted
    /// @return If the ACL were set successfully
    static pipc_sa::ReturnCode pipc_set_acl(int fd, uid_t uid);
};

}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_IPC__UCM_IPC__IPC_CLIENT__H_
