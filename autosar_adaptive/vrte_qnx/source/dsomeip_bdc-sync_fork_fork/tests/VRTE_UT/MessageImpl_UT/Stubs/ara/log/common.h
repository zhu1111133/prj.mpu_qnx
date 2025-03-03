#ifndef ARA_LOG_COMMON_H_INCLUDED
#define ARA_LOG_COMMON_H_INCLUDED

#include <iostream>

namespace ara {
namespace log {


enum class LogLevel : uint8_t {
  kOff      = 0x00, ///< No logging
  kFatal    = 0x01, ///< Fatal error, not recoverable
  kError    = 0x02, ///< Error with impact to correct functionality
  kWarn     = 0x03, ///< Warning if correct behavior cannot be ensured
  kInfo     = 0x04, ///< Informational, providing high level understanding
  kDebug    = 0x05, ///< Detailed information for programmers
  kVerbose  = 0x06  ///< Extra-verbose debug messages (highest grade of information)
};

} /* namespace log */
} /* namespace ara */

#endif  // LOGCOMMON_H
