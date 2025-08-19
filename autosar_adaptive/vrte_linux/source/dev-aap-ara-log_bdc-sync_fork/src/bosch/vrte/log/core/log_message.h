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
/// @file     logmessage.h
/// @brief    logmessage class
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_LOG_MESSAGE_H_
#define BOSCH_VRTE_LOG_CORE_LOG_MESSAGE_H_

#include <dlt/dlt.h>

#include <chrono>

#include "ara/core/utility.h"
#include "ara/log/common.h"

namespace bosch {
namespace vrte {
namespace log {

class ILogStreamImpl;

typedef struct VarInfo {
    const char* name;  // the name attribute (can be NULL)
    const char* unit;  // the unit attribute (can be NULL)
    bool with_unit;    // true if the "unit" field is to be considered
} VarInfo;

/**
 * @brief Class generating actual DLT log message
 * This class shall contain following members in order to generate the log message:
 *     char buffer[DLT_USER_BUF_MAX_SIZE];  // Buffer contains one log message payload
 *     size_t size; // Buffer size
 *     std::int32_t args_num;  Number of arguments
 * As a starting point, this class now only invokes DLT functions internally.
 */
class LogMessage {
   public:
    explicit LogMessage(ILogStreamImpl* logstream);

    ~LogMessage();

    void UserLogMessageWriteStart(DltContext* handle, DltLogLevelType logLevel);

    void UserLogMessageWriteStart();

    /**
     * @brief get log message payload and timestamp
     * @param[out] buf          Buffer for one log message payload
     * @param[out] bufSize      Buffer size
     * @param[out] argsNum      Number of arguments
     * @return false if isActive is invalid, else true
     */
    bool UserLogMessageGetLogMessage(char** buf, size_t* bufSize, std::int32_t* argsNum);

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

   private:
    bool isActive_ = false;  // is updated in UserLogInit

    ILogStreamImpl* logstream_;

    // Message Creation
    char buffer_[ara::log::kLogBufMaxMsgSize];                 // Buffer for one log message payload
    size_t buf_size_;                                          // Buffer size
    std::int32_t args_num_;                                    // Number of arguments
    std::uint16_t log_buf_len_ = ara::log::kLogBufMaxMsgSize;  // Maximum size of the buffer
    DltContext* handle_;
    DltLogLevelType logLevel_;

    void UserLogInit();
    template <typename T>
    void UserLogWriteData(T value, std::uint32_t type_info, const VarInfo* varinfo);
    template <typename T>
    void UserLogWriteFormattedData(T value, DltFormatType type, std::uint32_t type_info);
    void UserLogWriteUtf8StringData(const char* const value, const char* name, bool with_var_info);
    void UserLogWriteRawFormattedData(const void* value, std::size_t t_size, const char* name, bool with_var_info);
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_MESSAGE_H_
