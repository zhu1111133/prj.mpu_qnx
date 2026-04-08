#pragma once
#include <string>

namespace ara {
namespace log {

namespace StubControl {
    inline int logCallCount = 0;
    inline void reset() { logCallCount = 0; }
}

class LogStream {
public:
    LogStream() { StubControl::logCallCount++; }

    template <typename T>
    LogStream& operator<<(const T&) { return *this; }

    LogStream& operator<<(std::ostream& (*)(std::ostream&)) noexcept { return *this; }
};

class Logger {
public:
    LogStream LogInfo() { return LogStream{}; }
    LogStream LogError() { return LogStream{}; }
    LogStream LogWarn() { return LogStream{}; }
    LogStream LogDebug() { return LogStream{}; }
    LogStream LogVerbose() { return LogStream{}; }
};

inline Logger& CreateLogger(const std::string&, const std::string&)
{
    static Logger instance;
    return instance;
}

}  // namespace log
}  // namespace ara
