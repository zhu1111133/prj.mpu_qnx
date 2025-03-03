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
/// @file     logmessage.cpp
/// @brief    logmessage
//=============================================================================

#include "core/log_message.h"

#include <dlt/dlt.h>

#include <cstring>

#include "ara/log/common.h"
#include "core/log_manager.h"
#include "core/log_stream_impl.h"

namespace bosch {
namespace vrte {
namespace log {

LogMessage::LogMessage(ILogStreamImpl* logstream) : logstream_{logstream} {
}

LogMessage::~LogMessage() {
}

void LogMessage::UserLogMessageWriteStart(DltContext* handle, DltLogLevelType logLevel) {
    // Initialize; empty the buffer, set args_num = 0
    handle_ = handle;
    logLevel_ = logLevel;
    UserLogInit();
}

void LogMessage::UserLogMessageWriteStart() {
    // Initialize; empty the buffer, set args_num = 0
    UserLogInit();
}

bool LogMessage::UserLogMessageGetLogMessage(char** buf, size_t* bufSize, int32_t* argsNum) {
    if (!isActive_) {
        return false;
    }

    *buf = buffer_;
    *bufSize = buf_size_;
    *argsNum = args_num_;

    return true;
}

void LogMessage::UserLogMessageWriteBool(bool value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_BOOL), NULL);
}

void LogMessage::UserLogMessageWriteBoolAttr(bool value, const char* name) {
    const VarInfo var_info = {name, NULL, false};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_BOOL), &var_info);
}

void LogMessage::UserLogMessageWriteUint8(std::uint8_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_8BIT), NULL);
}

void LogMessage::UserLogMessageWriteUint8Attr(std::uint8_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_8BIT), &var_info);
}

void LogMessage::UserLogMessageWriteUint16(std::uint16_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_16BIT), NULL);
}

void LogMessage::UserLogMessageWriteUint16Attr(std::uint16_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_16BIT), &var_info);
}

void LogMessage::UserLogMessageWriteUint32(std::uint32_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_32BIT), NULL);
}

void LogMessage::UserLogMessageWriteUint32Attr(std::uint32_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_32BIT), &var_info);
}

void LogMessage::UserLogMessageWriteUint64(std::uint64_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_64BIT), NULL);
}

void LogMessage::UserLogMessageWriteUint64Attr(std::uint64_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_UINT) | U16(DLT_TYLE_64BIT), &var_info);
}

void LogMessage::UserLogMessageWriteInt8(std::int8_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_8BIT), NULL);
}

void LogMessage::UserLogMessageWriteInt8Attr(std::int8_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_8BIT), &var_info);
}

void LogMessage::UserLogMessageWriteInt16(std::int16_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_16BIT), NULL);
}

void LogMessage::UserLogMessageWriteInt16Attr(std::int16_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_16BIT), &var_info);
}

void LogMessage::UserLogMessageWriteInt32(std::int32_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_32BIT), NULL);
}

void LogMessage::UserLogMessageWriteInt32Attr(std::int32_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_32BIT), &var_info);
}

void LogMessage::UserLogMessageWriteInt64(std::int64_t value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_64BIT), NULL);
}

void LogMessage::UserLogMessageWriteInt64Attr(std::int64_t value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_SINT) | U16(DLT_TYLE_64BIT), &var_info);
}

void LogMessage::UserLogMessageWriteFloat32(float value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_FLOA) | U16(DLT_TYLE_32BIT), NULL);
}

void LogMessage::UserLogMessageWriteFloat32Attr(float value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_FLOA) | U16(DLT_TYLE_32BIT), &var_info);
}

void LogMessage::UserLogMessageWriteFloat64(double value) {
    UserLogWriteData(value, U16(DLT_TYPE_INFO_FLOA) | U16(DLT_TYLE_64BIT), NULL);
}

void LogMessage::UserLogMessageWriteFloat64Attr(double value, const char* name, const char* unit) {
    const VarInfo var_info = {name, unit, true};
    UserLogWriteData(value, U16(DLT_TYPE_INFO_FLOA) | U16(DLT_TYLE_64BIT), &var_info);
}

void LogMessage::UserLogMessageWriteUtf8String(const char* const value) {
    UserLogWriteUtf8StringData(value, NULL, false);
}

