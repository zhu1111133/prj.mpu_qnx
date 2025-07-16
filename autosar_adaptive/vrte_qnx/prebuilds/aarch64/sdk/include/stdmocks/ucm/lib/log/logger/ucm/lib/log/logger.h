//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/log/logger.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmBG 2024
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

#include "ucm/mock/sequence.h"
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

class Logger final : virtual protected ucm::mock::Sequence
{
public:
    using Level = ara::ARATypes::LogLevelType;

    explicit Logger() { pop<void>(); }

    explicit Logger(const ctx::Profiler&) { pop<void>(); }

    Logger(const Logger&)            = delete;
    Logger& operator=(const Logger&) = delete;

    Logger(Logger&&) noexcept   = default;
    Logger& operator=(Logger&&) = default;

    ~Logger() = default;

    static void append_writer(std::unique_ptr<Writer>&&) { pop<void>(); }

    static void reset_writers() { pop<void>(); }

    template <class... Rest>
    static Stream
    sverbose(fun::source_location = fun::source_location::current(),
             Rest&&... rest) noexcept
    {
        return pop<Stream&&>();
    }

    template <class... Rest>
    static Stream sdebug(fun::source_location = fun::source_location::current(),
                         Rest&&... rest) noexcept
    {
        return pop<Stream&&>();
    }

    template <class... Rest>
    static Stream sinfo(fun::source_location = fun::source_location::current(),
                        Rest&&... rest) noexcept
    {
        return pop<Stream&&>();
    }

    template <class... Rest>
    static Stream
    swarning(fun::source_location = fun::source_location::current(),
             Rest&&... rest) noexcept
    {
        return pop<Stream&&>();
    }

    template <class... Rest>
    static Stream serror(fun::source_location = fun::source_location::current(),
                         Rest&&... rest) noexcept
    {
        return pop<Stream&&>();
    }

    template <class... Rest>
    static Stream sfatal(fun::source_location = fun::source_location::current(),
                         Rest&&... rest) noexcept
    {
        return pop<Stream&&>();
    }

    Stream operator()() noexcept { return pop<Stream&&>(); }

    template <class... Rest>
    Stream operator()(fun::source_location = fun::source_location::current(),
                      Rest&&... rest) noexcept
    {
        return pop<Stream&&>();
    }

    template <class... Rest>
    Stream verbose(fun::source_location = fun::source_location::current(),
                   Rest&&... rest) noexcept
    {
        return pop<Stream&&>();
    }

    template <class... Rest>
    Stream debug(fun::source_location = fun::source_location::current(),
                 Rest&&... rest) noexcept
    {
        return pop<Stream&&>();
    }

    template <class... Rest>
    Stream info(fun::source_location = fun::source_location::current(),
                Rest&&... rest) noexcept
    {
        return pop<Stream&&>();
    }

    template <class... Rest>
    Stream warning(fun::source_location = fun::source_location::current(),
                   Rest&&... rest) noexcept
    {
        return pop<Stream&&>();
    }

    template <class... Rest>
    Stream error(fun::source_location = fun::source_location::current(),
                 Rest&&... rest) noexcept
    {
        return pop<Stream&&>();
    }

    template <class... Rest>
    Stream fatal(fun::source_location = fun::source_location::current(),
                 Rest&&... rest) noexcept
    {
        return pop<Stream&&>();
    }

    static void loglevel(Writer::level_type) noexcept { pop<void>(); }

    Stream ucm_error(const OldError&) { return pop<Stream&&>(); }
    Stream ucm_error(const lib::err::Error&) { return pop<Stream&&>(); }
    Stream ucm_warning(const lib::err::Error&) { return pop<Stream&&>(); }

    static Stream create_stream() noexcept { return pop<Stream&&>(); }

    static Stream create_stream(const ara::ARATypes::LogLevelType) noexcept
    {
        return pop<Stream&&>();
    }

    static Stream
    create_stream(const ctx::Profiler&,
                  const ara::ARATypes::LogLevelType&) noexcept
    {
        return pop<Stream&&>();
    }
};

}  // namespace log
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_LOG_LOGGER_H_
