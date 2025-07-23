//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc_processing/ipc_processing_client.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkostner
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
#include "ucm/ipc_processing/timer.h"

#include <cstring>
#include <thread>

// RULECHECKER_comment(1, 5, check_pragma_usage, "suppressed warnings from auto generated files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wswitch-default"
#pragma GCC diagnostic ignored "-Wmissing-braces"
#include "pipc_sa/shmem/MappedPtr.hpp"
#pragma GCC diagnostic pop

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

/// @brief IPC client implementation
/// @tparam SIZE_MESSAGE_DATA The size of the message data
template <size_t SIZE_MESSAGE_DATA>
class IpcProcessingClient
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient, CTor_TEST);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient, CTor_TEST_retry);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient, CTor_TEST_timeout);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient, TransferStart_TEST);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient, init_shmem_timeout);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient, TransferData_TEST);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferData_TEST_trySendError);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferData_TEST_writeError);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferData_TEST_tryReceiveError);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferData_TEST_lockError);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient, TransferExit_TEST);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferExit_TEST_trySendError);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferExit_TEST_tryReceiveError);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferExit_TEST_timeout);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferExit_TEST_notInitialized);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient, Response_TEST_success);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                Response_TEST_queueEmpty);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                Response_TEST_receiveError);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                Response_TEST_notInitialized);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient, init_shmem_success);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                init_shmem_generalError);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferStart_TEST_notInitialized);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferStart_TEST_success);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferStart_TEST_lockError);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferStart_TEST_transferStartError);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferStart_TEST_trySendError);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferStart_TEST_responseError);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                Response_TEST_message_result_error);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingClient,
                TransferData_TEST_notinit);
#endif

public:
    /// @brief IPC client constructor
    /// @param[in] name name of the pipc socket
    explicit IpcProcessingClient() noexcept {}

    IpcProcessingClient(IpcProcessingClient&&)                 = delete;
    IpcProcessingClient(IpcProcessingClient const&)            = delete;
    IpcProcessingClient& operator=(IpcProcessingClient&&)      = delete;
    IpcProcessingClient& operator=(IpcProcessingClient const&) = delete;

    /// @brief Destructor
    virtual ~IpcProcessingClient()                             = default;

    /// @brief Initializes the IPC client
    /// @param name_socket The name of the socket
    /// @param name_shmem The name of the shared memory
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode init(const lib::fun::string_view name_socket,
                       const lib::fun::string_view name_shmem) noexcept;

    /// @brief Starts the data transfer
    /// @param data_format The data format
    /// @param transfer_type The transfer type
    /// @param source The source of the data
    /// @param target The target of the data
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode transfer_start(DataFormat data_format,
                                 TransferType transfer_type,
                                 const lib::fun::string_view source,
                                 const lib::fun::string_view target) noexcept;

    /// @brief Transfers the data
    /// @param data The data to transfer
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode transfer_data(const lib::fun::ByteSpan data) noexcept;

    /// @brief Exits the data transfer
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode transfer_exit() noexcept;

private:
    /// @brief Handles the response from the server
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode response() noexcept;

    /// @brief Initializes the socket
    /// @param name_socket The name of the socket
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode init_socket(const lib::fun::string_view name_socket) noexcept;

    /// @brief Initializes the shared memory
    /// @param name_shmem The name of the shared memory
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode init_shmem(const lib::fun::string_view name_shmem) noexcept;

private:
    using MessageDataSized = MessageData<SIZE_MESSAGE_DATA>;
    /// @brief Waiting time till rety of connect
    static constexpr unsigned int CONNECT_RETRY_TIME_MS{100U};
    /// @brief Timeout for receive
    static constexpr unsigned int TIMEOUT_MS{10000U};
    /// @brief Sleep time for waiting for response
    static constexpr unsigned int SLEEPTIME_MS{50U};
    bool init_{false};  ///< Initialization flag

    IpcProcessingSocket<MessageProcessing> socket_{};
    IpcProcessingShmem<MessageDataSized> shmem_{};
};


// static member initialization
template <size_t SIZE_MESSAGE_DATA>
constexpr unsigned int IpcProcessingClient<SIZE_MESSAGE_DATA>::CONNECT_RETRY_TIME_MS;
 
template <size_t SIZE_MESSAGE_DATA>
constexpr unsigned int IpcProcessingClient<SIZE_MESSAGE_DATA>::SLEEPTIME_MS;
 
template <size_t SIZE_MESSAGE_DATA>
constexpr unsigned int IpcProcessingClient<SIZE_MESSAGE_DATA>::TIMEOUT_MS;

