//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024-2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc_processing/ipc_processing_server.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING__IPC_PROCESSING_SERVER__H_
#define UCMS_IPC__UCM_IPC_PROCESSING__IPC_PROCESSING_SERVER__H_

#include <utility>
#include <functional>
#include <array>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/ipc_processing/flatcfg.h"
#include "ucm/ipc_processing/ipc_error_priv.h"
#include "ucm/ipc_processing/ipc_error.h"
#include "ucm/ipc_processing/ipc_processing_shmem.h"
#include "ucm/ipc_processing/ipc_processing_socket.h"
#include "ucm/ipc_processing/lib/fun/string_view.h"
#include "ucm/ipc_processing/message_data.h"
#include "ucm/ipc_processing/message_processing.h"
#include "ucm/ipc_processing/processing_types.h"

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

/// @brief IPC server implementation
/// @tparam SIZE_MESSAGE_DATA The size of the message data
template <size_t SIZE_MESSAGE_DATA>
class IpcProcessingServer
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingServer,
                CTor_TEST_connect_error);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingServer, CTor_TEST_cfg_err);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingServer, CTor_TEST);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingServer, listen_no_init_success);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingServer, listen);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingServer, stop_listen);
    FRIEND_TEST(Test__ucm_lib_ipc__IpcProcessingServer, stop_listen_no_listen);
#endif

public:
    /// @brief Call back function type for transfer start
    using callback_transfer_start_type = std::function<bool(
        const DataFormat& data_format, const TransferType& transfer_type,
        const lib::fun::string_view& src, const lib::fun::string_view& dst)>;

    /// @brief Call back function type for transfer data
    using callback_transfer_data_type =
        std::function<bool(const lib::fun::ByteSpan& data)>;

    /// @brief Call back function type for transfer exit
    using callback_transfer_exit_type = std::function<bool()>;

    /// @brief IPC Server constructor
    /// @param callback_transfer_start The callback function for transfer start
    /// @param callback_transfer_data The callback function for transfer data
    /// @param callback_transfer_exit The callback function for transfer exit
    explicit IpcProcessingServer(
        callback_transfer_start_type&& callback_transfer_start,
        callback_transfer_data_type&& callback_transfer_data,
        callback_transfer_exit_type&& callback_transfer_exit) noexcept;

    IpcProcessingServer(IpcProcessingServer&&)                 = delete;
    IpcProcessingServer(IpcProcessingServer const&)            = delete;
    IpcProcessingServer& operator=(IpcProcessingServer&&)      = delete;
    IpcProcessingServer& operator=(IpcProcessingServer const&) = delete;

    /// @brief Destructor
    virtual ~IpcProcessingServer()                             = default;

    /// @brief Initializes the IPC server
    /// @param name_socket The name of the socket
    /// @param name_shmem The name of the shared memory
    /// @param mode The mode of the socket
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode init(const lib::fun::string_view& name_socket,
                       const lib::fun::string_view& name_shmem,
                       mode_t mode = MODE) noexcept;

    /// @brief IPC server listener function
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode listen() noexcept;

    /// @brief Stop listening
    void stop_listen() noexcept;

private:
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    static constexpr mode_t MODE = 432U;  ///< mode for pipc socket 0660

    // Callbacks
    callback_transfer_start_type callback_transfer_start_{};
    callback_transfer_data_type callback_transfer_data_{};
    callback_transfer_exit_type callback_transfer_exit_{};

    // IPC
    IpcProcessingSocket<MessageProcessing> socket_{};
    IpcProcessingShmem<MessageData<SIZE_MESSAGE_DATA>> shmem_{};

    std::atomic<bool> listen_{false};  ///< condition for listen loop
    IPC_ErrorCode init_success_{
        IPC_ErrorCode::
            kUcmsIpcNotInitialized};  ///< initialization was successfull
};

// static member initialization
template <size_t SIZE_MESSAGE_DATA>
constexpr mode_t IpcProcessingServer<SIZE_MESSAGE_DATA>::MODE;

// Function implementations

template <size_t SIZE_MESSAGE_DATA>
IpcProcessingServer<SIZE_MESSAGE_DATA>::IpcProcessingServer(
    callback_transfer_start_type&& callback_transfer_start,
    callback_transfer_data_type&& callback_transfer_data,
    callback_transfer_exit_type&& callback_transfer_exit) noexcept
    : callback_transfer_start_(std::move(callback_transfer_start))
    , callback_transfer_data_(std::move(callback_transfer_data))
    , callback_transfer_exit_(std::move(callback_transfer_exit))
{}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingServer<SIZE_MESSAGE_DATA>::init(
    const lib::fun::string_view& name_socket,
    const lib::fun::string_view& name_shmem, mode_t mode) noexcept
{
    // create singleton FlatCfg and parse the config file
    auto cfg_err =
        bosch::vrte::ucm::ipc_processing::FlatCfg::getInstance().parse();

    if (cfg_err != IPC_ErrorCode::kOk) {
        init_success_ = cfg_err;
    }
    else {
        // coverity[autosar_cpp14_a15_5_2_violation] #54822 - this warning comes from a library call
        auto err = socket_.server_connect(name_socket, mode);

        if (err == IPC_ErrorCode::kOk) {
            err = shmem_.init(name_shmem, mode_t{mode});
        }

        init_success_ = err;
    }

    return init_success_;
}

template <size_t SIZE_MESSAGE_DATA>
IPC_ErrorCode IpcProcessingServer<SIZE_MESSAGE_DATA>::listen() noexcept
{
    IPC_ErrorCode err{IPC_ErrorCode::kOk};

    if (init_success_ != IPC_ErrorCode::kOk) {
        listen_ = false;
        return init_success_;
    }

    listen_ = true;
    while (listen_) {
        MessageProcessing message;
        bool result{false};

        // coverity[autosar_cpp14_a15_5_2_violation] #54822 - this warning comes from a library call
        socket_.wait();
        err = socket_.tryReceive(message);
        if (err == IPC_ErrorCode::kOk) {
            if (message.action() == Action::kStartDataProcessing) {
                auto& data_msg = shmem_.get_data_msg();

                auto msg_variant{message.msg_variant()};
                auto msg{
                    ara::core::get<MessageProcessing::Msg_StartDataProcessing>(
                        msg_variant)};
                auto data_format{msg.data_format};
                auto transfer_type{msg.transfer_type};
                auto src = data_msg->data_src();
                auto dst = data_msg->data_dst();

                result   = callback_transfer_start_(data_format, transfer_type,
                                                    src, dst);
            }
            if (message.action() == Action::kTransferDataProcessing) {
                auto& data_msg = shmem_.get_data_msg();
                auto data      = data_msg->data_span();

                result         = callback_transfer_data_(data);
            }
            if (message.action() == Action::kExitDataProcessing) {
                result = callback_transfer_exit_();
            }

            // send result back
            message.result(result ? MessageProcessing::Result::kSuccess
                                  : MessageProcessing::Result::kFailure);
            err = socket_.trySend(message);
            if (err != IPC_ErrorCode::kOk) {
                listen_ = false;
            }
        }
    }

    return err;
}

template <size_t SIZE_MESSAGE_DATA>
void IpcProcessingServer<SIZE_MESSAGE_DATA>::stop_listen() noexcept
{
    if (listen_) {
        listen_ = false;
        // coverity[autosar_cpp14_a15_5_2_violation] #54822 - this warning comes from a library call
        socket_.notifySelf();
    }
}

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__IPC_PROCESSING_SERVER__H_
