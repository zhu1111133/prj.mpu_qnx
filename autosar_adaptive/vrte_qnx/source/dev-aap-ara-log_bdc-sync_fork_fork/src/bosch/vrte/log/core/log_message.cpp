//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// [2021-2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     logmessage.cpp
/// @brief    Definition of the LogMessage class methods
//=============================================================================

#include "core/log_message.h"

#include "ara/log/common.h"
#include "core/log_manager.h"
#include "core/log_stream_impl.h"

namespace bosch {
namespace vrte {
namespace log {

LogMessage::LogMessage(ILogStreamImpl* logstream)
    : logstream_{logstream}, buffer_{}, buf_size_{}, args_num_{}, handle_{}, log_level_{} {
}

void LogMessage::UserLogMessageWriteStart(DltContext* handle, DltLogLevelType logLevel) {
    // Initialize; empty the buffer, set args_num = 0
    handle_ = handle;
    log_level_ = logLevel;
    UserLogInit();
}

void LogMessage::UserLogMessageWriteStart() {
    // Initialize; empty the buffer, set args_num = 0
    UserLogInit();
}

bool LogMessage::UserLogMessageGetLogMessage(char** buf, size_t* bufSize, uint8_t* argsNum) {
    if ((buf == nullptr) || (bufSize == nullptr) || (argsNum == nullptr)) {
        ERROR_LOG("get argument failed since pointer is nullptr.");
        return false;
    }

    if (!is_active_) {
        return false;
    }

    *buf = buffer_;
    *bufSize = buf_size_;
    *argsNum = args_num_;

    return true;
}

void LogMessage::UserLogMessageWriteBool(bool value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_BOOL), nullptr);
}

void LogMessage::UserLogMessageWriteBoolAttr(bool value, const char* name) {
    const VarInfo var_info = {name, nullptr, false};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_BOOL), &var_info);
}

void LogMessage::UserLogMessageWriteUint8(std::uint8_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_8BIT), nullptr);
}

void LogMessage::UserLogMessageWriteUint8Attr(std::uint8_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_8BIT), &var_info);
}

void LogMessage::UserLogMessageWriteUint16(std::uint16_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_16BIT), nullptr);
}

void LogMessage::UserLogMessageWriteUint16Attr(std::uint16_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_16BIT), &var_info);
}

void LogMessage::UserLogMessageWriteUint32(std::uint32_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_32BIT), nullptr);
}

void LogMessage::UserLogMessageWriteUint32Attr(std::uint32_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_32BIT), &var_info);
}

void LogMessage::UserLogMessageWriteUint64(std::uint64_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_64BIT), nullptr);
}

void LogMessage::UserLogMessageWriteUint64Attr(std::uint64_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_64BIT), &var_info);
}

void LogMessage::UserLogMessageWriteInt8(std::int8_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_8BIT), nullptr);
}

void LogMessage::UserLogMessageWriteInt8Attr(std::int8_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_8BIT), &var_info);
}

void LogMessage::UserLogMessageWriteInt16(std::int16_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_16BIT), nullptr);
}

void LogMessage::UserLogMessageWriteInt16Attr(std::int16_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_16BIT), &var_info);
}

void LogMessage::UserLogMessageWriteInt32(std::int32_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_32BIT), nullptr);
}

void LogMessage::UserLogMessageWriteInt32Attr(std::int32_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_32BIT), &var_info);
}

void LogMessage::UserLogMessageWriteInt64(std::int64_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_64BIT), nullptr);
}

void LogMessage::UserLogMessageWriteInt64Attr(std::int64_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_64BIT), &var_info);
}

void LogMessage::UserLogMessageWriteFloat32(float value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_FLOA) | U16(DLT_TYLE_32BIT), nullptr);
}

void LogMessage::UserLogMessageWriteFloat32Attr(float value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_FLOA) | U16(DLT_TYLE_32BIT), &var_info);
}

void LogMessage::UserLogMessageWriteFloat64(double value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_FLOA) | U16(DLT_TYLE_64BIT), nullptr);
}

void LogMessage::UserLogMessageWriteFloat64Attr(double value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_FLOA) | U16(DLT_TYLE_64BIT), &var_info);
}

