//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#ifndef SOMEIP_LIB_LOG_MANAGER_H
#define SOMEIP_LIB_LOG_MANAGER_H

#include "ara/core/string.h"
#include "ara/log/log_stream.h"
#include "ara/log/logger.h"
#include "ara/log/sync.h"
#include "compiler_utility.h"

#include <cstdio>
#include <cstring>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/types.h>
#include <thread>
#include <unistd.h>

#ifdef _POSIX_THREADS
#    include <array>
#    include <pthread.h>
#endif

namespace ara
{
namespace com
{
namespace someip
{
constexpr ara::log::LogLevel FATAL = ara::log::LogLevel::kFatal;
constexpr ara::log::LogLevel ERR   = ara::log::LogLevel::kError;
constexpr ara::log::LogLevel WARN  = ara::log::LogLevel::kWarn;
constexpr ara::log::LogLevel INFO  = ara::log::LogLevel::kInfo;
constexpr ara::log::LogLevel DEBUG = ara::log::LogLevel::kDebug;
constexpr ara::log::LogLevel TRACE = ara::log::LogLevel::kVerbose;

// Max length of thread name is 16
// https://man7.org/linux/man-pages/man3/pthread_setname_np.3.html
constexpr std::size_t THREAD_NAME_MAX_LENGTH = 16U;

/**
 * \brief log_manager Class that handles the display of various types of logs
 **/
class log_manager
{
public:
    /**
     * \brief Initializes ara::log::Logger
     */
    void init();

    /**
     * \brief Gets the instance of ara::log::Logger
     * \return ara::log::Logger* ara::log::Logger instance
     */
    ara::log::Logger* get_logger();

    /**
     * \brief Stops usage of ara::log
     */
    void stop();

    /**
     * \brief Gets the name of the file where the log is displayed
     * \param[in] f_fullpath Full path of file
     * \return ara::core::String Name of a file
     */
    static ara::core::String getBaseFilename(const ara::core::String& f_fullpath);

private:
    ara::log::Logger* m_pLogger{nullptr};
    bool m_stopped = false;
};

extern log_manager m_log_mgr;

/**
 * \brief Struct used for keeping information of the logs
 */
struct log_prefix
{
    const char* tag;
    const char* fn_name;
    const char* filename;
    uint32_t line_no;
};

/**
 * \brief Writes log_prefix parameter into message
 *
 * \param out Current internal message buffer
 * \param value Value to be appended to the internal message buffer
 * \return ara::log::LogStream& Updated internal message buffer
 */
inline ara::log::LogStream& operator<<(ara::log::LogStream& out, const log_prefix& value)
{
    std::ostringstream stream;
    ara::core::String prefix = "SOMEIP";
    stream << "[ " << prefix << " ]"
           << "[ threadID:" << std::setfill(' ') << std::setw(3) << std::dec << std::this_thread::get_id() << " ]"
           << "[ " << value.tag << " ]";
#ifdef _POSIX_THREADS
    pthread_t this_thread = pthread_self();
    std::array<char, THREAD_NAME_MAX_LENGTH> th_name{""};
    int rc = 0;
#    ifdef _QNX_
    rc = pthread_getname_np(this_thread, th_name.data(), static_cast<int>(th_name.size()));
#    else
    rc = pthread_getname_np(this_thread, th_name.data(), th_name.size());
#    endif
    if ((rc == 0) && (strnlen(th_name.data(), th_name.size()) != 0U))
    {
        stream << "[ " << th_name.data() << " ]";
    }
#endif

    // Add function details if function name is not an empty string
    if ((value.fn_name != NULL) && (value.fn_name[0] != '\0'))
    {
        stream << " " << value.fn_name << "()"
               << ":" << log_manager::getBaseFilename(value.filename) << ":" << value.line_no << " :";
    }
    return (out << stream.str().c_str());
}

} // namespace someip
} // namespace com
} // namespace ara

#define HEX_FORMAT(value) ara::log::HexFormat(value)

// Uncomment ara::log::Sync() for debug only
#define LOG_END() // ara::log::Sync()

/* RULECHECKER_comment(6, 1, check_macro_parameter_parentheses, "To keep the calculation order as designed", true) */
#define LOG_FATAL(fmt)                                                    \
    {                                                                     \
        ara::log::Logger* logger = m_log_mgr.get_logger();                \
        if ((logger != nullptr) && logger->IsEnabled(FATAL))              \
        {                                                                 \
            logger->LogFatal() << log_prefix{"FATAL", "", "", 0U} << fmt; \
        }                                                                 \
        LOG_END();                                                        \
    }

