//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef ARA_LOG_LOGGER_H_
#define ARA_LOG_LOGGER_H_
#include <ara/core/string_view.h>

namespace ara {

namespace log {

class Logger
{
public:
   Logger()
   {
   }

   virtual ~Logger()
   {
   }
};

enum class LogLevel : uint8_t
{
   kOff     = 0x00,  ///< No logging
   kFatal   = 0x01,  ///< Fatal error, not recoverable
   kError   = 0x02,  ///< Error with impact to correct functionality
   kWarn    = 0x03,  ///< Warning if correct behavior cannot be ensured
   kInfo    = 0x04,  ///< Informational, providing high level understanding
   kDebug   = 0x05,  ///< Detailed information for programmers
   kVerbose = 0x06   ///< Extra-verbose debug messages (highest grade of information)
};

Logger& CreateLogger( ara::core::StringView ctxId, ara::core::StringView ctxDescription );

} // namespace log

} // namespace ara

#endif /* _ARA_LOG_LOGGER_H_ */