void LogMessage::UserLogMessageWriteUtf8String(const char* const value) {
    UserLogWriteUtf8StringData(value, nullptr, false);
}

void LogMessage::UserLogMessageWriteUtf8String(const char* const value, std::uint16_t value_len) {
    UserLogWriteUtf8StringData(value, nullptr, false, value_len);
}

void LogMessage::UserLogMessageWriteUtf8StringAttr(const char* const value, const char* name) {
    UserLogWriteUtf8StringData(value, name, true);
}

void LogMessage::UserLogMessageWriteRawFormatted(const ara::core::Byte* value, std::size_t size) {
    UserLogWriteRawFormattedData(value, size, nullptr, false);
}

void LogMessage::UserLogMessageWriteRawFormattedAttr(const ara::core::Byte* value, std::size_t size, const char* name) {
    UserLogWriteRawFormattedData(value, size, name, true);
}

void LogMessage::UserLogMessageWriteUint8FormattedHex8(std::uint8_t value) {
    UserLogWriteFormattedData(value, DLT_FORMAT_HEX8, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_8BIT));
}

void LogMessage::UserLogMessageWriteUint16FormattedHex16(std::uint16_t value) {
    UserLogWriteFormattedData(value, DLT_FORMAT_HEX16, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_16BIT));
}

void LogMessage::UserLogMessageWriteUint32FormattedHex32(std::uint32_t value) {
    UserLogWriteFormattedData(value, DLT_FORMAT_HEX32, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_32BIT));
}

void LogMessage::UserLogMessageWriteUint64FormattedHex64(std::uint64_t value) {
    UserLogWriteFormattedData(value, DLT_FORMAT_HEX64, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_64BIT));
}

void LogMessage::UserLogMessageWriteUint8FormattedBin8(std::uint8_t value) {
    UserLogWriteFormattedData(value, DLT_FORMAT_BIN8, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_8BIT));
}

void LogMessage::UserLogMessageWriteUint16FormattedBin16(std::uint16_t value) {
    UserLogWriteFormattedData(value, DLT_FORMAT_BIN16, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_16BIT));
}

// Message Creation
void LogMessage::UserLogInit() {
    is_active_ = logstream_->isActive();
    if (!is_active_) {
        return;
    }

    log_buf_len_ = ara::log::kLogBufMaxMsgSize;

    (void)memset(buffer_, 0, sizeof(buffer_));
    buf_size_ = 0U;
    args_num_ = 0U;
}

void LogMessage::UserLogWriteUtf8StringData(const char* const value, const char* name, bool with_var_info) {
    std::uint16_t value_len{};
    std::uint64_t tmp_len{strnlen(value, std::numeric_limits<std::uint16_t>::max())};

    if (std::numeric_limits<std::uint16_t>::max() <= tmp_len) {
        value_len = std::numeric_limits<std::uint16_t>::max() - 1U;  // accounting for null termination
    } else {
        value_len = static_cast<std::uint16_t>(tmp_len);
    }
    UserLogWriteUtf8StringData(value, name, with_var_info, value_len);
}

std::uint16_t LogMessage::CalcArgSizeForMsgTruncate(std::uint16_t arg_size, size_t len) const {
    std::uint16_t ret_arg_size = 0U;
    if (arg_size >= len) {
        // coverity[autosar_cpp14_a4_7_1_violation] This is by design since we wish to truncate the string payload length in case it exceeds the buffer size.
        ret_arg_size = static_cast<std::uint16_t>(arg_size - len);
    }
    return ret_arg_size;
}

std::uint16_t LogMessage::CalcTruncatedSize(const char* const value, size_t max_payload_str_msg) const {
    // Adjust the length to truncate one utf8 character correctly
    // refer: https://en.wikipedia.org/wiki/UTF-8
    // one utf8 character will have maximum 4 bytes then maximum bytes will be truncate additional is 3
    std::uint16_t reduce_size = 0U;
    if (max_payload_str_msg == 0UL) {
        return reduce_size;
    }

    char tmp[ara::log::kLogBufMaxMsgSize];
    (void)std::memset(tmp, 0, max_payload_str_msg);
    std::memcpy(&(tmp[0]), value, max_payload_str_msg);

    if (static_cast<std::uint32_t>(tmp[max_payload_str_msg - 1U]) & 0x80U) {
        // Is the last byte of truncated text is the first byte in multi-byte sequence (utf8 2 bytes)
        if (static_cast<std::uint32_t>(tmp[max_payload_str_msg - 1U]) & 0x40U) {
            reduce_size = 1U;
        } else if ((max_payload_str_msg > 1U) && ((static_cast<std::uint32_t>(tmp[max_payload_str_msg - 2U]) & 0xe0U) == 0xe0U)) {
            reduce_size = 2U;
        } else if ((max_payload_str_msg > 2U) && ((static_cast<std::uint32_t>(tmp[max_payload_str_msg - 3U]) & 0xf0U) == 0xf0U)) {
            reduce_size = 3U;
        }
    }
    return reduce_size;
}

