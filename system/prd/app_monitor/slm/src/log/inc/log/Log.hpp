#ifndef LOG_LOG_HPP_INCLUDED
#define LOG_LOG_HPP_INCLUDED

#include <string>
#include <array>
#include <sstream>
#include <cstdarg>
#include "utils/AppInstId.hpp"
#include "log/IGetProcessName.hpp"

namespace generic { namespace log { class Logger; }}

namespace prd
{

enum class Severity : uint8_t
{
    DEBUG = 0,
    INFO,
    WARN,
    ERROR
};

namespace log
{

class IGetProcessName;

class Logger
{
public:
    /// @brief Constructor.
    Logger();
    /// @brief Destructor.
    virtual ~Logger();
    /// @brief prevent copy construction
    Logger(const Logger &other) = delete;
    /// @brief prevent copy assignment
    Logger& operator=(const Logger& other) = delete;

    void set_logger(log::IGetProcessName &accessor);
    
    void set_loglevel(const Severity severity);

    void Log(const Severity severity, const std::string &message);

private:
    generic::log::Logger *logger_;
};

}  // namespace log

namespace log
{
extern Logger *g_logger;
const char* covert2String(Severity severity);

struct Attributes
{
    log::Logger* logger = nullptr;
    log::IGetProcessName* accessor = nullptr;
    Severity LogSeverityLevel = Severity::INFO;
};
extern Attributes attributes;

constexpr const int32_t BUF_SIZE = 500;

template<typename... Args>
void FormatAppLog(const Severity severity, AppInstId app_id, const char* const format, Args... args)
{
    if (nullptr == attributes.logger)
    {
        return;
    }

    const char* c_app_name = nullptr;
    const char unknown[] = "Unknown Process";
    if (app_id != AppInstId::INVALID) {
        const bool res = attributes.accessor->get_process_name(app_id, &c_app_name);
        if ((res != true) || (nullptr == c_app_name))
        {
            c_app_name = unknown;
        }
    }
    std::string message{covert2String(severity)};

    std::ostringstream extra_name;
     
#ifdef LOG_PRINT_THREADID_ENABLED
    extra_name << "[" << pthread_self() << "]";
#endif

    if (c_app_name != nullptr) {
        extra_name << "[" << static_cast<uint32_t>(app_id) << "]" << c_app_name << " - ";
    }

    message += extra_name.str();
    
    std::array<char, BUF_SIZE> buf{};
    const auto ignored = snprintf(buf.data(), buf.size(), format, args...); /*PRQA S 3159 ++ #RB_DEVIATION_PJ-W3_qacpp_3159*/ /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/ /*PRQA S 4742 ++ #RB_DEVIATION_PJ-W3_qacpp_4742*/ /*PRQA S 4919 ++ #RB_DEVIATION_PJ-W3_qacpp_4919*/ 
    static_cast<void>(ignored);
    message += buf.data();

    attributes.logger->Log(severity, message);
}

} // namespace log

template<typename... Args>
void PRD_AppLog(const Severity severity, AppInstId app_id, const char* format, Args... args)
{
    if (severity < log::attributes.LogSeverityLevel)
    {
        return;
    }

    if (nullptr == format)
    {
        return;
    }

    log::FormatAppLog(severity, app_id, format, args...);
}

template<typename... Args>
void PRD_Log(const Severity severity, const char* format, Args... args)
{
    if (severity < log::attributes.LogSeverityLevel)
    {
        return;
    }

    if (nullptr == format)
    {
        return;
    }

    log::FormatAppLog(severity, AppInstId::INVALID, format, args...);
}

}  // namespace prd

#endif

