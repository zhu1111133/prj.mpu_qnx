#ifndef ARA_LOG_LOGGER_H_
#define ARA_LOG_LOGGER_H_

#include <string>

namespace ara
{
namespace log
{
enum class LogLevel : std::uint8_t
{
    kOff     = 0x00, ///< No logging
    kFatal   = 0x01, ///< Fatal error, not recoverable
    kError   = 0x02, ///< Error with impact to correct functionality
    kWarn    = 0x03, ///< Warning if correct behavior cannot be ensured
    kInfo    = 0x04, ///< Informational, providing high level understanding
    kDebug   = 0x05, ///< Detailed information for programmers
    kVerbose = 0x06  ///< Extra-verbose debug messages (highest grade of information)
};

class Logger
{
public:
    Logger()
    {
    }

    inline Logger& LogVerbose()
    {
        return *this;
    }

    inline Logger& LogDebug()
    {
        return *this;
    }
    
    inline Logger& LogInfo()
    {
        return *this;
    }

    inline Logger& LogWarn()
    {
        return *this;
    }

    inline Logger& LogError()
    {
        return *this;
    }

    inline Logger& LogFatal()
    {
        return *this;
    }

    template<typename T>
    constexpr Logger& operator<<(const T&)
    {
        return *this;
    }
};

inline Logger& CreateLogger(std::string, std::string)
{
    static Logger instance;
    return instance;
}

class LogStream {

};

} // namespace log
} // namespace ara

#endif
