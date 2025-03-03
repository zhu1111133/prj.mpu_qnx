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
/// @file     logmessage.h
/// @brief    Declaration of the LogMessage class
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_LOG_MESSAGE_H_
#define BOSCH_VRTE_LOG_CORE_LOG_MESSAGE_H_

#include <chrono>
#include <cstring>

#include "ara/core/utility.h"
#include "ara/log/common.h"
#include "core/internal_log.h"
#include "dlt/dlt_msg_hdr.h"

namespace bosch {
namespace vrte {
namespace log {

class ILogStreamImpl;

// clang-format off
// RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "The coding rule mentions the constructor of a class and not struct, see PWI 45913", false)
// clang-format on
struct VarInfo {
    const char* name;  // the name attribute (can be nullptr)
    const char* unit;  // the unit attribute (can be nullptr)
    bool with_unit;    // true if the "unit" field is to be considered
};

/**
 * @brief Class generating actual DLT log message
 * This class shall contain following members in order to generate the log message:
 *     char buffer[DLT_USER_BUF_MAX_SIZE];  // Buffer contains one log message payload
 *     size_t size;                         // Buffer size
 *     std::int32_t args_num;               // Number of arguments
 * As a starting point, this class now only invokes DLT functions internally.
 */
class LogMessage {
   public:
    explicit LogMessage(ILogStreamImpl* logstream);

    ~LogMessage() = default;

    void UserLogMessageWriteStart(DltContext* handle, DltLogLevelType logLevel);

    void UserLogMessageWriteStart();

    /**
     * @brief get log message payload and timestamp
     * @param[out] buf          Buffer for one log message payload
     * @param[out] bufSize      Buffer size
     * @param[out] argsNum      Number of arguments
     * @return false if isActive is invalid, else true
     */
    bool UserLogMessageGetLogMessage(char** buf, size_t* bufSize, std::uint8_t* argsNum);

    void UserLogMessageWriteBool(bool value);

    void UserLogMessageWriteBoolAttr(bool value, const char* name);

    void UserLogMessageWriteUint8(std::uint8_t value);

    void UserLogMessageWriteUint8Attr(std::uint8_t value, const char* name, const char* unit);

    void UserLogMessageWriteUint16(std::uint16_t value);

    void UserLogMessageWriteUint16Attr(std::uint16_t value, const char* name, const char* unit);

    void UserLogMessageWriteUint32(std::uint32_t value);

    void UserLogMessageWriteUint32Attr(std::uint32_t value, const char* name, const char* unit);

    void UserLogMessageWriteUint64(std::uint64_t value);

    void UserLogMessageWriteUint64Attr(std::uint64_t value, const char* name, const char* unit);

    void UserLogMessageWriteInt8(std::int8_t value);

    void UserLogMessageWriteInt8Attr(std::int8_t value, const char* name, const char* unit);

    void UserLogMessageWriteInt16(std::int16_t value);

    void UserLogMessageWriteInt16Attr(std::int16_t value, const char* name, const char* unit);

    void UserLogMessageWriteInt32(std::int32_t value);

    void UserLogMessageWriteInt32Attr(std::int32_t value, const char* name, const char* unit);

    void UserLogMessageWriteInt64(std::int64_t value);

    void UserLogMessageWriteInt64Attr(std::int64_t value, const char* name, const char* unit);

    void UserLogMessageWriteFloat32(float value);

    void UserLogMessageWriteFloat32Attr(float value, const char* name, const char* unit);

    void UserLogMessageWriteFloat64(double value);

    void UserLogMessageWriteFloat64Attr(double value, const char* name, const char* unit);

    void UserLogMessageWriteUtf8String(const char* const value);

    void UserLogMessageWriteUtf8String(const char* const value, std::uint16_t value_len);

    void UserLogMessageWriteUtf8StringAttr(const char* const value, const char* name);

    void UserLogMessageWriteRawFormatted(const ara::core::Byte* value, std::size_t size);

    void UserLogMessageWriteRawFormattedAttr(const ara::core::Byte* value, std::size_t size, const char* name);

