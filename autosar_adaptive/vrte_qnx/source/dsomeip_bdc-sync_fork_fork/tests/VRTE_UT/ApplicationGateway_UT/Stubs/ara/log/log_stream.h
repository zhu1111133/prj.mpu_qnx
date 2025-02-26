#ifndef SOMEIP_STUB_LOGSTREAM_H_INCLUDED
#define SOMEIP_STUB_LOGSTREAM_H_INCLUDED

#include <ara/core/string.h>
#include <ara/core/string_view.h>

namespace ara
{
namespace log
{

class Logger
{
};

static ara::core::String log_message;

class LogStream final
{
public:
    LogStream(){};
    ~LogStream(){};
};

inline LogStream &operator<<(LogStream &out, const std::string &value) noexcept
{
    ara::log::log_message = log_message.append(value);
    return out;
}

} // namespace log
} // namespace ara

#endif // SOMEIP_STUB_LOGSTREAM_H_INCLUDED
