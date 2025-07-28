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
/// @file     stream_sink.cpp
/// @brief    Forwards log messages to an output stream.
//======================================================

#include "core/stream_sink.h"

#include <string>

#include "core/utility.h"

namespace bosch {
namespace vrte {
namespace log {

StreamSink::StreamSink(std::ostream& os, std::string apid) : ILogSink(), os_{os.rdbuf()}, apid_{apid} {
}

void StreamSink::SendMessage(const LogMessageData& msg) noexcept {
    bool msg_disabled_console =
        (static_cast<std::uint8_t>(msg.log_level_) > static_cast<std::uint8_t>(msg.logger_->GetConsoleLogLevel()));
    if (msg_disabled_console) {
        return;
    }

    os_ << GenerateLogMessageToConsole(apid_, msg) << '\n';
}

void StreamSink::SetApid(ara::core::StringView apid, ara::core::StringView adesc) {
    apid_ = apid.data();
    (void)adesc;
}

std::uint32_t StreamSink::ConvertTimestamp(std::chrono::steady_clock::time_point steadyTime) const noexcept {
    auto now_us = std::chrono::time_point_cast<std::chrono::microseconds>(steadyTime);
    unsigned long tmp_val{static_cast<unsigned long>(now_us.time_since_epoch().count() / 100)};
    // coverity[autosar_cpp14_a4_7_1_violation] The lower 32 bits of the 64 bits are intentionally extracted. No data loss due to data conversion.
    std::uint32_t ret_val = static_cast<std::uint32_t>(std::numeric_limits<std::uint32_t>::max() & tmp_val);
    return ret_val;
}

ara::log::internal::StringType StreamSink::ConvertTime(std::chrono::system_clock::time_point systemTime) const noexcept {
    std::time_t now = std::chrono::system_clock::to_time_t(systemTime);
    auto now_tp = std::chrono::system_clock::from_time_t(now);
    auto diff_ms = std::chrono::duration_cast<std::chrono::microseconds>(systemTime - now_tp);

    ara::log::internal::SafeStringStream<char> ss{};
    // coverity[cert_err33_c_violation] The current time will not wrap in the foreseeable future.
    ss << std::put_time(std::gmtime(&now), "%Y/%m/%d %H:%M:%S.");
    ss << std::setw(6) << std::setfill('0') << diff_ms.count();
    return ss.str();
}

size_t StreamSink::ParseLogMessagePayloadName(const LogMessageData& msg, ara::log::internal::SafeStringStream<char>& msg_str, size_t arg_size) const noexcept {
    size_t new_off = arg_size;
    std::uint16_t name_size = 0U;
    std::memcpy(&name_size, &(msg.buffer_[new_off]), sizeof(std::uint16_t));

    // off is always under kLogBufMaxMsgSize:300.
    // coverity[autosar_cpp14_a4_7_1_violation] new_off + 2U never wraps by design.
    new_off += 2U;
    size_t actual_size {strnlen(&(msg.buffer_[new_off]), name_size)};
    // strnlen result doesn't count null termination. Hence 1U is added to actual_size.
    if ((actual_size > 0U) && ((actual_size + 1U) == name_size)) {
        auto name = &(msg.buffer_[new_off]);
        // off is always under kLogBufMaxMsgSize:300.
        // coverity[autosar_cpp14_a4_7_1_violation] new_off += name_size never wraps by design.
        new_off += name_size;
        msg_str << ara::log::internal::StringType(name) << ":";
    }
    return new_off;
}

ara::log::internal::StringType StreamSink::ParseLogMessagePayloadValueTypeBool(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept {
    ara::log::internal::SafeStringStream<char> ss{};
    size_t off = sz;

    if (type & U16(DLT_TYPE_INFO_VARI)) {
        off = ParseLogMessagePayloadName(msg, ss, off);
    }

    std::uint8_t v = 0U;
    std::memcpy(&v, &(msg.buffer_[off]), sizeof(std::uint8_t));
    // off is always under kLogBufMaxMsgSize:300.
    // coverity[autosar_cpp14_a4_7_1_violation] off + 1U never wraps by design.
    off += 1U;
    sz = off;
    ss << ara::log::internal::to_string(static_cast<int>(v));
    return ss.str();
}

ara::log::internal::StringType StreamSink::ParseLogMessagePayloadValueTypeString(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept {
    ara::log::internal::SafeStringStream<char> ss{};
    size_t off = sz;

    if ((type & U16(DLT_TYPE_INFO_SCOD)) == U16(DLT_SCOD_UTF8)) {
        std::uint16_t len = 0U;
        std::memcpy(&len, &(msg.buffer_[off]), sizeof(std::uint16_t));
        // off is always under kLogBufMaxMsgSize:300.
        // coverity[autosar_cpp14_a4_7_1_violation] off += sizeof(std::uint16_t) never wraps by design.
        off += sizeof(std::uint16_t);
        if (type & U16(DLT_TYPE_INFO_VARI)) {
            off = ParseLogMessagePayloadName(msg, ss, off);
        }

        auto v = &(msg.buffer_[off]);
        // off is always under kLogBufMaxMsgSize:300.
        // len is Max sizeof(uint16_t)bytes.
        // coverity[autosar_cpp14_a4_7_1_violation] off += len never wraps by design.
        off += len;
        sz = off;
        ss << v;
    }
    return ss.str();
}

ara::log::internal::StringType StreamSink::ParseLogMessagePayloadValueTypeRawData(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept {
    ara::log::internal::SafeStringStream<char> ss{};
    size_t off = sz;
    std::uint16_t len = 0U;
    std::memcpy(&len, &(msg.buffer_[off]), sizeof(std::uint16_t));

    // off is always under sizeof(uint32_t) & always under kLogBufMaxMsgSize:300.
    // coverity[autosar_cpp14_a4_7_1_violation] off += sizeof(std::uint16_t) never wraps by design.
    off += sizeof(std::uint16_t);
    if (type & U16(DLT_TYPE_INFO_VARI)) {
        off = ParseLogMessagePayloadName(msg, ss, off);
    }

    char v[ara::log::kLogBufMaxMsgSize];
    (void)std::memset(v, 0 , len);
    std::memcpy(&(v[0]), &(msg.buffer_[off]), len);

    // off is always under kLogBufMaxMsgSize:300.
    // len is Max sizeof(uint16_t)bytes.
    // coverity[autosar_cpp14_a4_7_1_violation] off += len never wraps by design.
    off += len;
    sz = off;
    if (len > 0U) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (static_cast<std::uint32_t>(v[0]) & 0xffU);
    }
    for (size_t i = 1U; i < len; i++) {
        ss << "'" << std::setw(2) << std::setfill('0') << (static_cast<std::uint32_t>(v[i]) & 0xffU);
    }
    return ss.str();
}

ara::log::internal::StringType StreamSink::ParseLogMessagePayloadValueTypeOtherInfoValid(const LogMessageData& msg, size_t& sz, ara::log::internal::StringType& unit) const noexcept {
    ara::log::internal::SafeStringStream<char> ss{};
    size_t off {sz};

    std::uint16_t name_size = 0U;
    std::memcpy(&name_size, &(msg.buffer_[off]), sizeof(std::uint16_t));
    // off is always under kLogBufMaxMsgSize:300.
    // coverity[autosar_cpp14_a4_7_1_violation] off += 2U never wraps by design.
    off += 2U;
    std::uint16_t unit_size = 0U;
    std::memcpy(&unit_size, &(msg.buffer_[off]), sizeof(std::uint16_t));
    // coverity[autosar_cpp14_a4_7_1_violation] off += 2U never wraps by design.
    off += 2U;
    std::uint64_t actual_size{strnlen(&(msg.buffer_[off]), name_size)};
    // strnlen result doesn't count null termination. Hence 1U is added to actual_size.
    if ((actual_size > 0U) && ((actual_size + 1U) == name_size)) {
        auto name {&(msg.buffer_[off])};
        // off is always under kLogBufMaxMsgSize:300.
        // name_size is Max sizeof(uint16_t)bytes.
        // coverity[autosar_cpp14_a4_7_1_violation] off += name_size never wraps by design.
        off += name_size;
        ss << ara::log::internal::StringType(name) << ":";
    }
    actual_size = strnlen(&(msg.buffer_[off]), unit_size);
    // strnlen result doesn't count null termination. Hence 1U is added to actual_size.
    if ((actual_size > 0U) && ((actual_size + 1U) == unit_size)) {
        unit = ara::log::internal::StringType(&(msg.buffer_[off]));
        // off is always under kLogBufMaxMsgSize:300.
        // unit_size is Max sizeof(uint16_t)bytes.
        // coverity[autosar_cpp14_a4_7_1_violation] off += unit_size never wraps by design.
        off += unit_size;
    }
    sz = off;
    return ss.str();
}

ara::log::internal::StringType StreamSink::ParseLogMessagePayloadValueTypeUint(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept {
    ara::log::internal::SafeStringStream<char> ss{};
    size_t off = sz;

    if ((type & U16(DLT_TYPE_INFO_SCOD)) == U16(DLT_SCOD_HEX)) {
        ss << "0x" << std::hex << std::setfill('0');
        switch (type & U16(DLT_TYPE_INFO_TYLE)) {
            case U16(DLT_TYLE_8BIT):
                ss << std::setw(2);
                break;
            case U16(DLT_TYLE_16BIT):
                ss << std::setw(4);
                break;
            case U16(DLT_TYLE_32BIT):
                ss << std::setw(8);
                break;
            case U16(DLT_TYLE_64BIT):
                ss << std::setw(16);
                break;
            case U16(DLT_TYLE_128BIT):
                ss << std::setw(32);
                break;
            default:
                ss << std::setw(1);
        }
    }

    if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_8BIT)) {
        std::uint8_t v8 = 0U;
        std::memcpy(&v8, &(msg.buffer_[off]), sizeof(std::uint8_t));
        // off is always under kLogBufMaxMsgSize:300.
        // coverity[autosar_cpp14_a4_7_1_violation] off += sizeof(std::uint8_t) never wraps by design.
        off += sizeof(std::uint8_t);
        unsigned int v = static_cast<unsigned int>(
            static_cast<std::uint32_t>(v8) & 0xffU);  // to prevent std::uint8_t to be interpreted as a char

        if ((type & U16(DLT_TYPE_INFO_SCOD)) == U16(DLT_SCOD_BIN)) {
            std::bitset<4> b0l{(v >> 0U) & 0xfU};
            std::bitset<4> b0h{(v >> 4U) & 0xfU};
            ss << "0b" << b0h << " " << b0l;
        } else {
            ss << v;
        }
    } else if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_16BIT)) {
        std::uint16_t v = 0U;
        std::memcpy(&v, &(msg.buffer_[off]), sizeof(std::uint16_t));
        // off is always under kLogBufMaxMsgSize:300.
        // coverity[autosar_cpp14_a4_7_1_violation] off += sizeof(std::uint16_t) never wraps by design.
        off += sizeof(std::uint16_t);
        if ((type & U16(DLT_TYPE_INFO_SCOD)) == U16(DLT_SCOD_BIN)) {
            std::bitset<4> b1l{(v >> 0U) & 0xfU};
            std::bitset<4> b1h{(v >> 4U) & 0xfU};
            std::bitset<4> b0l{(v >> 8U) & 0xfU};
            std::bitset<4> b0h{(v >> 12U) & 0xfU};
            ss << "0b" << b0h << " " << b0l << " " << b1h << " " << b1l;
        } else {
            ss << v;
        }
    } else if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_32BIT)) {
        std::uint32_t v = 0U;
        std::memcpy(&v, &(msg.buffer_[off]), sizeof(std::uint32_t));
        // off is always under kLogBufMaxMsgSize:300.
        // coverity[autosar_cpp14_a4_7_1_violation] off += sizeof(std::uint32_t) never wraps by design.
        off += sizeof(std::uint32_t);
        ss << v;
    } else if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_64BIT)) {
        std::uint64_t v = 0U;
        std::memcpy(&v, &(msg.buffer_[off]), sizeof(std::uint64_t));
        // off is always under kLogBufMaxMsgSize:300.
        // coverity[autosar_cpp14_a4_7_1_violation] off += sizeof(std::uint64_t) never wraps by design.
        off += sizeof(std::uint64_t);
        ss << v;
    }
    sz = off;
    return ss.str();
}

