//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc_processing/ipc_processing_shmem.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING__IPC_PROCESSING_SHMEM_H_
#define UCMS_IPC__UCM_IPC_PROCESSING__IPC_PROCESSING_SHMEM_H_

// RULECHECKER_comment(1, 6, check_pragma_usage, "suppressed warnings from auto generated files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wswitch-default"
#pragma GCC diagnostic ignored "-Wmissing-braces"
#include "pipc_sa/shmem/MappedPtr.hpp"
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
/// @tparam MSG_DATA The message data type
template <typename MSG_DATA>
class IpcProcessingShmem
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
    using PIPC_SHARED_MEM = pipc_sa::shmem::MappedPtr<MSG_DATA>;

public:
    /// @brief Initializes the shared memory
    /// @param name The name of the shared memory
    /// @param socket_mode The mode of the socket
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode init(const lib::fun::string_view& name,
                       mode_t socket_mode) noexcept;

    /// @brief Opens the shared memory
    /// @param name The name of the shared memory
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode open(const lib::fun::string_view& name) noexcept;

    /// @brief Gets the data message
    /// @return PIPC_SHARED_MEM& The shared memory pointer
    PIPC_SHARED_MEM& get_data_msg() noexcept;

private:
    PIPC_SHARED_MEM data_msg_ptr_{};  ///< mapped pointer
};

// Function implementations
template <typename MSG_DATA>
IPC_ErrorCode IpcProcessingShmem<MSG_DATA>::init(
    const lib::fun::string_view& name, mode_t mode) noexcept
{
    pipc_sa::ReturnCode err =
        data_msg_ptr_.init(pipc_sa::utils::StringView(name.data()));
    //           << std::endl;

    if (err == pipc_sa::ReturnCode::kOk) {
        err = data_msg_ptr_.create(mode);
    }

    if (err == pipc_sa::ReturnCode::kOk) {
        uid_t uid = static_cast<uid_t>(FlatCfg::getInstance().uid());
        int fd    = data_msg_ptr_.getFd();
        err       = Acl::pipc_set_acl(uid, fd);
    }

    return from_pipc_error(err);
}

template <typename MSG_DATA>
IPC_ErrorCode IpcProcessingShmem<MSG_DATA>::open(
    const lib::fun::string_view& name) noexcept
{
    auto error = data_msg_ptr_.init(pipc_sa::utils::StringView(name.data()));
    if (error != pipc_sa::ReturnCode::kOk) {
        return from_pipc_error(error);
    }
    error = data_msg_ptr_.open();

    return from_pipc_error(error);
}

template <typename MSG_DATA>
typename IpcProcessingShmem<MSG_DATA>::PIPC_SHARED_MEM&
IpcProcessingShmem<MSG_DATA>::get_data_msg() noexcept
{
    return data_msg_ptr_;
}

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__IPC_PROCESSING_SHMEM_H_
