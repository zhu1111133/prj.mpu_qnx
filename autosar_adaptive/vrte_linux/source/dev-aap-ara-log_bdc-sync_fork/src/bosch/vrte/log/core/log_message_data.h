//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     log_message_data.h
/// @brief    LogMessageData structure
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_LOG_MESSAGE_DATA_H_
#define BOSCH_VRTE_LOG_CORE_LOG_MESSAGE_DATA_H_

#include <dlt/dlt.h>

#include <bitset>
#include <chrono>
#include <cstring>
#include <iomanip>
#include <sstream>

#include "ara/log/common.h"
#include "i_log_channel.h"

namespace bosch {
namespace vrte {
namespace log {

/// @class LogMessageData structure
class LogMessageData {
   public:
    ILogChannel *logger;                       // Logger object
    DltLogLevelType logLevel;                  // DltLogLevelType
    char buffer[ara::log::kLogBufMaxMsgSize];  // Buffer for one log message payload
    size_t bufSize;                            // Buffer size
    std::uint8_t mcnt;
    std::int32_t argsNum;  // Number of arguments
    std::chrono::steady_clock::time_point
        steadyTime;  // A time point representing the current point in time from monotonic clock
    std::chrono::system_clock::time_point
        systemTime;  // A time point representing the current point in time from realtime wall clock

    /// @brief Set log message data
    /// @param[in] logger Logger object
    /// @param[in] logLevel log level
    /// @param[in] buffer Buffer for one log message payload
    /// @param[in] bufSize Buffer size
    /// @param[in] argsNum Number of arguments
    /// @param[in] steadyTime A time point representing the current point in time from monotonic clock
    /// @param[in] systemTime A time point representing the current point in time from realtime wall clock
    void SetLogMessageData(ILogChannel *logger, DltLogLevelType logLevel, char *buffer, size_t bufSize,
                           std::int32_t argsNum, std::chrono::steady_clock::time_point steadyTime,
                           std::chrono::system_clock::time_point systemTime) {
        this->logger = logger;
        this->logLevel = logLevel;

        size_t bytes_to_copy = std::min(ara::log::kLogBufMaxMsgSize, bufSize);
        if (buffer != nullptr) {
            (void)std::memcpy(this->buffer, buffer, bytes_to_copy);
        }

        this->bufSize = bytes_to_copy;
        this->argsNum = argsNum;
        this->steadyTime = steadyTime;
        this->systemTime = systemTime;
    }
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_MESSAGE_DATA_H_