ara::log::internal::StringType StreamSink::ParseLogMessagePayloadValueTypeSint(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept {
    ara::log::internal::SafeStringStream<char> ss{};
    size_t off = sz;

    if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_8BIT)) {
        std::int8_t v(0);
        std::memcpy(&v, &(msg.buffer_[off]), sizeof(std::int8_t));
        // off is always under kLogBufMaxMsgSize:300.
        // coverity[autosar_cpp14_a4_7_1_violation] off += sizeof(std::int8_t) never wraps by design.
        off += sizeof(std::int8_t);
        ss << ara::log::internal::to_string(v);
    } else if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_16BIT)) {
        std::int16_t v(0);
        std::memcpy(&v, &(msg.buffer_[off]), sizeof(std::int16_t));
        // off is always under kLogBufMaxMsgSize:300.
        // coverity[autosar_cpp14_a4_7_1_violation] off += sizeof(std::int16_t) never wraps by design.
        off += sizeof(std::int16_t);
        ss << ara::log::internal::to_string(v);
    } else if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_32BIT)) {
        std::int32_t v(0);
        std::memcpy(&v, &(msg.buffer_[off]), sizeof(std::int32_t));
        // off is always under kLogBufMaxMsgSize:300.
        // coverity[autosar_cpp14_a4_7_1_violation] off += sizeof(std::int32_t) never wraps by design.
        off += sizeof(std::int32_t);
        ss << ara::log::internal::to_string(v);
    } else if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_64BIT)) {
        std::int64_t v(0);
        std::memcpy(&v, &(msg.buffer_[off]), sizeof(std::int64_t));
        // off is always under kLogBufMaxMsgSize:300.
        // coverity[autosar_cpp14_a4_7_1_violation] off += sizeof(std::int64_t) never wraps by design.
        off += sizeof(std::int64_t);
        ss << ara::log::internal::to_string(v);
    }
    sz = off;
    return ss.str();
}

