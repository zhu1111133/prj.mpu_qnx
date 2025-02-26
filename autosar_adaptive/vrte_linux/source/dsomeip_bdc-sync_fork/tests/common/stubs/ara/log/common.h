#ifndef ARA_LOG_COMMON_H_INCLUDED
#define ARA_LOG_COMMON_H_INCLUDED

#include <iostream>

namespace ara
{
namespace log
{
enum class LogLevel : uint8_t
{
    kOff     = 0x00,
    kFatal   = 0x01,
    kError   = 0x02,
    kWarn    = 0x03,
    kInfo    = 0x04,
    kDebug   = 0x05,
    kVerbose = 0x06
};

} // namespace log
} // namespace ara

#endif // LOGCOMMON_H
