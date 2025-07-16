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
/// @file     stream_sink.cpp
/// @brief    Forwards log messages to an output stream
//=============================================================================

#include "core/stream_sink.h"

#include <string>

namespace bosch {
namespace vrte {
namespace log {

StreamSink::StreamSink(std::ostream& os, std::string apid) : os_{os.rdbuf()}, apid_{apid} {
}

void StreamSink::SendMessage(const LogMessageData& msg) noexcept {
    bool msg_disabled_console =
        (static_cast<std::uint8_t>(msg.logLevel) > static_cast<std::uint8_t>(msg.logger->GetConsoleLogLevel()));
    if (msg_disabled_console) {
        return;
    }

    std::stringstream ss;
    ss << GenerateLogMessageToConsole(apid_, msg) << '\n';
    os_ << ss.str();
}

void StreamSink::SetApid(ara::core::String apid, ara::core::String adesc) {
    apid_ = apid.c_str();
    (void)adesc;
}

std::uint32_t StreamSink::ConvertTimestamp(std::chrono::steady_clock::time_point steadyTime) const noexcept {
    auto now_us = std::chrono::time_point_cast<std::chrono::microseconds>(steadyTime);
    return static_cast<std::uint32_t>(now_us.time_since_epoch().count() / 100);
}

std::string StreamSink::ConvertTime(std::chrono::system_clock::time_point systemTime) const noexcept {
    std::time_t now = std::chrono::system_clock::to_time_t(systemTime);
    auto now_tp = std::chrono::system_clock::from_time_t(now);
    auto diff_ms = std::chrono::duration_cast<std::chrono::microseconds>(systemTime - now_tp);

    std::stringstream ss;
    ss << std::put_time(std::localtime(&now), "%Y/%m/%d %H:%M:%S.");
    ss << std::setw(6) << std::setfill('0') << diff_ms.count();
    return ss.str();
}

std::string StreamSink::ParseLogMessagePayloadValue(const char* data, size_t& sz) const noexcept {
    size_t off = 0U;
    std::stringstream ss;

    auto type = *reinterpret_cast<const std::uint32_t*>(&data[off]);
    off += 4U;

    if (type & U16(DLT_TYPE_INFO_BOOL)) {
        if (type & U16(DLT_TYPE_INFO_VARI)) {
            auto name_size = *reinterpret_cast<const std::uint16_t*>(&data[off]);
            off += 2U;
            if (strlen(&data[off - 2U]) > 0U) {
                auto name = &data[off];
                off += name_size;
                ss << std::string(name) << ":";
            }
        }
        auto v = *reinterpret_cast<const std::uint8_t*>(&data[off]);
        off += 1U;
        sz = off;
        ss << std::to_string(static_cast<int>(v));
        return ss.str();
    } else if (type & U16(DLT_TYPE_INFO_STRG)) {
        if ((type & U16(DLT_TYPE_INFO_SCOD)) == U16(DLT_SCOD_UTF8)) {
            auto len = *reinterpret_cast<const std::uint16_t*>(&data[off]);
            off += sizeof(std::uint16_t);
            if (type & U16(DLT_TYPE_INFO_VARI)) {
                auto name_size = *reinterpret_cast<const std::uint16_t*>(&data[off]);
                off += 2U;
                if (strlen(&data[off - 2U]) > 0U) {
                    auto name = &data[off];
                    off += name_size;
                    ss << std::string(name) << ":";
                }
            }
            auto v = &data[off];
            off += len;
            sz = off;
            ss << v;
        }
        return ss.str();
    } else if (type & U16(DLT_TYPE_INFO_RAWD)) {
        auto len = *reinterpret_cast<const std::uint16_t*>(&data[off]);
        off += sizeof(std::uint16_t);
        if (type & U16(DLT_TYPE_INFO_VARI)) {
            auto name_size = *reinterpret_cast<const std::uint16_t*>(&data[off]);
            off += 2U;
            if (strlen(&data[off - 2U]) > 0U) {
                auto name = &data[off];
                off += name_size;
                ss << std::string(name) << ":";
            }
        }
        auto v = &data[off];
        off += len;
        sz = off;
        if (len > 0U) {
            ss << std::hex << std::setw(2) << std::setfill('0') << (static_cast<std::uint32_t>(v[0]) & 0xffU);
        }
        for (auto i = 1; i < static_cast<int>(len); i++) {
            ss << "'" << std::setw(2) << std::setfill('0') << (static_cast<std::uint32_t>(v[i]) & 0xffU);
        }
        return ss.str();
    } else {
        std::string unit = "";
        std::uint16_t length2 = 0U;
        std::uint16_t length3 = 0U;
        if (type & U16(DLT_TYPE_INFO_VARI)) {
            auto name_size = *reinterpret_cast<const std::uint16_t*>(&data[off]);
            length2 = static_cast<std::uint16_t>(strlen(&data[off]));
            off += 2U;
            auto unit_size = *reinterpret_cast<const std::uint16_t*>(&data[off]);
            length3 = static_cast<std::uint16_t>(strlen(&data[off]));
            off += 2U;
            if (length2 > 0U) {
                auto name = &data[off];
                off += name_size;
                ss << std::string(name) << ":";
            }
            if (length3 > 0U) {
                unit = std::string(&data[off]);
                off += unit_size;
            }
        }
        if (type & U16(DLT_TYPE_INFO_UINT)) {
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
                auto v8 = *reinterpret_cast<const std::uint8_t*>(&data[off]);
                off += sizeof(std::uint8_t);
                sz = off;
                auto v = static_cast<unsigned int>(static_cast<std::uint32_t>(v8) & 0xffU);  // to prevent std::uint8_t to be interpreted as a char

                if ((type & U16(DLT_TYPE_INFO_SCOD)) == U16(DLT_SCOD_BIN)) {
                    std::bitset<4> b0l{(v >> 0U) & 0xfU};
                    std::bitset<4> b0h{(v >> 4U) & 0xfU};
                    ss << "0b" << b0h << " " << b0l;
                } else {
                    ss << v;
                }
            } else if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_16BIT)) {
                auto v = *reinterpret_cast<const std::uint16_t*>(&data[off]);
                off += sizeof(std::uint16_t);
                sz = off;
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
                auto v = *reinterpret_cast<const std::uint32_t*>(&data[off]);
                off += sizeof(std::uint32_t);
                sz = off;
                ss << v;
            } else if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_64BIT)) {
                auto v = *reinterpret_cast<const std::uint64_t*>(&data[off]);
                off += sizeof(std::uint64_t);
                sz = off;
                ss << v;
            }
        } else if (type & U16(DLT_TYPE_INFO_SINT)) {
            if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_8BIT)) {
                auto v = *reinterpret_cast<const std::int8_t*>(&data[off]);
                off += sizeof(std::int8_t);
                sz = off;
                ss << std::to_string(v);
            } else if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_16BIT)) {
                auto v = *reinterpret_cast<const std::int16_t*>(&data[off]);
                off += sizeof(std::int16_t);
                sz = off;
                ss << std::to_string(v);
            } else if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_32BIT)) {
                auto v = *reinterpret_cast<const std::int32_t*>(&data[off]);
                off += sizeof(std::int32_t);
                sz = off;
                ss << std::to_string(v);
            } else if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_64BIT)) {
                auto v = *reinterpret_cast<const std::int64_t*>(&data[off]);
                off += sizeof(std::int64_t);
                sz = off;
                ss << std::to_string(v);
            }
        } else if (type & U16(DLT_TYPE_INFO_FLOA)) {
            if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_32BIT)) {
                auto v = *reinterpret_cast<const float*>(&data[off]);
                off += sizeof(float);
                static_assert(sizeof(float) == 4U, "There is trouble with the float");
                sz = off;
                ss << v;
            } else if ((type & U16(DLT_TYPE_INFO_TYLE)) == U16(DLT_TYLE_64BIT)) {
                auto v = *reinterpret_cast<const double*>(&data[off]);
                off += sizeof(double);
                static_assert(sizeof(double) == 8U, "There is trouble with the double");
                sz = off;
                ss << v;
            }
        }
        if (unit.length() != 0U) {
            ss << ":" << unit;
        }
        return ss.str();
    }
}

