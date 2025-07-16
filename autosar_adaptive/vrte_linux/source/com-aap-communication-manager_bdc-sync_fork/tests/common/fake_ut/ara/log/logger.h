#ifndef ARA_LOG_LOGGER_H_
#define ARA_LOG_LOGGER_H_

#include "logger/StdoutLogger.hpp"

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

using LogStream = ::com::test::StdoutLogStream;
using Logger    = ::com::test::StdoutLogger;

inline Logger& CreateLogger(std::string, std::string)
{
    static Logger instance;
    return instance;
}

} // namespace log
} // namespace ara

#endif // ARA_LOG_LOGGER_H_
