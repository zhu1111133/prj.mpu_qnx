#include "ara/log/logger.h"

namespace ara
{

namespace log
{

Logger& CreateLogger(std::string ctxId,
                     std::string ctxDescription,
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