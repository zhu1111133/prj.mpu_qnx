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

class log_manager
{
public:
    void init();
    ara::log::Logger* get_logger();
    void stop();
    static ara::core::String getBaseFilename(const ara::core::String& f_fullpath);

private:
    ara::log::Logger* m_pLogger{nullptr};
    bool m_stopped = false;
};

extern log_manager m_log_mgr;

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

#ifdef VERSION_2
    return (out << stream.str().c_str());
#else
    return (out << ara::core::StringView(stream.str().c_str()));
#endif
}

#ifndef VERSION_2
/**
 * \brief Writes char* parameter into message
 *
 * \param out Current internal message buffer
 * \param value Value to be appended to the internal message buffer
 * \return ara::log::LogStream& Updated internal message buffer
 */
inline ara::log::LogStream& operator<<(ara::log::LogStream& out, const char*& value)
{
    return (out << ara::core::StringView(value));
}

/**
 * \brief Writes <template> value parameter into message
 *
 * \param out Current internal message buffer
 * \param value Value to be appended to the internal message buffer
 * \return ara::log::LogStream& Updated internal message buffer
 */
template<typename T>
inline ara::log::LogStream& operator<<(ara::log::LogStream& out, T value)
{
    return (out << ara::core::StringView(std::to_string(value).c_str()));
}

#endif

} // namespace someip
} // namespace com
} // namespace ara

#define HEX_FORMAT(value) ara::log::HexFormat(value)

/* RULECHECKER_comment(6, 1, check_macro_parameter_parentheses, "To keep the calculation order as designed", true) */
#define LOG_FATAL(fmt)                                                    \
    {                                                                     \
        ara::log::Logger* logger = m_log_mgr.get_logger();                \
        if ((logger != nullptr) && logger->IsEnabled(FATAL))           \
        {                                                                 \
            logger->LogFatal() << log_prefix{"FATAL", "", "", 0U} << fmt; \
        }                                                                 \
    }

/* RULECHECKER_comment(6, 1, check_macro_parameter_parentheses, "To keep the calculation order as designed", true) */
#define LOG_ERROR(fmt)                                                    \
    {                                                                     \
        ara::log::Logger* logger = m_log_mgr.get_logger();                \
        if ((logger != nullptr) && logger->IsEnabled(ERR))             \
        {                                                                 \
            logger->LogError() << log_prefix{"ERROR", "", "", 0U} << fmt; \
        }                                                                 \
    }

/* RULECHECKER_comment(6, 1, check_macro_parameter_parentheses, "To keep the calculation order as designed", true) */
#define LOG_WARN(fmt)                                                    \
    {                                                                    \
        ara::log::Logger* logger = m_log_mgr.get_logger();               \
        if ((logger != nullptr) && logger->IsEnabled(WARN))           \
        {                                                                \
            logger->LogWarn() << log_prefix{"WARN ", "", "", 0U} << fmt; \
        }                                                                \
    }

/* RULECHECKER_comment(6, 1, check_macro_parameter_parentheses, "To keep the calculation order as designed", true) */
#define LOG_INFO(fmt)                                                    \
    {                                                                    \
        ara::log::Logger* logger = m_log_mgr.get_logger();               \
        if ((logger != nullptr) && logger->IsEnabled(INFO))           \
        {                                                                \
            logger->LogInfo() << log_prefix{"INFO ", "", "", 0U} << fmt; \
        }                                                                \
    }

/* RULECHECKER_comment(6, 1, check_macro_parameter_parentheses, "To keep the calculation order as designed", true) */
#define LOG_DEBUG(fmt)                                                                                             \
    {                                                                                                              \
        ara::log::Logger* logger = m_log_mgr.get_logger();                                                         \
        if ((logger != nullptr) && logger->IsEnabled(DEBUG))                                                    \
        {                                                                                                          \
            logger->LogDebug() << log_prefix{"DEBUG", __func__, __FILE__, static_cast<uint32_t>(__LINE__)} << fmt; \
        }                                                                                                          \
    }

/* RULECHECKER_comment(6, 1, check_macro_parameter_parentheses, "To keep the calculation order as designed", true) */
#define LOG_TRACE(fmt)                                                                                               \
    {                                                                                                                \
        ara::log::Logger* logger = m_log_mgr.get_logger();                                                           \
        if ((logger != nullptr) && logger->IsEnabled(TRACE))                                                      \
        {                                                                                                            \
            logger->LogVerbose() << log_prefix{"TRACE", __func__, __FILE__, static_cast<uint32_t>(__LINE__)} << fmt; \
        }                                                                                                            \
    }

#endif
