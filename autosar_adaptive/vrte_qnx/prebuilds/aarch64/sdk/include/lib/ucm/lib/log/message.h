// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/log/message.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_LOG_MESSAGE_H_
#define UCM_AAP_LIBRARY_LIB_LOG_MESSAGE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/types.h"
#include "ucm/lib/types.h"
#include "ucm/lib/ctx/profiler.h"
#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/fun/source_location.h"
#include "ucm/lib/utl/clock_monotonic.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace log {

class Message
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_log_Message, method);
    FRIEND_TEST(Test_ucm_lib_log_Message, level_str);
#endif

public:
    explicit Message(ara::ARATypes::LogLevelType level,
                     const ctx::Profiler::Data& context,
                     std::size_t seq) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    Message(Message&&) noexcept = default;
    Message(const Message&)     = default;

    Message& operator=(Message&&)      = default;
    Message& operator=(const Message&) = default;

    ~Message() = default;

    bool valid() const noexcept;

    bool sloc_valid() const noexcept;

    const ara::ARATypes::LogLevelType& level() const noexcept;

    const char* level_str() const noexcept;

    const char* text() const noexcept;

    const ctx::Profiler::Data& context() const noexcept;

    std::size_t sequence_number() const noexcept;

    const timestamp_type& timestamp() const noexcept;

    const fun::source_location& source_location() const noexcept;

    Message& operator=(const char* rhs) noexcept;

    Message& operator=(const ctx::Profiler::Data& rhs) noexcept;

    Message& operator=(const fun::source_location& rhs) noexcept;

    Message& operator=(const ara::ARATypes::LogLevelType& rhs) noexcept;

private:
    std::size_t seqnum_;
    bool sloc_valid_{false};
    ctx::Profiler::Data context_{};
    const char* text_{nullptr};
    fun::source_location sloc_{};
    timestamp_type timestamp_{0, 0};
    ara::ARATypes::LogLevelType level_{ara::ARATypes::LogLevelType::kDebug};
};

inline bool Message::valid() const noexcept
{
    return (text_ != nullptr) or sloc_valid_;
}

inline bool Message::sloc_valid() const noexcept
{
    return sloc_valid_;
}

inline const ara::ARATypes::LogLevelType& Message::level() const noexcept
{
    return level_;
}

inline const char* Message::text() const noexcept
{
    return text_;
}

inline const ctx::Profiler::Data& Message::context() const noexcept
{
    return context_;
}

inline std::size_t Message::sequence_number() const noexcept
{
    return seqnum_;
}

inline const fun::source_location& Message::source_location() const noexcept
{
    return sloc_;
}

inline const timestamp_type& Message::timestamp() const noexcept
{
    return timestamp_;
}

inline Message& Message::operator=(const char* rhs) noexcept
{
    text_ = rhs;
    return *this;
}

inline Message& Message::operator=(const ctx::Profiler::Data& rhs) noexcept
{
    context_ = rhs;
    return *this;
}

inline Message& Message::operator=(const fun::source_location& rhs) noexcept
{
    sloc_       = rhs;
    sloc_valid_ = true;
    return *this;
}

inline Message&
Message::operator=(const ara::ARATypes::LogLevelType& rhs) noexcept
{
    level_ = rhs;
    return *this;
}

}  // namespace log
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_LOG_MESSAGE_H_
