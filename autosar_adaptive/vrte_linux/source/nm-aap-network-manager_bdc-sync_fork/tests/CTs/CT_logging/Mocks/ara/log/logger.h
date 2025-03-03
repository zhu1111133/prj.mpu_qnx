#ifndef ARA_LOG_LOGGER_H_
#define ARA_LOG_LOGGER_H_

#include <gmock/gmock.h>
#include <string>
#include <vector>
#include <utility>

#include "ara/core/string.h"
#include "ara/core/string_view.h"

namespace ara {
namespace log {

enum class LogLevel : std::uint8_t {
    kOff = 0x00,     ///< No logging
    kFatal = 0x01,   ///< Fatal error, not recoverable
    kError = 0x02,   ///< Error with impact to correct functionality
    kWarn = 0x03,    ///< Warning if correct behavior cannot be ensured
    kInfo = 0x04,    ///< Informational, providing high level understanding
    kDebug = 0x05,   ///< Detailed information for programmers
    kVerbose = 0x06  ///< Extra-verbose debug messages (highest grade of information)
};

class LogStream
{
public:
    LogStream(){
    }
    virtual ~LogStream(){
    }

    LogStream& operator<<(const char* f_str) noexcept {
        _rcv_str.push_back(std::string(f_str));
        return *this;
    }
    std::vector<std::string>& getRcvStrList(){
        return _rcv_str;
    }
private:
    std::vector<std::string> _rcv_str{};
};

class Logger
{
public:
    Logger(const ara::core::StringView& ctxId, const ara::core::StringView& ctxDescription, LogLevel ctxDefLogLevel)
    {
        _ctxId = ctxId;
        _ctxDescription = ctxDescription;
        _ctxDefLogLevel = ctxDefLogLevel;
    }
    MOCK_METHOD0(LogFatal, LogStream&());
    MOCK_METHOD0(LogError, LogStream&());
    MOCK_METHOD0(LogWarn, LogStream&());
    MOCK_METHOD0(LogInfo, LogStream&());
    MOCK_METHOD0(LogDebug, LogStream&());
    MOCK_METHOD0(LogVerbose, LogStream&());
    MOCK_METHOD1(IsEnabled, bool(ara::log::LogLevel));

    ara::core::StringView _ctxId{""};
    ara::core::StringView _ctxDescription{""};
    LogLevel _ctxDefLogLevel{LogLevel::kOff};
};

extern Logger& CreateLogger(ara::core::StringView, ara::core::StringView) noexcept;

} /* namespace log */
} /* namespace ara */

#endif  // ARA_LOG_LOGGER_H_
