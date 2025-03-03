#include "logger.h"

namespace ara
{
namespace log
{

Logger &CreateLogger(ara::core::StringView ctxId,
                     ara::core::StringView ctxDescription) noexcept
{
    LogLevel ctxDefLogLevel = LogLevel::kOff;
    static Logger m_logger(ctxId, ctxDescription, ctxDefLogLevel);
    return m_logger;
}

} // namespace log
} // namespace ara
