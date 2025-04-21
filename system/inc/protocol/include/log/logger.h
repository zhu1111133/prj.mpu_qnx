/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#ifndef INC_LOG_H
#define INC_LOG_H

#include <cstdio> /* PRQA S 5188 #RB_DEVIATION_PJ-W3_ascm_5188 */
#include <cstdlib>
#include <cmath>
#include <cstdarg>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <memory>
#include <type_traits>
#include <vector>
#include <unistd.h>
// #include <sys/syscall.h>
#include <libgen.h>
#include "inc_protocol/inc_logger.h"

#define WriteL(level) platform::inc::LogContextCapturer(level, basename(const_cast<char*>(std::string(__FILE__).c_str())), __builtin_FUNCTION(), static_cast<uint32_t>(__builtin_LINE()))
#define INC_LOGD WriteL(platform::inc::LogLevel::LDebug)
#define INC_LOGI WriteL(platform::inc::LogLevel::LInfo)
#define INC_LOGW WriteL(platform::inc::LogLevel::LWarn)
#define INC_LOGE WriteL(platform::inc::LogLevel::LError)

namespace platform {
namespace inc {

template<typename T>
std::string HexFormat(T value) {
    static_assert(std::is_integral<T>::value, "Template type must be an integral type");
    
    const bool is_negative = value < 0;

    std::stringstream ss;
    
    if (is_negative) {
        ss << "-0x" << std::hex << std::uppercase << static_cast<uint32_t>(std::abs(value));
    } else {
        ss << "0x" << std::hex << std::uppercase << static_cast<uint32_t>(value);
    }
    return ss.str();
}

class ThreadHelper final
{
public:
    static void setThreadName(const std::string& name);
    static std::string getThreadName();
    static uint64_t getCurrentThreadId();
};

class LogContext : public std::ostringstream
{
public:
    using Ptr = std::shared_ptr<LogContext>;

    LogContext(const char* file, const char* function, uint32_t line);
};

class LogContextCapturer /*PRQA S 2118 EOF*/
{
public:
    using Ptr = std::shared_ptr<LogContextCapturer>;

    /// Explicit parameterized constructor
    explicit LogContextCapturer() noexcept = default;
    LogContextCapturer(LogLevel level, const char* file, const char* function, uint32_t line);

    /// Copy Semantics
    LogContextCapturer(const LogContextCapturer& that) = default;
    /// Move Semantics
    LogContextCapturer(LogContextCapturer&& that) noexcept = default;
    /// Copy Semantics
    LogContextCapturer& operator=(const LogContextCapturer&) = default;
    /// Move Semantics
    LogContextCapturer& operator=(LogContextCapturer&&) = default;

    /// Virtual destructor
    virtual ~LogContextCapturer();

    /// @brief send send everythig to the context, except for control sequences
    // PRQA S 2072 EOF # RB_DEVIATION_PJ-W3_qacpp_2072
    // PRQA S 2070 EOF # RB_DEVIATION_PJ-W3_qacpp_2070
    // PRQA S 4222 EOF # RB_DEVIATION_PJ-W3_qacpp_4222
    template <typename T>
    LogContextCapturer& operator<<(T&& data)
    {
        /* PRQA S 3840 EOF # RB_DEVIATION_PJ-W3_qacpp_3840 */
        if (nullptr == m_context) {
            return *this;
        }

        (*m_context) << std::forward<T>(data); /*PRQA S 3840 ++*/
        return *this;
    }

    /// @brief Handle control sequences
    // PRQA S 2023 EOF # RB_DEVIATION_PJ-W3_qacpp_2023
    LogContextCapturer& operator<<(std::ostream& (*f)(std::ostream&)) noexcept;

    static void setLogger(std::shared_ptr<inc_logger> logger)
    {
        m_logger = logger;
    }

private:
    static std::shared_ptr<inc_logger> m_logger;
    LogLevel m_level;
    std::shared_ptr<LogContext> m_context;
};


constexpr uint32_t PROGRESS_ID_LENGTH = 3;
constexpr uint32_t THREAD_NAME_LENGTH = 15;
constexpr uint32_t FILENAME_LENGTH    = 20;
constexpr uint32_t CODE_LINE_LENGTH   = 5;
constexpr uint32_t FUN_NAME_LENGTH    = 25;

class IncLogUtil {
public:
    static IncLogUtil& getInstance()
    {
        static IncLogUtil _instance;  /* PRQA S 2328 #RB_DEVIATION_PJ-W3_qacpp_2328 */
        return _instance;
    }
    void traceMsgData(const uint8_t* msg_buf, uint32_t msg_len);
    void traceMsgData(const std::vector<uint8_t>& msg_data);
private:
    IncLogUtil() = default;
    ~IncLogUtil() = default;

    IncLogUtil(const IncLogUtil&);
    IncLogUtil& operator=(const IncLogUtil&)&;
};

}
}

#endif
