//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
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

#include <bitset>
#include <chrono>
#include <cstring>
#include <iomanip>
#include <sstream>

#include "ara/log/common.h"
#include "dlt/dlt_msg_hdr.h"
#include "i_log_channel.h"

namespace bosch {
namespace vrte {
namespace log {

/// @class LogMessageData structure
class LogMessageData {
   public:
    ILogChannel *logger_;                       // Logger object
    DltLogLevelType log_level_;                  // DltLogLevelType
    char buffer_[ara::log::kLogBufMaxMsgSize];  // Buffer for one log message payload
    size_t buf_size_;                            // Buffer size
    std::uint8_t mcnt_;
    std::uint8_t args_num_;  // Number of arguments
    std::chrono::steady_clock::time_point
        steady_time_;  // A time point representing the current point in time from monotonic clock
    std::chrono::system_clock::time_point
        system_time_;  // A time point representing the current point in time from realtime wall clock

    /// @brief Set log message data
    /// @param[in] logger Logger object
    /// @param[in] logLevel log level
    /// @param[in] buffer Buffer for one log message payload
    /// @param[in] bufSize Buffer size
    /// @param[in] argsNum Number of arguments
    /// @param[in] steadyTime A time point representing the current point in time from monotonic clock
    /// @param[in] systemTime A time point representing the current point in time from realtime wall clock
    // RULECHECKER_comment(1, 1, check_max_parameters, "It's intentional because the value should not be set in other classes.", true)
    void SetLogMessageData(ILogChannel *logger, DltLogLevelType logLevel, char *buffer, size_t bufSize,
                           std::uint8_t argsNum, std::chrono::steady_clock::time_point steadyTime,
                           std::chrono::system_clock::time_point systemTime) {
        this->logger_ = logger;
        this->log_level_ = logLevel;

        size_t bytes_to_copy = std::min(static_cast<size_t>(ara::log::kLogBufMaxMsgSize), bufSize);
        if (buffer != nullptr) {
            std::memcpy(this->buffer_, buffer, bytes_to_copy);
        }

        this->buf_size_ = bytes_to_copy;
        this->args_num_ = argsNum;
        this->steady_time_ = steadyTime;
        this->system_time_ = systemTime;
    }
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_MESSAGE_DATA_H_
