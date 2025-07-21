//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/ipc_processing/ipc_processing_socket/ucm/ipc_processing/ipc_processing_socket.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING__PROCESSING_SOCKET_H_
#define UCMS_IPC__UCM_IPC_PROCESSING__PROCESSING_SOCKET_H_

// RULECHECKER_comment(1, 7, check_pragma_usage, "suppressed warnings from auto generated files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wswitch-default"
#pragma GCC diagnostic ignored "-Wmissing-braces"
#include "pipc_sa/pimp/Socket.hpp"
#include "pipc_sa/psx/AccessControlList.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#pragma GCC diagnostic pop

#include "ucm/ipc_processing/acl.h"
#include "ucm/ipc_processing/ipc_error.h"
#include "ucm/ipc_processing/ipc_error_priv.h"
#include "ucm/ipc_processing/flatcfg.h"
#include "ucm/ipc_processing/lib/fun/span.h"
#include "ucm/ipc_processing/lib/fun/string_view.h"
#include "ucm/ipc_processing/message_processing.h"
#include "ucm/ipc_processing/message_data.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#include "gmock/gmock.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
template <typename MSG_CMD>
class IpcProcessingSocket_Mock
{
public:
    static constexpr unsigned long PIPC_MAXPAYLOAD = sizeof(MSG_CMD);
    static constexpr unsigned long PIPC_QUEUE_SIZE = 4UL;
    using PIPC_SOCKET =
        pipc_sa::pimp::Socket<PIPC_MAXPAYLOAD, PIPC_QUEUE_SIZE, true>;

    MOCK_METHOD(IPC_ErrorCode, server_connect,
                (const lib::fun::string_view name, mode_t socket_mode),
                (noexcept));
    MOCK_METHOD(IPC_ErrorCode, client_connect,
                (const lib::fun::string_view name), (noexcept));
    MOCK_METHOD(void, wait, (), (noexcept));
    MOCK_METHOD(void, notifySelf, (), (noexcept));
    MOCK_METHOD(IPC_ErrorCode, trySend, (const MSG_CMD& msg), (noexcept));
    MOCK_METHOD(IPC_ErrorCode, tryReceive, (MSG_CMD & msg), (noexcept));

    IpcProcessingSocket_Mock()
    {
        using ::testing::Return;
        using ::testing::ReturnRef;  // Add this line
        ON_CALL(*this, server_connect)
            .WillByDefault(Return(IPC_ErrorCode::kOk));
        ON_CALL(*this, client_connect)
            .WillByDefault(Return(IPC_ErrorCode::kOk));
        ON_CALL(*this, trySend).WillByDefault(Return(IPC_ErrorCode::kOk));
        ON_CALL(*this, tryReceive).WillByDefault(Return(IPC_ErrorCode::kOk));
    }

public:
    PIPC_SOCKET socket_{};  ///< PIPC socket
};

#pragma GCC diagnostic pop

using IpcProcessingSocket_NiceMock =
    ::testing::NiceMock<IpcProcessingSocket_Mock<MessageProcessing>>;
using IpcProcessingSocket_MockPtr =
    std::unique_ptr<IpcProcessingSocket_NiceMock>;
extern IpcProcessingSocket_MockPtr IpcProcessingSocket_mock;

template <typename MSG_CMD>
class IpcProcessingSocket
{
public:
    static IpcProcessingSocket_MockPtr make_mock()
    {
        return std::make_unique<IpcProcessingSocket_NiceMock>();
    }

    static IpcProcessingSocket_Mock<MessageProcessing>& mock()
    {
        return *IpcProcessingSocket_mock;
    }

    IPC_ErrorCode server_connect(const lib::fun::string_view name,
                                 mode_t socket_mode) noexcept
    {
        return mock().server_connect(name, socket_mode);
    }

    IPC_ErrorCode client_connect(const lib::fun::string_view& name) noexcept
    {
        return mock().client_connect(name);
    }

    void wait() noexcept { mock().wait(); }

    void notifySelf() noexcept { mock().notifySelf(); }

    IPC_ErrorCode trySend(const MSG_CMD& msg) noexcept
    {
        return mock().trySend(msg);
    }

    IPC_ErrorCode tryReceive(MSG_CMD& msg) noexcept
    {
        return mock().tryReceive(msg);
    }
};

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__PROCESSING_SOCKET_H_
