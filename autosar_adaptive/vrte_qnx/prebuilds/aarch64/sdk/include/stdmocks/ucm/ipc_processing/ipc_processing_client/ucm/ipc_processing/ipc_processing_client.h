//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         stdmocks/ucm/ipc_processing/ipc_processing_client/ucm/ipc_processing/ipc_processing_client.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING__IPC_PROCESSING_CLIENT__H_
#define UCMS_IPC__UCM_IPC_PROCESSING__IPC_PROCESSING_CLIENT__H_

#include "ucm/ipc_processing/ipc_error_priv.h"
#include "ucm/ipc_processing/ipc_error.h"
#include "ucm/ipc_processing/ipc_processing_shmem.h"
#include "ucm/ipc_processing/ipc_processing_socket.h"
#include "ucm/ipc_processing/lib/fun/span.h"
#include "ucm/ipc_processing/lib/fun/string_view.h"
#include "ucm/ipc_processing/message_data.h"
#include "ucm/ipc_processing/message_processing.h"
#include "ucm/ipc_processing/processing_types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

template <size_t SIZE_MESSAGE_DATA>
class IpcProcessingClient: virtual protected ucm::mock::Sequence
{
public:
    explicit IpcProcessingClient() noexcept {}

    IpcProcessingClient(IpcProcessingClient&&)                 = delete;
    IpcProcessingClient(IpcProcessingClient const&)            = delete;
    IpcProcessingClient& operator=(IpcProcessingClient&&)      = delete;
    IpcProcessingClient& operator=(IpcProcessingClient const&) = delete;

    virtual ~IpcProcessingClient()                             = default;

    IPC_ErrorCode init(const lib::fun::string_view name_socket,
                       const lib::fun::string_view name_shmem) noexcept;

    IPC_ErrorCode transfer_start(DataFormat data_format,
                                 TransferType transfer_type,
                                 const lib::fun::string_view source,
                                 const lib::fun::string_view target) noexcept;

    IPC_ErrorCode transfer_data(const lib::fun::ByteSpan data) noexcept;

    IPC_ErrorCode transfer_exit() noexcept;

private:
    IPC_ErrorCode response() noexcept;

    IPC_ErrorCode init_socket(const lib::fun::string_view name_socket) noexcept;

    IPC_ErrorCode init_shmem(const lib::fun::string_view name_shmem) noexcept;

private:
    using MessageDataSized = MessageData<SIZE_MESSAGE_DATA>;
    static constexpr unsigned int CONNECT_RETRY_TIME_MS{100U};
    static constexpr unsigned int TIMEOUT_MS{10000U};
    static constexpr unsigned int SLEEPTIME_MS{50U};
    bool init_{false};  ///< Initialization flag

    IpcProcessingSocket<MessageProcessing> socket_{};
    IpcProcessingShmem<MessageDataSized> shmem_{};
};

template <size_t SIZE_MESSAGE_DATA>
constexpr unsigned int IpcProcessingClient<SIZE_MESSAGE_DATA>::CONNECT_RETRY_TIME_MS;

template <size_t SIZE_MESSAGE_DATA>
constexpr unsigned int IpcProcessingClient<SIZE_MESSAGE_DATA>::SLEEPTIME_MS;

template <size_t SIZE_MESSAGE_DATA>
constexpr unsigned int IpcProcessingClient<SIZE_MESSAGE_DATA>::TIMEOUT_MS;

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::init(
    const lib::fun::string_view,
    const lib::fun::string_view) noexcept
{
    return pop<IPC_ErrorCode>();
}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::init_socket(
    const lib::fun::string_view) noexcept
{
	return pop<IPC_ErrorCode>();
}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::init_shmem(
    const lib::fun::string_view) noexcept
{
	return pop<IPC_ErrorCode>();
}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::transfer_start(
    DataFormat, TransferType,
    const lib::fun::string_view,
    const lib::fun::string_view) noexcept
{
	return pop<IPC_ErrorCode>();
}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::transfer_data(
    const lib::fun::ByteSpan) noexcept
{
	return pop<IPC_ErrorCode>();
}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::transfer_exit() noexcept
{
	return pop<IPC_ErrorCode>();
}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::response() noexcept
{
	return pop<IPC_ErrorCode>();
}

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__IPC_PROCESSING_CLIENT__H_
