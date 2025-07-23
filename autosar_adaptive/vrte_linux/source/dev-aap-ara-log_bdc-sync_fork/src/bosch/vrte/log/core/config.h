//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file config.h
/// @brief Hard code configuration for log
//==============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_CONFIG_H_
#define BOSCH_VRTE_LOG_CORE_CONFIG_H_

#include <chrono>

#include "ara/core/string.h"
#include "ara/log/common.h"

namespace bosch {
namespace vrte {
namespace log {

static constexpr bool kLogDefaultChannelNonVerboseMode = false;
static constexpr std::int32_t kLogDefaultChannelSessionId = 12345;
static constexpr ara::log::LogLevel kLogDefaultChannelLogLevel = ara::log::LogLevel::kWarn;
static const ara::core::String kLogDefaultChannelContextId = "XXXC";
static const ara::core::String kLogDefaultChannelContextDescription = "ERROR: Unconfigured log channel";
static constexpr ara::log::LogMode kLogDefaultChannelLogMode = ara::log::LogMode::kConsole;
static constexpr bool kLogDefaultDisableLogging = false;
static constexpr std::uint32_t kLogDefaultLibQueueSize = ara::log::kRingbufferDefaultSize;
static const ara::core::String kLogDefaultApplicationId = "XXXA";
static const ara::core::String kLogDefaultApplicationDescription = "ERROR: Unconfigured application";

static constexpr unsigned int kExpectedContexts = 20U;
// static constexpr char *kInternCtxId = "INTM";  // Currently not used

/// This will be set as a thread name and should be at most 16 characters
static const ara::core::String kLogReceiverThreadName = "RbLogControl";

///  This is default waiting time for re-connection for registering an application.
static constexpr std::uint16_t fifo_wait_millisec_ = 500U;
#ifndef DLT_USER_IPC_PATH
#define DLT_USER_IPC_PATH "/tmp"
// Cannot print error because it would generate an astree warning :(
// #error "DLT_USER_IPC_PATH should be defined here. Are you not using cmake?"
#endif
static ara::core::String kLogIPCBasePath = DLT_USER_IPC_PATH;

/// Wait for non-blocking EAGAIN handling (data should be available shortly)
static constexpr std::chrono::milliseconds kLogUserFifoAgainWait{100};

/// Wait to check the non-blocking user fifo for new data
static constexpr std::chrono::milliseconds kLogUserFifoLoopWait{200};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_CONFIG_H_