    void UserLogMessageWriteUint8FormattedHex8(std::uint8_t value);

    void UserLogMessageWriteUint16FormattedHex16(std::uint16_t value);

    void UserLogMessageWriteUint32FormattedHex32(std::uint32_t value);

    void UserLogMessageWriteUint64FormattedHex64(std::uint64_t value);

    void UserLogMessageWriteUint8FormattedBin8(std::uint8_t value);

    void UserLogMessageWriteUint16FormattedBin16(std::uint16_t value);

    /**
     * @brief get forwarding state
     * This mirrors the LogStreamImpl function with the same name.
     */
    bool isActive() const;

    /// @brief provides the log buffer length data to the LogStreamImpl class
    std::uint16_t getLogBufferLength() const;

    /// @brief returns the current size of the log message buffer
    size_t getCurrentMsgBufferSize() const;

   private:
    bool is_active_ = false;  // is updated in UserLogInit

    ILogStreamImpl* logstream_;

    // Message Creation
    char buffer_[ara::log::kLogBufMaxMsgSize];                 // Buffer for one log message payload
    size_t buf_size_;                                          // Buffer size
    std::uint8_t args_num_;                                    // Number of arguments
    std::uint16_t log_buf_len_ = ara::log::kLogBufMaxMsgSize;  // Maximum size of the buffer
    DltContext* handle_;
    DltLogLevelType log_level_;

    /// @brief initialize logmessage by emptying the buffer and reset internal variables
    void UserLogInit();

    /// @brief Write log message payload data in UTF-8 encoding into the DLT message buffer, with null termination
    void UserLogWriteUtf8StringData(const char* const value, const char* name, bool with_var_info);

    /// @brief Write log message payload data in UTF-8 encoding into the DLT message buffer, without null termination
    /// (e.g stringview bytes)
    void UserLogWriteUtf8StringData(const char* const value, const char* name, bool with_var_info,
                                    std::uint16_t value_len);

    /// @brief Write log message payload data in raw binary format into the DLT message buffer
    void UserLogWriteRawFormattedData(const void* value, std::size_t t_size, const char* name, bool with_var_info);

    /// @brief Calculate truncated size of the DLT message holding a string payload, after accounting for the appended
    /// fixed truncation message string
    std::uint16_t CalcTruncatedSize(const char* const value, size_t max_payload_str_msg) const;

    /// @brief Calculate truncated argument size of the DLT message holding a string payload, after accounting for the
    /// truncation string
    std::uint16_t CalcArgSizeForMsgTruncate(std::uint16_t arg_size, size_t len) const;

    /// @brief Write the name of the string attribute information i.e struct VarInfo into the DLT message payload buffer
    void WriteVarInfoIntoBuffer(bool with_var_info, const char* name, std::uint16_t name_len);

    /// @brief Write the unit of the string attribute information i.e struct VarInfo into the DLT message payload buffer
    void WriteNameUnitInfoIntoBuffer(const VarInfo* varinfo, std::uint16_t name_len, std::uint16_t unit_len);