ara::log::internal::StringType StreamSink::ParseLogMessagePayloadValueTypeFloat(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept {
    ara::log::internal::SafeStringStream<char> ss{};
    size_t off = sz;
    if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_32BIT)) {
        float v = 0.0F;
        std::memcpy(&v, &(msg.buffer_[off]), sizeof(float));
        // off is always under kLogBufMaxMsgSize:300.
        // coverity[autosar_cpp14_a4_7_1_violation] off += sizeof(float) never wraps by design.
        off += sizeof(float);
        static_assert(sizeof(float) == 4U, "Houston, we have trouble with the float!");
        ss << v;
    } else if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_64BIT)) {
        double v = 0.0;
        std::memcpy(&v, &(msg.buffer_[off]), sizeof(double));
        // off is always under kLogBufMaxMsgSize:300.
        // coverity[autosar_cpp14_a4_7_1_violation] off += sizeof(double) never wraps by design.
        off += sizeof(double);
        static_assert(sizeof(double) == 8U, "Houston, we have trouble with the double!");
        ss << v;
    }
    sz = off;
    return ss.str();
}

ara::log::internal::StringType StreamSink::ParseLogMessagePayloadValue(const LogMessageData& msg, size_t& sz) const noexcept {

    std::uint32_t type = 0U;
    std::memcpy(&type, &(msg.buffer_[sz]), sizeof(std::uint32_t));
    // coverity[autosar_cpp14_a4_7_1_violation] sz does not wrap by design, and its value is checked against the total message buffer size upon returning to the caller.
    sz += 4U;

    if (type & U16(DLT_TYPE_INFO_BOOL)) {
        return ParseLogMessagePayloadValueTypeBool(type, msg, sz);
    } else if (type & U16(DLT_TYPE_INFO_STRG)) {
        return ParseLogMessagePayloadValueTypeString(type, msg, sz);
    } else if (type & U16(DLT_TYPE_INFO_RAWD)) {
        return ParseLogMessagePayloadValueTypeRawData(type, msg, sz);
    } else {
        return ParseLogMessagePayloadValueTypeOther(type, msg, sz);
    }
}