void LogMessage::UserLogMessageWriteUtf8StringAttr(const char* const value, const char* name) {
    UserLogWriteUtf8StringData(value, name, true);
}

void LogMessage::UserLogMessageWriteRawFormatted(const ara::core::Byte* value, std::size_t size) {
    UserLogWriteRawFormattedData(value, size, NULL, false);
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
    isActive_ = logstream_->isActive();
    if (!isActive_) {
        return;
    }

    const char* env_log_buf_len = std::getenv("DLT_LOG_MSG_BUF_LEN");

    if (env_log_buf_len != NULL) {
        std::uint16_t env_tmp = static_cast<std::uint16_t>(std::stoi(env_log_buf_len));
        if (env_tmp <= ara::log::kLogBufMaxMsgSize) {
            log_buf_len_ = env_tmp;
        }
    }

    (void)memset(buffer_, 0, sizeof(buffer_));
    buf_size_ = 0U;
    args_num_ = 0;
}

template <typename T>
void LogMessage::UserLogWriteData(T value, std::uint32_t type_info, const VarInfo* varinfo) {
    bool with_var_info = (varinfo != NULL);
    std::uint16_t name_len;
    std::uint16_t unit_len;
    size_t total_len = sizeof(T);

    if (!isActive_) return;

    // Check if the size of value fits into the buffer
    if (buf_size_ + sizeof(T) > log_buf_len_) {
        // Skip this value
        return;
    }

    // Calculating size to accommodate Type Info field
    total_len += sizeof(type_info);

    if (with_var_info) {
        name_len = (varinfo->name != NULL) ? static_cast<std::uint16_t>(strlen(varinfo->name) + 1U) : 0U;
        unit_len = (varinfo->unit != NULL) ? static_cast<std::uint16_t>(strlen(varinfo->unit) + 1U) : 0U;

        // Handle the name of the attribute type
        total_len += sizeof(name_len);
        total_len += name_len;

        // Handle the associated unit of the attribute type
        if (varinfo->with_unit) {
            total_len += sizeof(unit_len);
            total_len += unit_len;
        }
        type_info |= U16(DLT_TYPE_INFO_VARI);
    }

    // TODO: Type info is not needed if non-verbose mode.
    // As we only support verbose mode for now, this checking is mandatory.
    if ((buf_size_ + total_len) > log_buf_len_) {
        // Skip this value
        return;
    }

    (void)memcpy(buffer_ + buf_size_, &type_info, sizeof(type_info));
    buf_size_ += sizeof(type_info);

    // The input pointers, when NULL, point to zero sized strings
    // This is implicitly assumed to be supported by the protocol
    if (with_var_info) {
        // Write the size data of name/unit strings into the DLT message buffer
        (void)memcpy(buffer_ + buf_size_, &name_len, sizeof(name_len));
        buf_size_ += sizeof(name_len);

        if (varinfo->with_unit) {
            (void)memcpy(buffer_ + buf_size_, &unit_len, sizeof(unit_len));
            buf_size_ += sizeof(unit_len);
        }

        // Write the data of name/unit strings themselves into the DLT message buffer
        // NULL should NOT be used as a source pointer for memcpy()
        if (name_len != 0U) {
            (void)memcpy(buffer_ + buf_size_, varinfo->name, name_len);
            buf_size_ += name_len;
        }

        if (unit_len != 0U) {
            (void)memcpy(buffer_ + buf_size_, varinfo->unit, unit_len);
            buf_size_ += unit_len;
        }
    }

    (void)memcpy(buffer_ + buf_size_, &value, sizeof(T));
    buf_size_ += sizeof(T);

    args_num_++;
}