void LogMessage::WriteVarInfoIntoBuffer(bool with_var_info, const char* name, std::uint16_t name_len) {
    // The input pointers, when nullptr, point to zero sized strings
    // This is implicitly assumed to be supported by the protocol
    if (with_var_info) {
        // Write the size data of name string into the DLT message buffer
        std::memcpy(&(buffer_[buf_size_]), &name_len, sizeof(name_len));
        // buf_size_ is Max 300 bytes, sizeof(name_len) is 2 bytes
        // So, buf_size_ += sizeof(name_len) never wraps.
        // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ + sizeof(name_len) never wraps by design.
        buf_size_ += sizeof(name_len);

        // Write the data of name string into the DLT message buffer
        // nullptr should NOT be used as a source pointer for memcpy()
        if (name_len != 0U) {
            std::memcpy(&(buffer_[buf_size_]), name, name_len);
            // buf_size_ is Max 300 bytes, sizeof(name_len) is 2 bytes
            // So, buf_size_ += sizeof(name_len) never wraps.
            // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ + name_len never wraps by design.
            buf_size_ += name_len;
        }
    }
}

// RULECHECKER_comment(2, 1, check_max_parameters, "This is done intentionally since reducing function parameters requires more function calls increasing processing overhead.", true)
// RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "This is done intentionally since breaking down this function requires more copies of variables and function call overheads.", true)
void LogMessage::UserLogWriteUtf8StringData(const char* const value, const char* name, bool with_var_info,
                                            std::uint16_t value_len) {
    if (!is_active_) {
        return;
    }

    static const char kStrTruncatedMessage[] = "... <<Message truncated, too long>>";
    // strlen(kStrTruncatedMessage) is 35bytes.
    // So, strlen(kStrTruncatedMessage) + 1U is never wraps.
    // coverity[autosar_cpp14_a4_7_1_violation] (strnlen(kStrTruncatedMessage, 35U) + 1U) never wraps by design.
    size_t str_truncated_msg_length = strnlen(kStrTruncatedMessage, 35U) + 1U;
    bool is_str_truncated = false;
    size_t max_payload_str_msg{0U};
    std::uint32_t type_info = 0U;
    size_t new_log_size = 0U;

    // check the length of the string data represented by argument "value"
    std::uint16_t arg_size{std::numeric_limits<std::uint16_t>::max()};
    if (std::numeric_limits<std::uint16_t>::max() > (value_len + 1U)) {
        arg_size = static_cast<std::uint16_t>(value_len + 1U);
    }

    // check the length of the string attribute data represented by argument "name"
    std::uint16_t name_len{std::numeric_limits<std::uint16_t>::max()};
    std::uint64_t tmp_name_len{(name != nullptr) ? (strnlen(name, std::numeric_limits<std::uint16_t>::max()) + 1U) : 0U};
    if (std::numeric_limits<std::uint16_t>::max() > tmp_name_len) {
        name_len = static_cast<std::uint16_t>(tmp_name_len);
    }

    new_log_size = arg_size + sizeof(std::uint16_t);

    // Size of "name" and the attribute data itself
    if (with_var_info) {
        new_log_size += sizeof(name_len);
        new_log_size += name_len;

        type_info |= U16(DLT_TYPE_INFO_VARI);
    }

    // buf_size_ is never > log_buf_len_(Max 300 bytes)
    // sizeof(type_info) is 4 bytes.
    // new_log_len is the sum of the values of name_len(max: 65535bytes), sizeof(name_len)(2bytes),
    // arg_size(max: 65535bytes), sizeof(std::uint16_t)(2bytes).
    // So, buf_size_ + sizeof(type_info) + new_log_size is up to 131378 bytes, and never wraps.
    // coverity[autosar_cpp14_a4_7_1_violation] (buf_size_ + sizeof(type_info) + new_log_size) never wraps by design.
    if ((buf_size_ + sizeof(type_info) + new_log_size) > log_buf_len_) {
        is_str_truncated = true;

        if (log_buf_len_ < (buf_size_ + sizeof(value_len))) {
            ERROR_LOG("Skipped function because buffer is full.");
            return;
        }

        // Recalculate argument size
        // log_buf_len_(Max 300 bytes)
        // buf_size_ is never > log_buf_len_(Max 300 bytes)
        // sizeof(value_len) is 2bytes.
        // And (log_buf_len_ - buf_size_ - sizeof(value_len)) > 0 in this route.
        // So, There is no data loss due to casting.
        // coverity[autosar_cpp14_a4_7_1_violation] There is no data loss due to casting by design.
        arg_size = static_cast<std::uint16_t>(log_buf_len_ - buf_size_ - sizeof(value_len));
        // buf_size_ is Max 300 bytes
        // str_truncated_msg_length is "strlen(kStrTruncatedMessage) + 1U"(total 36bytes).
        // sizeof(value_len) is 2bytes.
        // So, buf_size_ + str_truncated_msg_length + sizeof(value_len) is up to 338bytes, and never wraps.
        // coverity[autosar_cpp14_a4_7_1_violation] min_payload_str_truncate_msg never wraps by design.
        size_t min_payload_str_truncate_msg = buf_size_ + str_truncated_msg_length + sizeof(value_len);

        /// @todo: Type info is not needed if non-verbose mode.
        // As we only support verbose mode for now, this checking is mandatory.
        // Calculate the min_payload_str_truncate_msg by considering the name and var_info.
        arg_size = CalcArgSizeForMsgTruncate(arg_size, sizeof(type_info));
        min_payload_str_truncate_msg = min_payload_str_truncate_msg + sizeof(type_info);

        if (with_var_info) {
            // min_payload_str_truncate_msg is Max 340 bytes
            // (buf_size_(Max 300bytes) + str_truncated_msg_length(36 bytes) + sizeof(value_len)(2bytes) +
            // sizeof(type_info)(2bytes) + sizeof(name_len) is 2bytes name_len is Max 65535 bytes So,
            // min_payload_str_truncate_msg += sizeof(name_len) + name_len never wraps.
            // coverity[autosar_cpp14_a4_7_1_violation] min_payload_str_truncate_msg never wraps by design.
            min_payload_str_truncate_msg += sizeof(name_len) + name_len;
            arg_size = CalcArgSizeForMsgTruncate(arg_size, (sizeof(name_len) + name_len));
        }

        // Return when log_buf_len does not have enough space for min_payload_str_truncate_msg
        if (min_payload_str_truncate_msg > log_buf_len_) {
            ERROR_LOG("Skipped function because data size exceeded the max-size of the buffer. max-size:"
                      << log_buf_len_ << " data size:" << min_payload_str_truncate_msg);
            return;
        }

        if (log_buf_len_ > min_payload_str_truncate_msg) {
            // Calculate the maximum size of string will be copied after truncate
            max_payload_str_msg = log_buf_len_ - min_payload_str_truncate_msg;

            // Adjust the length to truncate one utf8 character correctly
            std::uint16_t reduce_size = CalcTruncatedSize(value, max_payload_str_msg);

            // In this route, min_payload_str_truncate_msg (36bytes) < arg_size < log_buf_len_(300)
            // reduce_size is Max 3 bytes
            // So, arg_size - reduce_size is never < 0 and never > 300 bytes
            // coverity[autosar_cpp14_a4_7_1_violation] (arg_size - reduce_size) is never < 0 and never > 300 bytes by design, so it does not wrap.
            arg_size = static_cast<std::uint16_t>(arg_size - reduce_size);
            max_payload_str_msg = max_payload_str_msg - reduce_size;
        }
    }

    /// @todo: Type info is not needed if non-verbose mode.
    // As we only support verbose mode for now, this checking is mandatory.
    type_info |= U16(DLT_TYPE_INFO_STRG) | U16(DLT_SCOD_UTF8);

    std::memcpy(&(buffer_[buf_size_]), &type_info, sizeof(type_info));
    // buf_size_ is Max 300 bytes
    // sizeof(type_info) is 2bytes
    // So, buf_size_ += sizeof(type_info) is never wraps.
    // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ + sizeof(type_info) never wraps by design.
    buf_size_ += sizeof(type_info);

    std::memcpy(&(buffer_[buf_size_]), &arg_size, sizeof(arg_size));
    // buf_size_ is Max 300 bytes
    // sizeof(arg_size) is 2 bytes
    // So, buf_size_ += sizeof(arg_size) is never wraps.
    // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ += sizeof(arg_size) never wraps by design.
    buf_size_ += sizeof(arg_size);

    // The input pointers, when nullptr, point to zero sized strings
    // This is implicitly assumed to be supported by the protocol
    WriteVarInfoIntoBuffer(with_var_info, name, name_len);

    if (is_str_truncated) {
        // Only copy partial string
        std::memcpy(&(buffer_[buf_size_]), value, max_payload_str_msg);
        // buf_size_ is Max 300 bytes
        // max_payload_str_msg is under 300bytes
        // So, buf_size_ += max_payload_str_msg is never wraps.
        // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ += max_payload_str_msg never wraps by design.
        buf_size_ += max_payload_str_msg;
        std::memcpy(&(buffer_[buf_size_]), kStrTruncatedMessage, str_truncated_msg_length);
        // buf_size_ is Max 300 bytes, str_truncated_msg_length is 36 bytes
        // So, buf_size_ += str_truncated_msg_length never wraps.
        // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ += str_truncated_msg_length never wraps by design.
        buf_size_ += str_truncated_msg_length;
    } else {
        // Whole string will be copied
        std::memcpy(&(buffer_[buf_size_]), value, value_len);
        buffer_[buf_size_ + value_len] = '\0';
        // buf_size_ is Max 300 bytes, arg_size is Max 4 bytes
        // So, buf_size_ += arg_size is never wraps.
        // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ += arg_size never wraps by design.
        buf_size_ += arg_size;
    }
    args_num_++;
}
// RULECHECKER_comment(2, 1, check_max_parameters, "It's intentional, because the parameter cannot be reduced.", true)
// RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "It's intentional as it depends on the format of the DLT message.", true)
void LogMessage::UserLogWriteRawFormattedData(const void* value, std::size_t t_size, const char* name,
                                              bool with_var_info) {
    if (!is_active_) {
        return;
    }

    std::uint32_t type_info = 0U;

    if (t_size > std::numeric_limits<std::uint16_t>::max()) {
        // Currently we support only Span with limitation size of std::uint16_t, more than that we return
        ERROR_LOG(
            "Payload data is larger than std::numeric_limits<std::uint16_t>::max() limit that is currently supported!");
        return;
    }

    std::uint16_t size = static_cast<std::uint16_t>(t_size);

    std::uint16_t name_len{std::numeric_limits<std::uint16_t>::max()};
    std::uint64_t tmp_name_len{(name != nullptr) ? (strnlen(name, std::numeric_limits<std::uint16_t>::max()) + 1U) : 0U};
    if (std::numeric_limits<std::uint16_t>::max() > tmp_name_len) {
        name_len = static_cast<std::uint16_t>(tmp_name_len);
    }
    size_t new_log_size = size + sizeof(size);

    // Check if the size of value fits into the buffer
    // buf_size_ is never > log_buf_len_(max :300bytes)
    // The maximum value of new_log_size is UINT16_MAX * 2(131100bytes)
    // So, buf_size_ + new_log_size does not wrap.
    // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ + new_log_size does not wrap by design.
    if (buf_size_ + new_log_size > log_buf_len_) {
        // Skip this value
        ERROR_LOG("Skipped function because data size exceeded the max-size of the buffer. max-size:"
                  << log_buf_len_ << " data size:" << (buf_size_ + new_log_size));
        return;
    }

    // Size of "name" and the attribute data itself
    if (with_var_info) {
        new_log_size += sizeof(name_len);
        new_log_size += name_len;

        type_info |= U16(DLT_TYPE_INFO_VARI);
    }

    /// @todo: Type info is not needed if non-verbose mode is enabled.
    // As we only support verbose mode for now, this check is mandatory.
    //
    // buf_size_ is never > log_buf_len_ [Max 300 bytes]
    // sizeof(type_info) is at most 16 bytes [sizeof(std::uint64_t)]
    // new_log_len = name_len [Max 65535 bytes] + sizeof(name_len) [2 bytes] + size [Max 65535 bytes] + sizeof(size) [2 bytes]
    // So, buf_size_ + sizeof(type_info) + new_log_size can be a maximum of 131390 bytes (< sizeof(size_t)), and never wraps.
    // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ + sizeof(type_info) + new_log_size has a maximum value of 131390 bytes, and never wraps by design.
    if ((buf_size_ + sizeof(type_info) + new_log_size) > log_buf_len_) {
        // Skip this value
        ERROR_LOG(
            "Skipped function because only verbose mode is supported now, and verbose mode requires type_info to be set.");
        return;
    }

    type_info |= U16(DLT_TYPE_INFO_RAWD);
    // We use DLT_FORMAT_DEFAULT here, so we don't need e.g. HEX or BIN type info

    std::memcpy(&(buffer_[buf_size_]), &type_info, sizeof(type_info));
    buf_size_ += sizeof(type_info);

    // First transmit length of raw data, then the raw data itself
    std::memcpy(&(buffer_[buf_size_]), &size, sizeof(size));
    buf_size_ += sizeof(size);

    // The input pointers, when nullptr, point to zero sized strings
    // This is implicitly assumed to be supported by the protocol
    if (with_var_info) {
        // Write the size data of name string into the DLT message buffer
        std::memcpy(&(buffer_[buf_size_]), &name_len, sizeof(name_len));
        // buf_size_ is never > log_buf_len_(max :300bytes)
        // So, buf_size_ += sizeof(name_len)(2bytes) does not wrap.
        // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ += sizeof(name_len)(2bytes) does not wrap by design.
        buf_size_ += sizeof(name_len);

        // Write the data of name string into the DLT message buffer
        // nullptr should NOT be used as a source pointer for memcpy()
        if (name_len != 0U) {
            std::memcpy(&(buffer_[buf_size_]), name, name_len);
            buf_size_ += name_len;
        }
    }

    std::memcpy(&(buffer_[buf_size_]), value, size);
    buf_size_ += size;

    args_num_++;
}