// Implementation
template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::init(
    const lib::fun::string_view name_socket,
    const lib::fun::string_view name_shmem) noexcept
{
    auto error_code = init_socket(name_socket);
    if (error_code == IPC_ErrorCode::kOk) {
        error_code = init_shmem(name_shmem);
    }
    if (error_code == IPC_ErrorCode::kOk) {
        init_ = true;
    }
    return error_code;
}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::init_socket(
    const lib::fun::string_view name_socket) noexcept
{
    Timer timer;

    // coverity[autosar_cpp14_a15_5_2_violation] #54822 - this warning comes from a library call
    for (;;) {
        auto error = socket_.client_connect(name_socket);

        if (error == IPC_ErrorCode::kOk) {
            break;
        }
        if (timer.delta_ms() > TIMEOUT_MS) {
            return IPC_ErrorCode::kUcmsIpcTimeout;
        }
        std::this_thread::sleep_for(
            std::chrono::milliseconds(CONNECT_RETRY_TIME_MS));
    }

    return IPC_ErrorCode::kOk;
}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::init_shmem(
    const lib::fun::string_view name_shmem) noexcept
{
    Timer timer;

    for (;;) {
        auto err_shmem{shmem_.open(name_shmem)};
        if (err_shmem != IPC_ErrorCode::kOk) {
            if (timer.delta_ms() > TIMEOUT_MS) {
                return IPC_ErrorCode::kUcmsIpcTimeout;
            }
        }
        else {
            break;
        }
        std::this_thread::sleep_for(
            std::chrono::milliseconds(CONNECT_RETRY_TIME_MS));
    }

    return IPC_ErrorCode::kOk;
}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::transfer_start(
    DataFormat data_format, TransferType transfer_type,
    const lib::fun::string_view source,
    const lib::fun::string_view target) noexcept
{
    auto error_code = IPC_ErrorCode::kUcmsIpcNotInitialized;
    if (init_) {
        auto& data_msg = shmem_.get_data_msg();
        if (data_msg->lock()) {
            return IPC_ErrorCode::kUcmsIpcMessageLocked;
        }
        error_code = data_msg->transfer_start(source, target);

        if (error_code == IPC_ErrorCode::kOk) {
            // coverity[autosar_cpp14_a15_5_2_violation] #54822 - this warning comes from a library call
            error_code = socket_.trySend(MessageProcessing{
                Action::kStartDataProcessing, data_format, transfer_type});
        }
        if (error_code == IPC_ErrorCode::kOk) {
            error_code = response();
        }
    }
    return error_code;
}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::transfer_data(
    const lib::fun::ByteSpan data) noexcept
{
    auto error_code = IPC_ErrorCode::kUcmsIpcNotInitialized;
    if (init_) {
        auto& data_msg = shmem_.get_data_msg();
        if (data_msg->lock()) {
            return IPC_ErrorCode::kUcmsIpcMessageLocked;
        }

        size_t num_bytes = data.size();

        while (num_bytes > 0) {
            size_t bytes_to_copy =
                std::min(num_bytes, MessageDataSized::max_size());
            lib::fun::ByteSpan data_part =
                data.subspan(data.size() - num_bytes, bytes_to_copy);

            error_code = data_msg->write(data_part);
            if (error_code != IPC_ErrorCode::kOk) {
                break;
            }

            // coverity[autosar_cpp14_a15_5_2_violation] #54822 - this warning comes from a library call
            error_code = socket_.trySend(
                MessageProcessing{Action::kTransferDataProcessing});

            if (error_code != IPC_ErrorCode::kOk) {
                break;
            }

            error_code = response();
            if (error_code != IPC_ErrorCode::kOk) {
                break;
            }
            num_bytes -= bytes_to_copy;
        }
    }
    return error_code;
}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::transfer_exit() noexcept
{
    auto error_code = IPC_ErrorCode::kUcmsIpcNotInitialized;
    if (init_) {
        // coverity[autosar_cpp14_a15_5_2_violation] #54822 - this warning comes from a library call
        error_code =
            socket_.trySend(MessageProcessing{Action::kExitDataProcessing});

        if (error_code == IPC_ErrorCode::kOk) {
            error_code = response();
        }
    }
    return error_code;
}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingClient<SIZE_MESSAGE_DATA>::response() noexcept
{
    auto error_code = IPC_ErrorCode::kUcmsIpcNotInitialized;
    MessageProcessing message;

    if (init_) {
        Timer timer;

        for (;;) {
            socket_.wait();
            // TODO: when API is available - socket_.wait_for(TIMEOUT_MS);
            error_code = socket_.tryReceive(message);
            if (error_code == IPC_ErrorCode::kOk) {
                if (message.result() != MessageProcessing::Result::kSuccess) {
                    error_code = IPC_ErrorCode::kUcmsIpcReturnError;
                }
                break;
            }
            else if (error_code == IPC_ErrorCode::kQueueEmpty) {
                std::this_thread::sleep_for(
                    std::chrono::milliseconds(SLEEPTIME_MS));
            }
            else {
                break;
            }

            if (timer.delta_ms() > TIMEOUT_MS) {
                error_code = IPC_ErrorCode::kUcmsIpcTimeout;
                break;
            }
        }

        auto& data_msg{shmem_.get_data_msg()};
        data_msg->unlock();
    }

    return error_code;
}

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__IPC_PROCESSING_CLIENT__H_
