#include "ara/log/logger.h"

namespace ara
{

namespace log
{

Logger& CreateLogger(const ara::core::StringView& ctxId,
                     const ara::core::StringView& ctxDescription,
                     LogLevel              ctxDefLogLevel)
{
    (void)ctxId;
    (void)ctxDescription;
    (void)ctxDefLogLevel;

    static Logger instance;
    return instance;
}

}  // namespace log

}  // namespace ara