#pragma once

#include "ara/log/log_stream.h"
#include "compiler_utility.h"

#include <memory>
#include <sstream>
#include <string.h>
#include <unistd.h>

namespace ara
{
namespace com
{
namespace someip
{

class log_manager
{
public:
    void init();
    void stop();
};

extern log_manager m_log_mgr;

} // namespace someip
} // namespace com
} // namespace ara

#define HEX_FORMAT(value) ""
#define LOG_FATAL(fmt)
#define LOG_ERROR(fmt)
#define LOG_WARN(fmt)
#define LOG_INFO(fmt)
#define LOG_DEBUG(fmt)
#define LOG_TRACE(fmt)

#define STRERROR_R_QNX(errorType, log, logInvalidERROR)                        \
    {                                                                          \
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;                      \
        int ret_error {strerror_r(errno, error_msg.data(), error_msg.size())}; \
        if (EXPECT_LIKELY(!ret_error))                                         \
        {                                                                      \
            errorType(log);                                                    \
        }                                                                      \
        else                                                                   \
        {                                                                      \
            errorType(logInvalidERROR);                                        \
        }                                                                      \
    }
    
#define STRERROR_R_LINUX(errorType, log)                                               \
    {                                                                                  \
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;                              \
        const char* ret_error {strerror_r(errno, error_msg.data(), error_msg.size())}; \
        if (EXPECT_LIKELY(ret_error))                                                  \
        {                                                                              \
            errorType(log);                                                            \
        }                                                                              \
    }

#ifdef _QNX_
#    define STRERROR_R_COMPILER(errorType, logQNX, logLinux, logInvalidERROR) \
        STRERROR_R_QNX(errorType, logQNX, logInvalidERROR)
#else
#    define STRERROR_R_COMPILER(errorType, logQNX, logLinux, logInvalidERROR) \
        STRERROR_R_LINUX(errorType, logLinux)
#endif