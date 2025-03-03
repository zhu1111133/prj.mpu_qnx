#ifndef LOGCONTEXTCAPTURER_HPP
#define LOGCONTEXTCAPTURER_HPP

#include <memory>
#include <iostream>
#include "typesdefine.hpp"
#include "logger.hpp"
#include "logcontext.hpp"

#define WriteLevel(logger, level) generic::log::LogContextCapturer( \
    logger, \
    level, \
    __builtin_FILE(), \
    __builtin_FUNCTION(), \
    static_cast<uint32_t>(__builtin_LINE()), \
    ARALOG_LOG_LABLE)
    
#define Log_Trace(logger) WriteLevel(logger, generic::log::LogLevel::LTrace)
#define Log_Debug(logger) WriteLevel(logger, generic::log::LogLevel::LDebug)
#define Log_Info(logger) WriteLevel(logger, generic::log::LogLevel::LInfo)
#define Log_Warn(logger) WriteLevel(logger, generic::log::LogLevel::LWarn)
#define Log_Error(logger) WriteLevel(logger, generic::log::LogLevel::LError)

namespace generic
{
namespace log
{
class LogContextCapturer
{
public:
    using Ptr = std::shared_ptr<LogContextCapturer>;

    LogContextCapturer(Logger *logger, LogLevel level, const Char *file, const Char *function, UInt32 line, const Char *module);

    LogContextCapturer(const LogContextCapturer& that) = delete;
    LogContextCapturer& operator=(const LogContextCapturer&) = delete;

    virtual ~LogContextCapturer() noexcept;

    /// @brief send send everythig to the context_, except for control sequences
    template <typename T>
    LogContextCapturer& operator<<(T&& data) /*PRQA S 2070 ++ #RB_DEVIATION_PJ-W3_qacpp_2070*/ /*PRQA S 2072 ++ #RB_DEVIATION_PJ-W3_qacpp_2072*/ /*PRQA S 4222 ++ #RB_DEVIATION_PJ-W3_qacpp_4222*/
    {
        if (context_ == nullptr) {
            return *this;
        }
        (*context_) << std::forward<T>(data);
        return *this;
    }

    /// @brief Handle control sequences
    LogContextCapturer& operator<<(std::ostream& (*f)(std::ostream&)) noexcept; /*PRQA S 2023 ++ #RB_DEVIATION_PJ-W3_qacpp_2023*/ /*PRQA S 2070 ++ #RB_DEVIATION_PJ-W3_qacpp_2070*/ /*PRQA S 2072 ++ #RB_DEVIATION_PJ-W3_qacpp_2072*/

private:
    Logger *logger_;
    std::shared_ptr<LogContext> context_;
};

}  // namespace log
}  // namespace generic

#endif  //LOGCONTEXTCAPTURER_HPP