ara::log::internal::StringType StreamSink::ParseLogMessagePayloadValueTypeOther(std::uint32_t type, const LogMessageData& msg, size_t& sz) const noexcept {
    ara::log::internal::SafeStringStream<char> ss{};
    ara::log::internal::StringType unit = "";
    if (type & U16(DLT_TYPE_INFO_VARI)) {
        ss << ParseLogMessagePayloadValueTypeOtherInfoValid(msg, sz, unit);
    }
    if (type & U16(DLT_TYPE_INFO_UINT)) {
        ss << ParseLogMessagePayloadValueTypeUint(type, msg, sz);
    } else if (type & U16(DLT_TYPE_INFO_SINT)) {
        ss << ParseLogMessagePayloadValueTypeSint(type, msg, sz);
    } else if (type & U16(DLT_TYPE_INFO_FLOA)) {
        ss << ParseLogMessagePayloadValueTypeFloat(type, msg, sz);
    }
    if (unit.length() != 0U) {
       ss << ":" << unit;
    }
    return ss.str();
}

ara::log::internal::StringType StreamSink::ParseLogMessagePayload(const LogMessageData& msg) const noexcept {
    ara::log::internal::SafeStringStream<char> ss{};
    size_t sz = 0U;

    for (unsigned int i = 0U; i < msg.args_num_; i++) {
        if (i > 0U) {
            ss << " ";
        }

        ss << ParseLogMessagePayloadValue(msg, sz);
        if (sz > msg.buf_size_) {
            // The string size are inconsistent. ss variable is not set correctly. Return the empty string.
            ss.str("");
            // coverity[autosar_cpp14_a0_1_1_violation] The assigned value is used during error handling.
            ERROR_LOG("Failed to parse msg payload due to buffer size overflow!. LogStream object may be accessed from multiple threads.")
            break;
        }
    }
    return ss.str();
}

