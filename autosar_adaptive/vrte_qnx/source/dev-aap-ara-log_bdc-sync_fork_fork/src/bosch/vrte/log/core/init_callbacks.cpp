//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

/// @file     init_callbacks.cpp
/// @brief    ara::core Initialize/De-initialize callback definitions.
//====================================================================

#include <ara/core/initialization.h>
#include <ara/core/map.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <dlt/dlt_user_shared_cfg.h>

#include <sstream>

#include "core/config.h"
#include "core/consumer_thread.h"
#include "core/log_level_change_handler.h"
#include "core/log_level_conversion.h"
#include "core/log_manager.h"
#include "core/log_state_change_handler.h"
#include "core/receiver_thread.h"
#include "ipc/fifo_transport.h"
#include "ipc/message_dispatcher.h"

using bosch::vrte::log::ConsumerThread;
using bosch::vrte::log::ILogConsumer;
using bosch::vrte::log::ILogManager;
using bosch::vrte::log::ILogSink;
using bosch::vrte::log::IMessageDispatcher;
using bosch::vrte::log::IMessageHandler;
using bosch::vrte::log::core::ILogReceiver;
using bosch::vrte::log::core::LogLevelChangeHandler;
using bosch::vrte::log::core::LogStateChangeHandler;
using bosch::vrte::log::core::ReceiverThread;
using bosch::vrte::log::dlt::FifoTransport;
using bosch::vrte::log::dlt::ILogTransportAppCtrl;
using bosch::vrte::log::dlt::ILogTransportLogMsg;
using bosch::vrte::log::dlt::MessageDispatcher;

/// @brief Create and hook up all parts for the receiver thread
///
/// This includes the receiver, control fifo, dispatcher and the
/// message handlers. More information is in the detailed design
/// section about log message processing.
static std::unique_ptr<ILogReceiver> create_receiver(ILogManager *lm) {
    auto receiver = std::make_unique<ReceiverThread>();

    // build user control fifo path
    std::stringstream ss{};
    ss << bosch::vrte::log::kLogIPCBasePath << "/dlt" << getpid();
    std::unique_ptr<ILogTransportAppCtrl> transport = std::make_unique<FifoTransport>(ss.str());

    // coverity[autosar_cpp14_a18_5_8_violation] "receiver->SetControlDispatcher" already take care of pointer ownership management.
    std::unique_ptr<IMessageDispatcher> dispatcher = std::make_unique<MessageDispatcher>();
    std::unique_ptr<IMessageHandler> llc_handler = std::make_unique<LogLevelChangeHandler>(*lm);
    std::unique_ptr<IMessageHandler> lsc_handler = std::make_unique<LogStateChangeHandler>(*lm);

    // Register handler functions to process DLT log-level/state change control injection commands
    dispatcher->RegisterHandler(U16(DLT_USER_MESSAGE_LOG_LEVEL), std::move(llc_handler));
    dispatcher->RegisterHandler(U16(DLT_USER_MESSAGE_LOG_STATE), std::move(lsc_handler));
    receiver->SetControlTransport(transport);
    receiver->SetControlDispatcher(dispatcher);

    return receiver;
}

/**
 * This function will read the env variable DLT_PIPE_DIR and set the base directory
 * for all log IPC files as this value through bosch::vrte::log::kLogIPCBasePath.
 * If DLT_PIPE_DIR is not set, kLogIPCBasePath defaults to "/tmp".
 **/
void get_env_ipc_path() {
    ara::core::StringView envIpcPath = getenv("DLT_PIPE_DIR");
    if (!envIpcPath.empty()) {
        bosch::vrte::log::kLogIPCBasePath = envIpcPath;
        INFO_LOG("DLT_PIPE_DIR is exported as = " << envIpcPath);
    } else {
        INFO_LOG("DLT_PIPE_DIR is not exported, using default as = " << bosch::vrte::log::kLogIPCBasePath);
    }
}

/*
 * This function will be called by ara::core::Initialize(), if it is part of a loaded
 * shared library. The feature set contains already loaded initialization features.
 */
extern "C" void ara_core_fcinit(ara::core::Vector<ara::core::String> *features,
                                ara::core::Result<ara::core::InitializationStatus> *result) {
    if ((features == nullptr) || (result == nullptr)) {
        ara::core::Abort("[ARA::LOG][LIB] Initialization Error: Either the ptr to the Feature vector or Result is nullptr!");
    }

    auto &lm = bosch::vrte::log::GetLogManager();

    ara::log::internal::GetLogLevelNameMap<DltLogLevelType>();
    ara::log::internal::GetLogLevelNameMap<LogLevel>();
    ara::log::internal::GetLogLevelConversionMap<DltLogLevelType>();
    ara::log::internal::GetLogLevelConversionMap<ara::log::internal::FlatcfgLogLevel>();

    // coverity[autosar_cpp14_a18_5_8_violation] "lm.AddLogConsumer" already take care of pointer ownership management.
    std::unique_ptr<ILogConsumer> consumer = std::make_unique<ConsumerThread>();

    // build user control fifo path
    if (lm.IsDLTDUsed()) {
        std::stringstream ss{};
        get_env_ipc_path();
        ss << bosch::vrte::log::kLogIPCBasePath << "/dlt";
        std::shared_ptr<ILogTransportLogMsg> transport = std::make_unique<FifoTransport>(ss.str(), false);
        consumer->SetLogMsgTransport(transport);  // NOTE: when no transport is created, log works normally. Few checks
                                                  // for transport existence are added in RemoteSink
        auto receiver = create_receiver(&lm);
        lm.AddLogReceiver(std::move(receiver));
    }

    lm.AddLogConsumer(std::move(consumer));
    lm.Initialize();

    (void)features->push_back(ara::core::String("librb-aralog_logging"));

    *result = ara::core::Result<ara::core::InitializationStatus>{ara::core::InitializationStatus::DONE};
}

/*
 * Deinitialization functions are invoked in the reverse order,
 * that the inititialization functions returned DONE.
 */
extern "C" void ara_core_fcdeinit(ara::core::Result<void> *result) {
    if (result == nullptr) {
        std::cerr << "[ARA::LOG][LIB] Deinitialization Error: Result is nullptr!" << std::endl;
        return;
    }
    auto &lm = bosch::vrte::log::GetLogManager();

    lm.Deinitialize();

    *result = ara::core::Result<void>{};
}
