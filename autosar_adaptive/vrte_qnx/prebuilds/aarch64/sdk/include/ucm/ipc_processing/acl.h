//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc_processing/acl.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING__ACL__H_
#define UCMS_IPC__UCM_IPC_PROCESSING__ACL__H_

#include "ucm/ipc_processing/ipc_error_priv.h"
#include "ucm/ipc_processing/lib/fun/span.h"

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
class Acl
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
    /// @brief Set the ACL for the socket
    /// @param uid User ID
    /// @param fd File descriptor
    /// @return pipc_sa::ReturnCode The return code
    static pipc_sa::ReturnCode pipc_set_acl(uid_t uid, int fd) noexcept;
};

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__PIPC__H_
