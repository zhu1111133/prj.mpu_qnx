//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/ipc_processing/ipc_processing_shmem/ucm/ipc_processing/ipc_processing_shmem.h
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

constexpr size_t SHMEM_SIZE_MESSAGE_DATA{128U * 1024U};

using MessageShmem = MessageData<SHMEM_SIZE_MESSAGE_DATA>;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
template <typename MSG_DATA>
class IpcProcessingShmem_Mock
{
public:
    using PIPC_SHARED_MEM = pipc_sa::shmem::MappedPtr<MSG_DATA>;

    MOCK_METHOD(IPC_ErrorCode, init,
                (const lib::fun::string_view& name, mode_t socket_mode),
                (noexcept));
    MOCK_METHOD(IPC_ErrorCode, open, (const lib::fun::string_view& name),
                (noexcept));
    MOCK_METHOD((typename IpcProcessingShmem_Mock<MSG_DATA>::PIPC_SHARED_MEM&),
                get_data_msg, (), (noexcept));

    IpcProcessingShmem_Mock()
    {
        using ::testing::Return;
        using ::testing::ReturnRef;  // Add this line
        ON_CALL(*this, init).WillByDefault(Return(IPC_ErrorCode::kOk));
        ON_CALL(*this, open).WillByDefault(Return(IPC_ErrorCode::kOk));
        //ON_CALL(*this, get_data_msg).WillByDefault(ReturnRef(data_msg_ptr_));
    }

public:
    PIPC_SHARED_MEM data_msg_ptr_{};  ///< mapped pointer
};

#pragma GCC diagnostic pop

using IpcProcessingShmem_NiceMock =
    ::testing::NiceMock<IpcProcessingShmem_Mock<MessageShmem>>;
using IpcProcessingShmem_MockPtr = std::unique_ptr<IpcProcessingShmem_NiceMock>;
extern IpcProcessingShmem_MockPtr IpcProcessingShmem_mock;

template <typename MSG_DATA>
class IpcProcessingShmem
{
public:
    static IpcProcessingShmem_MockPtr make_mock()
    {
        return std::make_unique<IpcProcessingShmem_NiceMock>();
    }

    static IpcProcessingShmem_Mock<MessageShmem>& mock()
    {
        return *IpcProcessingShmem_mock;
    }

    IPC_ErrorCode init(const lib::fun::string_view& name,
                       mode_t socket_mode) noexcept
    {
        return mock().init(name, socket_mode);
    }

    IPC_ErrorCode open(const lib::fun::string_view& name) noexcept
    {
        return mock().open(name);
    }

    typename IpcProcessingShmem_Mock<MSG_DATA>::PIPC_SHARED_MEM&
    get_data_msg() noexcept
    {
        return mock().get_data_msg();
    }
};

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__IPC_PROCESSING_SHMEM_H_
