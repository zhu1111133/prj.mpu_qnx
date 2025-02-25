#include "logcontextcapturer.hpp"
#include "logcontext.hpp"
#include "logchannel.hpp"

namespace generic
{
namespace log
{

LogContextCapturer& LogContextCapturer::operator<<(std::ostream& (*f)(std::ostream&)) noexcept /*PRQA S 2023 ++ #RB_DEVIATION_PJ-W3_qacpp_2023*/ /*PRQA S 4222 ++ #RB_DEVIATION_PJ-W3_qacpp_4222*/
{
    try {
        static_cast<void>(f);
        if (context_ == nullptr) {
            return *this;
        }
        if (logger_ != nullptr) {
            logger_->write(context_);
        }
        context_.reset();
        return *this;
    } catch (...) {
        return *this;
    }
}

LogContextCapturer::LogContextCapturer(Logger *logger, LogLevel level, const Char *file, const Char *function, UInt32 line, const Char *module)
    : logger_(logger)
    , context_(new LogContext(level, file, function, line, module))
{
}

LogContextCapturer::~LogContextCapturer() noexcept
{
    *this << std::endl;
}

}  // namespace log
}  // namespace generic

