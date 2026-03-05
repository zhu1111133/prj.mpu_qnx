//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2021-2025] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
//
/// @file common.h
/// @brief This file contains common types definitions for the logging API.
///
/// @attention Due to limitation of the C++ language, some internal implementation
/// (e.g. the function bodies) are coded directly into this header file.
/// Such code is NOT meant to be used or referred to by a user directly,
/// and is subject to CHANGE WITHOUT NOTICE.
/// Therefore DO NOT DEPEND ON any implementation details!
//==============================================================================
#ifndef ARA_LOG_COMMON_H_
#define ARA_LOG_COMMON_H_

#if defined(__QNX__) && __QNX__ >= 800 && !defined(__clang__)
// Remove this diagnostic push and perform a new check as soon as a QNX fix is available (see WI 86422).
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "Can be removed as soon as a QNX fix is available (see WI 86422)", true_no_defect) */
#pragma GCC diagnostic push 
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#endif 
#include <iostream>
#include <functional>
#include <memory>
#include <ratio>
#include <string>
#include <type_traits>
#if defined(__QNX__) && __QNX__ >= 800 && !defined(__clang__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "Can be removed as soon as a QNX fix is available (see WI 86422)", true_no_defect) */
#pragma GCC diagnostic pop
#endif 

namespace ara {
namespace log {

/**
 * @defgroup common Common Types
 * @brief Common type definitions for the logging API.
 */

/// @addtogroup common
/// @{

/**
 * @brief Log levels, in decreasing order of severity.
 *
 * Maps one-by-one to the values from DltLogLevelType.
 * @sa <dlt/dlt_types.h>
 *
 */
/// @traceid{SWS_LOG_00018}
enum class LogLevel : std::uint8_t {
    kOff = 0x00,     ///< No logging
    kFatal = 0x01,   ///< Fatal error, not recoverable
    kError = 0x02,   ///< Error with impact to correct functionality
    kWarn = 0x03,    ///< Warning if correct behavior cannot be ensured
    kInfo = 0x04,    ///< Informational, providing high level understanding
    kDebug = 0x05,   ///< Detailed information for programmers
    kVerbose = 0x06  ///< Extra-verbose debug messages (highest grade of information)
};

/**
 * @brief Log mode. Flags, used to configure the sink for log messages.
 * @note In order to combine flags, the logical OR and AND operators need to be provided for this type.
 *
 */
/// @traceid{SWS_LOG_00019}
#ifdef AR_24_11
enum class [[deprecated("Deprecated in AR24-11")]] LogMode : std::uint8_t {
#else
enum class LogMode : std::uint8_t {
#endif  // AR_24_11
    kRemote = 0x01,  ///< Forward logs to DLT-Daemon, connected to a DLT-Client application
    kFile = 0x02,    ///< Save logs to a file on the target file-system, via DLT-Daemon
    kConsole = 0x04  ///< Forward logs to console
};


/**
 * Client state representing the connection state of an external client.
 */
/// @traceid{SWS_LOG_00098}
enum class ClientState : std::int8_t {
    kUnknown = -1,  //< DLT back-end not up and running yet, state cannot be determined
    kNotConnected,  //< No remote client detected
    kConnected      //< Remote client is connected
};

/// @brief Maximum log message buffer size, in bytes
static constexpr std::uint16_t kLogBufMaxMsgSize = 300U;

/// @brief Default ara-log library ring-buffer size, in bytes
static constexpr std::uint32_t kRingbufferDefaultSize = 50000U;

/// @brief Callback to be invoked whenever the connection state changes
using ConnectionStateHandler = std::function<void(ara::log::ClientState)>;

/// @struct LogChannelLevel
/// @brief Structure representing the log levels for console and remote for a LogChannel
///
/// This structure is used to store the log levels for console and remote. The default value for console
/// is set to ara::log::LogLevel::kWarn and the default value for remote is set to ara::log::LogLevel::kOff
struct LogChannelLevel {
    ara::log::LogLevel console = ara::log::LogLevel::kWarn;
    ara::log::LogLevel remote = ara::log::LogLevel::kOff;
    ara::log::LogLevel file = ara::log::LogLevel::kOff;
};

/// @}
} /* namespace log */
} /* namespace ara */

#endif  // ARA_LOG_COMMON_H_