template <typename T>
void LogMessage::UserLogWriteFormattedData(T value, DltFormatType type, std::uint32_t type_info) {
    if (!isActive_) {
        return;
    }

    // Check if the size of value fits into the buffer
    if (buf_size_ + sizeof(T) > log_buf_len_) {
        // Skip this value
        return;
    }

    // TODO: Type info is not needed if non-verbose mode.
    // As we only support verbose mode for now, this checking is mandatory.
    if ((buf_size_ + sizeof(type_info) + sizeof(T)) > log_buf_len_) {
        // Skip this value
        return;
    }

    if ((type >= DLT_FORMAT_HEX8) && (type <= DLT_FORMAT_HEX64)) {
        type_info |= U16(DLT_SCOD_HEX);
    } else if ((type >= DLT_FORMAT_BIN8) && (type <= DLT_FORMAT_BIN16)) {
        type_info |= U16(DLT_SCOD_BIN);
    }

    (void)memcpy(buffer_ + buf_size_, &type_info, sizeof(type_info));
    buf_size_ += sizeof(type_info);

    (void)memcpy(buffer_ + buf_size_, &value, sizeof(T));
    buf_size_ += sizeof(T);

    args_num_++;
}

void LogMessage::UserLogWriteUtf8StringData(const char* const value, const char* name, bool with_var_info) {
    if (!isActive_) {
        return;
    }

    static const char kStrTruncatedMessage[] = "... <<Message truncated, too long>>";
    size_t str_truncated_msg_length = strlen(kStrTruncatedMessage) + 1U;
    bool is_str_truncated = false;
    size_t max_payload_str_msg;
    std::uint16_t value_len = static_cast<std::uint16_t>(strlen(value));
    std::uint16_t arg_size = static_cast<std::uint16_t>(value_len + 1U);
    std::uint32_t type_info = 0U;
    size_t new_log_size = 0U;
    const std::uint16_t name_len = (name != NULL) ? static_cast<std::uint16_t>(strlen(name) + 1U) : 0U;

    new_log_size = arg_size + sizeof(std::uint16_t);

    // Size of "name" and the attribute data itself
    if (with_var_info) {
        new_log_size += sizeof(name_len);
        new_log_size += name_len;

        type_info |= U16(DLT_TYPE_INFO_VARI);
    }

    if ((buf_size_ + sizeof(type_info) + new_log_size) > log_buf_len_) {
        is_str_truncated = true;

        // Recalculate argument size
        arg_size = static_cast<std::uint16_t>(log_buf_len_ - buf_size_ - sizeof(value_len));
        size_t min_payload_str_truncate_msg = buf_size_ + str_truncated_msg_length + sizeof(value_len);

        // TODO: Type info is not needed if non-verbose mode.
        // As we only support verbose mode for now, this checking is mandatory.
        arg_size = static_cast<std::uint16_t>(arg_size - sizeof(type_info));
        min_payload_str_truncate_msg = min_payload_str_truncate_msg + sizeof(type_info);

        if (with_var_info) {
            min_payload_str_truncate_msg += sizeof(name_len) + name_len;
            arg_size = static_cast<std::uint16_t>(arg_size - (sizeof(name_len) + name_len));
        }

        // Return when log_buf_len does not have enough space for min_payload_str_truncate_msg
        if (min_payload_str_truncate_msg > log_buf_len_) {
            return;
        }

        // Calculate the maximum size of string will be copied after truncate
        max_payload_str_msg = log_buf_len_ - min_payload_str_truncate_msg;

        // Adjust the length to truncate one utf8 character correctly
        // refer: https://en.wikipedia.org/wiki/UTF-8
        // one utf8 character will have maximum 4 bytes then maximum bytes will be truncate additional is 3
        const char* tmp = (value + max_payload_str_msg - 3);
        std::uint16_t reduce_size = 0U;

        if (static_cast<std::uint32_t>(tmp[2]) & static_cast<std::uint32_t>(0x80)) {
            // Is the last byte of truncated text is the first byte in multi-byte sequence (utf8 2 bytes)
            if (static_cast<std::uint32_t>(tmp[2]) & static_cast<std::uint32_t>(0x40)) {
                reduce_size = 1U;
            } else if ((static_cast<std::uint32_t>(tmp[1]) & 0xe0U) == 0xe0) {
                reduce_size = 2U;
            } else if ((static_cast<std::uint32_t>(tmp[0]) & 0xf0U) == 0xf0) {
                reduce_size = 3U;
            }
        }

        arg_size = static_cast<std::uint16_t>(arg_size - reduce_size);
        max_payload_str_msg = max_payload_str_msg - reduce_size;
    }

    // TODO: Type info is not needed if non-verbose mode.
    // As we only support verbose mode for now, this checking is mandatory.
    type_info |= U16(DLT_TYPE_INFO_STRG) | U16(DLT_SCOD_UTF8);

    (void)memcpy(buffer_ + buf_size_, &type_info, sizeof(type_info));
    buf_size_ += sizeof(type_info);

    (void)memcpy(buffer_ + buf_size_, &arg_size, sizeof(arg_size));
    buf_size_ += sizeof(arg_size);

    // The input pointers, when NULL, point to zero sized strings
    // This is implicitly assumed to be supported by the protocol
    if (with_var_info) {
        // Write the size data of name string into the DLT message buffer
        (void)memcpy(buffer_ + buf_size_, &name_len, sizeof(name_len));
        buf_size_ += sizeof(name_len);

        // Write the data of name string into the DLT message buffer
        // NULL should NOT be used as a source pointer for memcpy()
        if (name_len != 0U) {
            (void)memcpy(buffer_ + buf_size_, name, name_len);
            buf_size_ += name_len;
        }
    }

    if (is_str_truncated) {
        // Only copy partial string
        (void)memcpy(buffer_ + buf_size_, value, max_payload_str_msg);
        buf_size_ += max_payload_str_msg;
        (void)memcpy(buffer_ + buf_size_, kStrTruncatedMessage, str_truncated_msg_length);
        buf_size_ += str_truncated_msg_length;
    } else {
        // Whole string will be copied
        (void)memcpy(buffer_ + buf_size_, value, value_len);
        buffer_[buf_size_ + value_len] = '\0';
        buf_size_ += arg_size;
    }

    args_num_++;
}