ara::log::internal::StringType StreamSink::GenerateLogMessageHeader(ara::core::StringView appId, const LogMessageData& msg) const {
    const ara::log::internal::StringType ecu_id = "ECU1";
    ara::log::internal::SafeStringStream<char> ss{};

    // dlt: src/shared/dlt_common.c dlt_message_header_flags
    ss << ConvertTime(msg.system_time_) << " " << std::setw(10) << ConvertTimestamp(msg.steady_time_) << " " << std::setw(3)
       << std::setfill('0') << static_cast<int>(msg.mcnt_) << " " << ecu_id << " " << appId << " " << msg.logger_->GetId()
       << " "
       << "log"
       << " " << ara::log::internal::GetLogLevelString(msg.log_level_) << " "
       << "V"
       << " " << static_cast<std::uint32_t>(msg.args_num_);

    return ss.str();
}

/// @brief Generate log message string to console output format
/// @return Console output string
ara::log::internal::StringType StreamSink::GenerateLogMessageToConsole(ara::core::StringView appId, const LogMessageData& msg) const {
    const ara::log::internal::StringType ecu_id = "ECU1";
    ara::log::internal::SafeStringStream<char> ss{};

    ss << GenerateLogMessageHeader(appId, msg) << " "
       << "[" << ParseLogMessagePayload(msg) << "]";
    return ss.str();
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
