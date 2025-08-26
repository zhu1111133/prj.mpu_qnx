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

/// @file config.h
/// @brief Default configuration values for LOG.
//==============================================

#ifndef BOSCH_VRTE_LOG_CORE_CONFIG_H_
#define BOSCH_VRTE_LOG_CORE_CONFIG_H_

#include <chrono>

#include "ara/core/string.h"
#include "ara/log/common.h"

namespace bosch {
namespace vrte {
namespace log {

// This variable is used to enable/disable DLT NonVerbose mode (not supported)
static constexpr bool kLogDefaultChannelNonVerboseMode = false;

// Session ID (= user process PID) support is currently not available, and is hence hardcoded
static constexpr std::int32_t kLogDefaultChannelSessionId = 12345;

// Denotes the default loglevel to be used if configured wrongly or left empty in arxml by users
static constexpr ara::log::LogLevel kLogDefaultChannelLogLevel = ara::log::LogLevel::kWarn;

// Default Context ID, that is used when this parameter is not configured by users in arxml
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "static variable is declared as const, enforcing constant-initialization by the compiler.", true)
static const ara::core::StringView kLogDefaultChannelContextId = "XXXC";

// Default Context description, that is used when this parameter is not configured by users in arxml
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "static variable is declared as const, enforcing constant-initialization by the compiler.", true)
static const ara::core::StringView kLogDefaultChannelContextDescription = "WARN: Logger Context is not fully configured, using defaults!";

// Default log output destination used when no logmode is configured by users in arxml (= Console only)
static constexpr ara::log::LogMode kLogDefaultChannelLogMode = ara::log::LogMode::kConsole;

// This variable is used to enable/disable logging based on the user configuration SDG read in from arxml
static constexpr bool kLogDefaultDisableLogging = false;

// This variable is used to set the ara-log library ringbuffer size based on the user configuration SDG read in from arxml
static constexpr std::uint32_t kLogDefaultLibQueueSize = ara::log::kRingbufferDefaultSize;

// Default Application ID, that is used when this parameter is not configured by users in arxml
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "static variable is declared as const, enforcing constant-initialization by the compiler.", true)
static const ara::core::StringView kLogDefaultApplicationId = "XXXA";

// Default Application description, that is used when this parameter is not configured by users in arxml
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "static variable is declared as const, enforcing constant-initialization by the compiler.", true)
static const ara::core::StringView kLogDefaultApplicationDescription = "WARN: Application LOG parameters not fully configured, using defaults!";

// Maximum number of Logger context objects supported within a single process context (= 20 contexts)
static constexpr unsigned int kExpectedContexts = 20U;

// Internal logging context meant for log messages arising from the ara-log library code itself. Currently not used.
// static constexpr char *kInternCtxId = "INTM";

/// This will be set as a thread name and should be at most 16 characters
// RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "static variable is declared as const, enforcing constant-initialization by the compiler.", true)
// coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
static const ara::core::StringView kLogReceiverThreadName = "RbLogControl";

///  This is default waiting time for re-connection for registering an application.
// coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
static constexpr std::uint16_t fifo_wait_millisec_{500U};

#ifndef DLT_USER_IPC_PATH
#define DLT_USER_IPC_PATH "/tmp"
// Cannot print error because it would generate an astree warning :(
// #error "DLT_USER_IPC_PATH should be defined here. Are you not using CMake?"
#endif

extern ara::core::String kLogIPCBasePath;

/// Wait for non-blocking EAGAIN handling (data should be available shortly)
// coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
static constexpr std::chrono::milliseconds kLogUserFifoAgainWait{100};

/// Wait to check the non-blocking user fifo for new data
// coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
static constexpr std::chrono::milliseconds kLogUserFifoLoopWait{200};

// clang-format off
// Required memory capacity size in bytes for safe memory resource - 100 * 1024 = 100 KB [See AZB #63192]
// coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
static constexpr std::size_t MP_CAP{102400UL};
// clang-format on

// Maximum size of the log injection message
// sizeof(struct DltUserHeader) + max (struct DltUserControlMsgLogLevel or struct DltUserControlMsgLogState)
// ("DUH\x01" 4byte+ID 4 byte) + max (8 or 1) = 16 byte
// Doubled to be on the safe side
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
static constexpr std::size_t kLogInjectionMsgMaxSize{32UL};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_CONFIG_H_