void LogMessage::UserLogWriteRawFormattedData(const void* value, std::size_t t_size, const char* name,
                                              bool with_var_info) {
    if (!isActive_) {
        return;
    }

    std::uint32_t type_info = 0U;
    size_t new_log_size = 0U;

    if (t_size > static_cast<std::uint32_t>(USHRT_MAX)) {
        // TODO: currently we support only Span with limitation size of std::uint16_t, more than that we throw an
        // exception
        throw std::overflow_error("data is larger than USHRT_MAX");
    }

    std::uint16_t size = static_cast<std::uint16_t>(t_size);

    const std::uint16_t name_len = (name != NULL) ? static_cast<std::uint16_t>(strlen(name) + 1U) : 0U;
    new_log_size = size + sizeof(size);

    // Check if the size of value fits into the buffer
    if (buf_size_ + new_log_size > log_buf_len_) {
        // Skip this value
        return;
    }

    // Size of "name" and the attribute data itself
    if (with_var_info) {
        new_log_size += sizeof(name_len);
        new_log_size += name_len;

        type_info |= U16(DLT_TYPE_INFO_VARI);
    }

    // TODO: Type info is not needed if non-verbose mode.
    // As we only support verbose mode for now, this checking is mandatory.
    if ((buf_size_ + sizeof(type_info) + new_log_size) > log_buf_len_) {
        // Skip this value
        return;
    }

    type_info |= U16(DLT_TYPE_INFO_RAWD);
    // We use DLT_FORMAT_DEFAULT here, so we don't need e.g. HEX or BIN type info

    (void)memcpy(buffer_ + buf_size_, &type_info, sizeof(type_info));
    buf_size_ += sizeof(type_info);

    // First transmit length of raw data, then the raw data itself
    (void)memcpy(buffer_ + buf_size_, &size, sizeof(size));
    buf_size_ += sizeof(size);

    // The input pointers, when NULL, point to zero sized strings
    // This is implicitly assumed to be supported by the protocol
    if (with_var_info) {
        // Write the size data of name string into the DLT message buffer
        (void)memcpy(buffer_ + buf_size_, &name_len, sizeof(name_len));
        buf_size_ += sizeof(name_len);

        // Write the data of name string into the DLT message buffer
        // NULL should NOT be used as a source pointer for memcpy()
        if (name_len != 0U) {
            (void)memcpy(buffer_ + buf_size_, name, name_len);
            buf_size_ += name_len;
        }
    }

    (void)memcpy(buffer_ + buf_size_, value, size);
    buf_size_ += size;

    args_num_++;
}

bool LogMessage::isActive() const {
    return isActive_;
}

std::uint16_t LogMessage::getLogBufferLength() const {
    return log_buf_len_;
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