    template <typename T>
    void UserLogWriteData(T value, std::uint32_t type_info, const VarInfo* varinfo) {
        bool with_var_info = (varinfo != nullptr);
        std::uint16_t name_len{std::numeric_limits<std::uint16_t>::max()};
        std::uint16_t unit_len{std::numeric_limits<std::uint16_t>::max()};
        size_t total_len = sizeof(T);

        if (!is_active_) return;

        // Check if the size of value fits into the buffer
        if (buf_size_ + sizeof(T) > log_buf_len_) {
            // Skip this value
            ERROR_LOG("Skipped function because data size exceeded the max-size of the buffer. max-size:"
                      << log_buf_len_ << " data size:" << (buf_size_ + sizeof(T)));
            return;
        }

        // Calculating size to accommodate Type Info field
        total_len += sizeof(type_info);

        if (with_var_info) {
            std::uint64_t tmp_len{(varinfo->name != nullptr) ? (strnlen(varinfo->name, std::numeric_limits<std::uint16_t>::max()) + 1U) : 0U};
            if (name_len > tmp_len) {
                name_len = static_cast<std::uint16_t>(tmp_len);
            }

            tmp_len = (varinfo->unit != nullptr) ? (strnlen(varinfo->unit, std::numeric_limits<std::uint16_t>::max()) + 1U) : 0U;
            if (unit_len > tmp_len) {
                unit_len = static_cast<std::uint16_t>(tmp_len);
            }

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

        /// @todo: Type info is not needed if non-verbose mode is enabled.
        // As we only support verbose mode for now, this check is mandatory.
        //
        // buf_size_ is never > log_buf_len_ [Max 300 bytes]
        // total_len = name_len [Max 65535 bytes] + sizeof(name_len) [2 bytes] + unit_len [Max 65535 bytes] + sizeof(unit_len) [2 bytes] + sizeof(T)
        // sizeof(T) is recognized to be at most 16 bytes [sizeof(std::uint64_t)]
        // So, buf_size_ + total_len can be a maximum of 131390 bytes (< sizeof(size_t)), and never wraps.
        // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ + total_len has a maximum value of 131390 bytes, and never wraps by design.
        if ((buf_size_ + total_len) > log_buf_len_) {
            // Skip this value
            ERROR_LOG(
                "Skipped function because only verbose mode is supported now, and verbose mode requires type_info to be set.");
            return;
        }

        std::memcpy(&(buffer_[buf_size_]), &type_info, sizeof(type_info));
        // buf_size_ is never > log_buf_len_(Max 300 bytes)
        // sizeof(type_info) is 4 bytes.
        // So, buf_size_ += sizeof(type_info) can be a maximum 300 bytes and will not wrap.
        // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ += sizeof(type_info) is a maximum of 300 bytes, and never wraps by design.
        buf_size_ += sizeof(type_info);

        // The input pointers, when nullptr, point to zero sized strings
        // This is implicitly assumed to be supported by the protocol
        if (with_var_info) {
            WriteNameUnitInfoIntoBuffer(varinfo, name_len, unit_len);
        }

        std::memcpy(&(buffer_[buf_size_]), &value, sizeof(T));
        buf_size_ += sizeof(T);

        args_num_++;
    }

    template <typename T>
    void UserLogWriteFormattedData(T value, DltFormatType type, std::uint32_t type_info) {
        if (!is_active_) {
            return;
        }

        // Check if the size of value fits into the buffer
        if (buf_size_ + sizeof(T) > log_buf_len_) {
            // Skip this value
            ERROR_LOG("Skipped function because data size exceeded the max-size of the buffer. max-size:"
                      << log_buf_len_ << " data size:" << (buf_size_ + sizeof(T)));
            return;
        }

        /// @todo: Type info is not needed if non-verbose mode is enabled.
        // As we only support verbose mode for now, this check is mandatory.
        //
        // buf_size_ is never > log_buf_len_ (Max 300 bytes)
        // sizeof(T) is Max 16 bytes (sizeof(std::uint64_t))
        // So, buf_size_ + sizeof(type_info) + sizeof(T) will not wrap.
        // coverity[autosar_cpp14_a4_7_1_violation] buf_size_ + sizeof(type_info) + sizeof(T) does not wrap by design.
        if ((buf_size_ + sizeof(type_info) + sizeof(T)) > log_buf_len_) {
            // Skip this value
            ERROR_LOG(
                "Skipped function because only verbose mode is supported now, and verbose mode requires type_info to be set.");
            return;
        }

        if ((type >= DLT_FORMAT_HEX8) && (type <= DLT_FORMAT_HEX64)) {
            type_info |= U16(DLT_SCOD_HEX);
        } else if ((type >= DLT_FORMAT_BIN8) && (type <= DLT_FORMAT_BIN16)) {
            type_info |= U16(DLT_SCOD_BIN);
        }

        std::memcpy(&(buffer_[buf_size_]), &type_info, sizeof(type_info));
        buf_size_ += sizeof(type_info);

        std::memcpy(&(buffer_[buf_size_]), &value, sizeof(T));
        buf_size_ += sizeof(T);

        args_num_++;
    }

};  // class LogMessage

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_MESSAGE_H_