void LogMessage::WriteNameUnitInfoIntoBuffer(const VarInfo* varinfo, std::uint16_t name_len, std::uint16_t unit_len) {
    if (varinfo == nullptr) {
        ERROR_LOG("get argument failed since pointer is nullptr.");
        return;
    }

    // Write the size data of name/unit strings into the DLT message buffer
    std::memcpy(&(buffer_[buf_size_]), &name_len, sizeof(name_len));
    // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ + sizeof(name_len) never wraps by design.
    buf_size_ += sizeof(name_len);

    if (varinfo->with_unit) {
        std::memcpy(&(buffer_[buf_size_]), &unit_len, sizeof(unit_len));
        // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ + sizeof(unit_len) never wraps by design.
        buf_size_ += sizeof(unit_len);
    }

    // Write the data of name/unit strings themselves into the DLT message buffer
    // nullptr should NOT be used as a source pointer for memcpy()
    if (name_len != 0U) {
        std::memcpy(&(buffer_[buf_size_]), varinfo->name, name_len);
        // Even if name is a large user-supplied value, there's no risk of overflow because of the msg truncation logic 
        // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ + sizeof(name_len) never wraps by design.
        buf_size_ += name_len;
    }

    if (unit_len != 0U) {
        std::memcpy(&(buffer_[buf_size_]), varinfo->unit, unit_len);
        // Even if unit is a large user-supplied value, there's no risk of overflow because of the msg truncation logic
        // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ + sizeof(unit_len) never wraps by design.
        buf_size_ += unit_len;
    }
}

bool LogMessage::isActive() const {
    return is_active_;
}

size_t LogMessage::getCurrentMsgBufferSize() const {
    return buf_size_;
}

std::uint16_t LogMessage::getLogBufferLength() const {
    return log_buf_len_;
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
