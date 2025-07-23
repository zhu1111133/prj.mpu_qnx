// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH.  All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/log/logger.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_LOG_LOGGER_H_
#define UCM_AAP_LIBRARY_LIB_LOG_LOGGER_H_

#include "ucm/lib/fun/vector.h"
#include <memory>
#include "ucm/lib/fun/string.h"
#include <utility>
#include <cstddef>
#include <iomanip>
#include <iostream>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/error.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/log/stream.h"
#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/fun/source_location.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace log {

class Logger final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_log_Logger, CTor);
    FRIEND_TEST(Test_ucm_lib_log_Logger, methods);
    FRIEND_TEST(Test_ucm_lib_log_Logger, ucm_logs);
    FRIEND_TEST(Test_logger_CT, Loglevel);
    FRIEND_TEST(Test_logger_CT, MultiWriter);
    FRIEND_TEST(Test_logger_CT, UcmErrors);
    FRIEND_TEST(Test_ref_logger_CT, Loglevel);
    FRIEND_TEST(Test_ref_logger_CT, UcmErrors);
    FRIEND_TEST(Test_ref_logger_CT, ThreadSpecificLog);
    FRIEND_TEST(Test_ref_logger_CT, pthread_getspecific);
#endif
    static void print(Stream& stream) noexcept { stream << std::dec; }

    template <class First, class... Rest>
    static void print(Stream& stream, First first, Rest&&... rest) noexcept
    {
        stream << first;
        print(stream, std::forward<Rest>(rest)...);
    }

public:
    using Level = ara::ARATypes::LogLevelType;

    static void init() noexcept;

    static void fini() noexcept;

    static Logger* tls_tlogger() noexcept;

    explicit Logger();

    Logger(const Logger&)            = delete;
    Logger& operator=(const Logger&) = delete;

    Logger(Logger&&) noexcept   = default;
    Logger& operator=(Logger&&) = default;

    ~Logger() = default;

    static void append_writer(std::unique_ptr<Writer>&& writer);

    static void reset_writers();

    template <class... Rest>
    static Stream
    sverbose(fun::source_location sloc = fun::source_location::current(),
             Rest&&... rest) noexcept
    {
        Stream stream{create_stream(ara::ARATypes::LogLevelType::kVerbose)};
        stream << sloc;
        print(stream, std::forward<Rest>(rest)...);
        return stream;
    }

    template <class... Rest>
    static Stream
    sdebug(fun::source_location sloc = fun::source_location::current(),
           Rest&&... rest) noexcept
    {
        Stream stream{create_stream(ara::ARATypes::LogLevelType::kDebug)};
        stream << sloc;
        print(stream, std::forward<Rest>(rest)...);
        return stream;
    }

    template <class... Rest>
    static Stream
    sinfo(fun::source_location sloc = fun::source_location::current(),
          Rest&&... rest) noexcept
    {
        Stream stream{create_stream(ara::ARATypes::LogLevelType::kInfo)};
        stream << sloc;
        print(stream, std::forward<Rest>(rest)...);
        return stream;
    }

    template <class... Rest>
    static Stream
    swarning(fun::source_location sloc = fun::source_location::current(),
             Rest&&... rest) noexcept
    {
        Stream stream{create_stream(ara::ARATypes::LogLevelType::kWarning)};
        stream << sloc;
        print(stream, std::forward<Rest>(rest)...);
        return stream;
    }

    template <class... Rest>
    static Stream
    serror(fun::source_location sloc = fun::source_location::current(),
           Rest&&... rest) noexcept
    {
        Stream stream{create_stream(ara::ARATypes::LogLevelType::kError)};
        stream << sloc;
        print(stream, std::forward<Rest>(rest)...);
        return stream;
    }

    template <class... Rest>
    static Stream
    sfatal(fun::source_location sloc = fun::source_location::current(),
           Rest&&... rest) noexcept
    {
        Stream stream{create_stream(ara::ARATypes::LogLevelType::kFatal)};
        stream << sloc;
        print(stream, std::forward<Rest>(rest)...);
        return stream;
    }

    Stream operator()() noexcept;

    template <class... Rest>
    Stream
    operator()(fun::source_location sloc = fun::source_location::current(),
               Rest&&... rest) const noexcept
    {
        Stream stream{create_stream()};
        stream << sloc;
        print(stream, std::forward<Rest>(rest)...);
        return stream;
    }

    template <class... Rest>
    Stream verbose(fun::source_location sloc = fun::source_location::current(),
                   Rest&&... rest) const noexcept
    {
        Stream stream{create_stream(ara::ARATypes::LogLevelType::kVerbose)};
        stream << sloc;
        print(stream, std::forward<Rest>(rest)...);
        return stream;
    }

    template <class... Rest>
    Stream debug(fun::source_location sloc = fun::source_location::current(),
                 Rest&&... rest) const noexcept
    {
        Stream stream{create_stream(ara::ARATypes::LogLevelType::kDebug)};
        stream << sloc;
        print(stream, std::forward<Rest>(rest)...);
        return stream;
    }

    template <class... Rest>
    Stream info(fun::source_location sloc = fun::source_location::current(),
                Rest&&... rest) const noexcept
    {
        Stream stream{create_stream(ara::ARATypes::LogLevelType::kInfo)};
        stream << sloc;
        print(stream, std::forward<Rest>(rest)...);
        return stream;
    }

    template <class... Rest>
    Stream warning(fun::source_location sloc = fun::source_location::current(),
                   Rest&&... rest) const noexcept
    {
        Stream stream{create_stream(ara::ARATypes::LogLevelType::kWarning)};
        stream << sloc;
        print(stream, std::forward<Rest>(rest)...);
        return stream;
    }

    template <class... Rest>
    Stream error(fun::source_location sloc = fun::source_location::current(),
                 Rest&&... rest) const noexcept
    {
        Stream stream{create_stream(ara::ARATypes::LogLevelType::kError)};
        stream << sloc;
        print(stream, std::forward<Rest>(rest)...);
        return stream;
    }

    template <class... Rest>
    Stream fatal(fun::source_location sloc = fun::source_location::current(),
                 Rest&&... rest) const noexcept
    {
        Stream stream{create_stream(ara::ARATypes::LogLevelType::kFatal)};
        stream << sloc;
        print(stream, std::forward<Rest>(rest)...);
        return stream;
    }

    static void loglevel(Writer::level_type value) noexcept;

    static Logger& default_logger() noexcept;

    Stream ucm_error(const OldError& err);
    Stream ucm_error(const lib::err::Error& err);
    Stream ucm_warning(const lib::err::Error& err);

    static Stream create_stream() noexcept;

    static Stream create_stream(ara::ARATypes::LogLevelType level) noexcept;

private:
    static std::vector<std::unique_ptr<Writer>> writers_;

    Stream ucm_error(Level level, const OldError& err);
    Stream ucm_error(Level level, const lib::err::Error& err);
};

}  // namespace log
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_LOG_LOGGER_H_
