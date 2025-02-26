#ifndef SOMEIP_STUB_LOGSTREAM_H_INCLUDED
#define SOMEIP_STUB_LOGSTREAM_H_INCLUDED

#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/log/common.h>
#include <type_traits>

namespace ara
{
namespace log
{
class Logger;

static std::string log_message;

class LogStream final
{
public:
    LogStream() = delete;
    LogStream(LogLevel logLevel, Logger &logger) noexcept{};
    ~LogStream(){};
};

inline LogStream &operator<<(LogStream &out, const std::string &value) noexcept
{
    ara::log::log_message = value;
    return out;
}

} // namespace log
} // namespace ara

#endif // SOMEIP_STUB_LOGSTREAM_H_INCLUDED
