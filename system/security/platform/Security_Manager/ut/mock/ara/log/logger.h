#ifndef _LOGGER_H_
#define _LOGGER_H_

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

namespace ara {
namespace log {
enum LogLevel {
    kVerbose = 0,
};

using LogHex8 = int;
using LogHex16 = int;
using LogHex32 = int;
using LogHex64 = long long;

constexpr LogHex8 HexFormat(std::uint8_t value) noexcept {
    return LogHex8{value};
}
constexpr LogHex8 HexFormat(std::int8_t value) noexcept {
    return LogHex8{static_cast<std::uint8_t>(value)};
}
constexpr LogHex16 HexFormat(std::uint16_t value) noexcept {
    return LogHex16{value};
}
constexpr LogHex16 HexFormat(std::int16_t value) noexcept {
    return LogHex16{static_cast<std::uint16_t>(value)};
}
constexpr LogHex32 HexFormat(std::uint32_t value) noexcept {
    return LogHex32{value};
}
constexpr LogHex32 HexFormat(std::int32_t value) noexcept {
    return LogHex32{static_cast<std::uint32_t>(value)};
}
constexpr LogHex64 HexFormat(std::uint64_t value) noexcept {
    return LogHex64{value};
}
constexpr LogHex64 HexFormat(std::int64_t value) noexcept {
    return LogHex64{static_cast<std::uint64_t>(value)};
}

class LogLine {
 public:
    LogLine(std::ostream &os) : outStream(os) {}

    template <typename T> LogLine &operator<<(const T &data) {
        outStream << data;
        return *this;
    }

    LogLine &operator<<(uint8_t data) {
        outStream << static_cast<int>(data);
        return *this;
    }

    ~LogLine() { outStream << std::endl; }

 private:
    std::ostream &outStream;
};

class Logger {
 public:
#ifdef SEC_UT_LOG
    LogLine LogVerbose() { return LogLine(*outStream); };
    LogLine LogDebug() { return LogLine(*outStream); };
    LogLine LogInfo() { return LogLine(*outStream); };
    LogLine LogWarn() { return LogLine(*outStream); };
    LogLine LogError() { return LogLine(*outStream); };
#else
    Logger &LogVerbose() { return *this; };
    Logger &LogDebug() { return *this; };
    Logger &LogInfo() { return *this; };
    Logger &LogWarn() { return *this; };
    Logger &LogError() { return *this; };
#endif

    void setOutputStream(std::ostream &os) { outStream = &os; }

    Logger &operator<<(const char *t) { return *this; };

    Logger &operator<<(std::string t) { return *this; };

    template <typename T> Logger &operator<<(T t) { return *this; };

 private:
    std::ostream *outStream;
};

Logger &CreateLogger(std::string process, std::string file, LogLevel level);

} // namespace log
} // namespace ara
#endif // _LOGGER_H_