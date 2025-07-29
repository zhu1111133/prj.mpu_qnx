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
#include "ara/core/string_view.h"
#include "core/ring_buffer.h"
#include "core/log_level_conversion.h"
#include "core/pool_allocator.h"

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
    void SetApid(ara::core::StringView apid, ara::core::StringView adesc) override;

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
    ara::log::internal::StringType ConvertTime(std::chrono::system_clock::time_point systemTime) const noexcept;

    /// @brief Parse A single verbose payload value
    /// This is used by the console adapter (StreamSink).
    /// @param[in]  msg LogMessageData
    /// @param[out] sz  Bytes consumed
    /// @return         Payload value string representation
    ara::log::internal::StringType ParseLogMessagePayloadValue(const LogMessageData& msg, size_t& sz) const noexcept;

    /// @brief Parse the name parameter of the log message string
    /// This is used by the console adapter (StreamSink).
    /// @param[in] msg         const reference to LogMessageData instance
    /// @param[in,out] msg_str reference to framed log string
    /// @param[in] arg_size    Bytes consumed
    /// @return                New calculated offset value
    size_t ParseLogMessagePayloadName(const LogMessageData& msg, ara::log::internal::SafeStringStream<char>& msg_str, size_t arg_size) const noexcept;

    /// @brief Parse A single verbose payload value (Payload DataType = Boolean)
    /// This is used by the console adapter (StreamSink).
    /// @param[in]  type Payload DataType
    /// @param[in]  msg  LogMessageData
    /// @param[out] sz   Bytes consumed
    /// @return          Payload value string representation
    ara::log::internal::StringType ParseLogMessagePayloadValueTypeBool(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept;

    /// @brief Parse A single verbose payload value (Payload DataType = String)
    /// This is used by the console adapter (StreamSink).
    /// @param[in]  type Payload DataType
    /// @param[in]  msg  LogMessageData
    /// @param[out] sz   Bytes consumed
    /// @return          Payload value string representation
    ara::log::internal::StringType ParseLogMessagePayloadValueTypeString(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept;

    /// @brief Parse A single verbose payload value (Payload DataType = RawData)
    /// This is used by the console adapter (StreamSink).
    /// @param[in]  type Payload DataType
    /// @param[in]  msg  LogMessageData
    /// @param[out] sz   Bytes consumed
    /// @return          Payload value string representation
    ara::log::internal::StringType ParseLogMessagePayloadValueTypeRawData(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept;

    /// @brief Parse A single verbose payload value(Payload DataType = Other/Valid Information)
    /// This is used by the console adapter (StreamSink).
    /// @param[in]  msg  LogMessageData
    /// @param[out] sz   Bytes consumed
    /// @param[out] unit Unit String
    /// @return          Payload value string representation
    ara::log::internal::StringType ParseLogMessagePayloadValueTypeOtherInfoValid(const LogMessageData& msg, size_t& sz, ara::log::internal::StringType& unit) const noexcept;

    /// @brief Parse A single verbose payload value (Payload DataType = unsigned integer)
    /// This is used by the console adapter (StreamSink).
    /// @param[in]  type Payload DataType
    /// @param[in]  msg  LogMessageData
    /// @param[out] sz   Bytes consumed
    /// @return          Payload value string representation
    ara::log::internal::StringType ParseLogMessagePayloadValueTypeUint(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept;

    /// @brief Parse A single verbose payload value(Payload DataType = signed integer)
    /// This is used by the console adapter (StreamSink).
    /// @param[in]  type Payload DataType
    /// @param[in]  msg  LogMessageData
    /// @param[out] sz   Bytes consumed
    /// @return          Payload value string representation
    ara::log::internal::StringType ParseLogMessagePayloadValueTypeSint(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept;

    /// @brief Parse A single verbose payload value(Payload DataType = floating point)
    /// This is used by the console adapter (StreamSink).
    /// @param[in]  type Payload DataType
    /// @param[in]  msg  LogMessageData
    /// @param[out] sz   Bytes consumed
    /// @return          Payload value string representation
    ara::log::internal::StringType ParseLogMessagePayloadValueTypeFloat(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept;

    /// @brief Parse log message payload
    /// @param[in] msg LogMessageData
    /// @return Parsed log message payload string
    ara::log::internal::StringType ParseLogMessagePayload(const LogMessageData& msg) const noexcept;

    /// @brief Parse log message payload Other
    /// @param[in] msg LogMessageData
    /// @return Parsed log message payload string
    ara::log::internal::StringType ParseLogMessagePayloadValueTypeOther(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept ;

    /// @brief Generate log message header string to console output format
    /// @param[in] apid APID to use in the console header
    /// @param[in] msg LogMessageData
    /// @return Console output header string
    ara::log::internal::StringType GenerateLogMessageHeader(ara::core::StringView appId, const LogMessageData& msg) const;

    /// @brief Generate log message string to console output format
    /// @param[in] apid APID to use in the console header
    /// @param[in] msg LogMessageData
    /// @return Console output string
    ara::log::internal::StringType GenerateLogMessageToConsole(ara::core::StringView appId, const LogMessageData& msg) const;
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_STREAM_SINK_H_