std::string StreamSink::ParseLogMessagePayload(const LogMessageData& msg) const noexcept {
    std::stringstream ss;
    const char* data = msg.buffer;
    for (auto i = 0; i < msg.argsNum; i++) {
        if (i > 0) {
            ss << " ";
        }

        size_t sz = 0U;
        ss << ParseLogMessagePayloadValue(data, sz);
        if (data + sz > msg.buffer + msg.bufSize) {
            ara::core::Abort("StreamSink::ParseLogMessagePayload : failed to parse the payload due to overflow");
        }
        data += sz;
    }
    return ss.str();
}

std::string StreamSink::GenerateLogMessageHeader(std::string appId, const LogMessageData& msg) const {
    const std::string ecu_id = "ECU1";
    std::stringstream ss;

    // dlt: src/shared/dlt_common.c dlt_message_header_flags
    ss << ConvertTime(msg.systemTime) << " " << std::setw(10) << ConvertTimestamp(msg.steadyTime) << " " << std::setw(3)
       << std::setfill('0') << static_cast<int>(msg.mcnt) << " " << ecu_id << " " << appId << " " << msg.logger->GetId()
       << " "
       << "log"
       << " " << ara::log::internal::GetLogLevelString(msg.logLevel) << " "
       << "V"
       << " " << std::to_string(msg.argsNum);

    return ss.str();
}

/// @brief Generate log message string to console output format
/// @return Console output string
std::string StreamSink::GenerateLogMessageToConsole(std::string appId, const LogMessageData& msg) const {
    const std::string ecu_id = "ECU1";
    std::stringstream ss;

    ss << GenerateLogMessageHeader(appId, msg) << " "
       << "[" << ParseLogMessagePayload(msg) << "]";
    return ss.str();
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