/* RULECHECKER_comment(6, 1, check_macro_parameter_parentheses, "To keep the calculation order as designed", true) */
#define LOG_ERROR(fmt)                                                    \
    {                                                                     \
        ara::log::Logger* logger = m_log_mgr.get_logger();                \
        if ((logger != nullptr) && logger->IsEnabled(ERR))                \
        {                                                                 \
            logger->LogError() << log_prefix{"ERROR", "", "", 0U} << fmt; \
        }                                                                 \
        LOG_END();                                                        \
    }

/* RULECHECKER_comment(6, 1, check_macro_parameter_parentheses, "To keep the calculation order as designed", true) */
#define LOG_WARN(fmt)                                                    \
    {                                                                    \
        ara::log::Logger* logger = m_log_mgr.get_logger();               \
        if ((logger != nullptr) && logger->IsEnabled(WARN))              \
        {                                                                \
            logger->LogWarn() << log_prefix{"WARN ", "", "", 0U} << fmt; \
        }                                                                \
        LOG_END();                                                       \
    }

/* RULECHECKER_comment(6, 1, check_macro_parameter_parentheses, "To keep the calculation order as designed", true) */
#define LOG_INFO(fmt)                                                    \
    {                                                                    \
        ara::log::Logger* logger = m_log_mgr.get_logger();               \
        if ((logger != nullptr) && logger->IsEnabled(INFO))              \
        {                                                                \
            logger->LogInfo() << log_prefix{"INFO ", "", "", 0U} << fmt; \
        }                                                                \
        LOG_END();                                                       \
    }

/* RULECHECKER_comment(6, 1, check_macro_parameter_parentheses, "To keep the calculation order as designed", true) */
#define LOG_DEBUG(fmt)                                                                                             \
    {                                                                                                              \
        ara::log::Logger* logger = m_log_mgr.get_logger();                                                         \
        if ((logger != nullptr) && logger->IsEnabled(DEBUG))                                                       \
        {                                                                                                          \
            logger->LogDebug() << log_prefix{"DEBUG", __func__, __FILE__, static_cast<uint32_t>(__LINE__)} << fmt; \
        }                                                                                                          \
        LOG_END();                                                                                                 \
    }

/* RULECHECKER_comment(6, 1, check_macro_parameter_parentheses, "To keep the calculation order as designed", true) */
#define LOG_TRACE(fmt)                                                                                               \
    {                                                                                                                \
        ara::log::Logger* logger = m_log_mgr.get_logger();                                                           \
        if ((logger != nullptr) && logger->IsEnabled(TRACE))                                                         \
        {                                                                                                            \
            logger->LogVerbose() << log_prefix{"TRACE", __func__, __FILE__, static_cast<uint32_t>(__LINE__)} << fmt; \
        }                                                                                                            \
        LOG_END();                                                                                                   \
    }

/**
 * \brief Macro for processing the strerror_r message for QNX
 * \param[in] errorType Log level (e.g. LOG_ERROR, LOG_TRACE, LOG_INFO..)
 * \param[in] log Log message
 * \param[in] logInvalidERROR Log message for invalid error
 */
#define STRERROR_R_QNX(errorType, log, logInvalidERROR)                       \
    {                                                                         \
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;                     \
        int ret_error{strerror_r(errno, error_msg.data(), error_msg.size())}; \
        if (EXPECT_LIKELY(!ret_error))                                        \
        {                                                                     \
            errorType(log);                                                   \
        }                                                                     \
        else                                                                  \
        {                                                                     \
            errorType(logInvalidERROR);                                       \
        }                                                                     \
    }

/**
 * \brief Macro for processing the strerror_r message for LINUX
 * \param[in] errorType Log level (e.g. LOG_ERROR, LOG_TRACE, LOG_INFO..)
 * \param[in] log Log message
 */
#define STRERROR_R_LINUX(errorType, log)                                              \
    {                                                                                 \
        ara::core::Array<char, ERROR_MSG_SIZE> error_msg;                             \
        const char* ret_error{strerror_r(errno, error_msg.data(), error_msg.size())}; \
        if (EXPECT_LIKELY(ret_error))                                                 \
        {                                                                             \
            errorType(log);                                                           \
        }                                                                             \
    }

/**
 * \brief Macro to determine error handling for strerror for LINUX or QNX
 * \param[in] errorType Log level (e.g. LOG_ERROR, LOG_TRACE, LOG_INFO..)
 * \param[in] logQNX Specific log error for QNX
 * \param[in] logLinux Specific log error for LINUX
 * \param[in] logInvalidERROR Log message for invalid error
 */
#ifdef _QNX_
#    define STRERROR_R_COMPILER(errorType, logQNX, logLinux, logInvalidERROR) \
        STRERROR_R_QNX(errorType, logQNX, logInvalidERROR)
#else
#    define STRERROR_R_COMPILER(errorType, logQNX, logLinux, logInvalidERROR) STRERROR_R_LINUX(errorType, logLinux)
#endif
#endif
