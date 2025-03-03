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
/// @file     stream_sink.h
/// @brief    Forwards log messages to an output stream
//=============================================================================
#ifndef BOSCH_VRTE_LOG_CORE_STREAM_SINK_H_
#define BOSCH_VRTE_LOG_CORE_STREAM_SINK_H_

#include <memory>
#include <ostream>
#include <string>

#include "ara/core/string.h"
#include "core/ring_buffer.h"
#include "core/log_level_conversion.h"
#include "i_log_sink.h"

namespace bosch {
namespace vrte {
namespace log {

/// @brief LogSink that sendMessages messages to an ostream
///
/// This could be used to print messages to the console when constructed with
/// std::cout or std::cerr or in conjunction with a file stream.
class StreamSink final : public ILogSink {
   public:
    /// @brief Decorator constructor
    /// @param[in] os output stream for log writing
    /// @param[in] apid APID to use in the console header
    StreamSink(std::ostream& os, std::string apid = "DUMY");

    /// @brief Process Log Message
    /// This will be most likely be called by the consumer thread after
    /// dequeing from the ringbuffer in the LogManager
    /// @param[in] log_message LogMessageData
    void SendMessage(const LogMessageData& msg) noexcept override;

    /// @brief Set APID
    /// This is needed because CreateLogger can be called before Initialize
    /// @param[in] APID
    void SetApid(ara::core::String apid, ara::core::String adesc) override;

   private:
    /// @brief Output stream
    /// This could be any ostream, like std::cout, std::cerr of an
    /// std::ofstream.
    /// The buffer should be configured appropriately and exceptions should not
    /// be enabled on it.
    std::ostream os_;

    /// @brief APID used to generate the console log header
    std::string apid_;

    /// @brief Convert a time from monotonic clock to 0.1 milliseconds
    /// @param[in] steadyTime A time point representing the current point in time from monotonic clock
    /// @return Timestamp in 0.1 milliseconds
    std::uint32_t ConvertTimestamp(std::chrono::steady_clock::time_point steadyTime) const noexcept;

    /// @brief Convert a time from realtime wall clock to string
    /// @param[in] systemTime A time point representing the current point in time from realtime wall clock
    /// @return Time in string format
    std::string ConvertTime(std::chrono::system_clock::time_point systemTime) const noexcept;

    /// @brief Parse A single verbose payload value
    /// This is used by the console adapter (StreamSink).
    /// @param[in]  data    Points to payload value start (type_info)
    /// @param[out] sz      Bytes consumed
    /// @return             Payload value string representation
    std::string ParseLogMessagePayloadValue(const char* data, size_t& sz) const noexcept;

    /// @brief Parse log message payload
    /// @param[in] msg LogMessageData
    /// @return Parsed log message payload string
    std::string ParseLogMessagePayload(const LogMessageData& msg) const noexcept;

    /// @brief Generate log message header string to console output format
    /// @param[in] apid APID to use in the console header
    /// @param[in] msg LogMessageData
    /// @return Console output header string
    std::string GenerateLogMessageHeader(std::string appId, const LogMessageData& msg) const;

    /// @brief Generate log message string to console output format
    /// @param[in] apid APID to use in the console header
    /// @param[in] msg LogMessageData
    /// @return Console output string
    std::string GenerateLogMessageToConsole(std::string appId, const LogMessageData& msg) const;
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_STREAM_SINK_H_
