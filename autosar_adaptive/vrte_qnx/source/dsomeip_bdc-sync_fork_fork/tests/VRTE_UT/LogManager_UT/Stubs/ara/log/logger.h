#ifndef SOMEIP_STUB_LOGGER_H_INCLUDED
#define SOMEIP_STUB_LOGGER_H_INCLUDED

#include <ara/core/string_view.h>
#include <ara/core/string.h>
#include "ara/log/common.h"

namespace ara
{
namespace log
{

class Logger
{
public:
  Logger(const ara::core::StringView &ctxId, const ara::core::StringView &ctxDescription, LogLevel ctxDefLogLevel){}
  ~Logger(){}
};

Logger &CreateLogger(ara::core::StringView ctxId,
                     ara::core::StringView ctxDescription) noexcept;
                     
} // namespace log
} // namespace ara

#endif // SOMEIP_STUB_LOGGER_H_INCLUDED
