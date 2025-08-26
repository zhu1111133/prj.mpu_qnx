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

/// @file         ucm/lib/log/stream.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_LOG_STREAM_H_
#define UCM_AAP_LIBRARY_LIB_LOG_STREAM_H_

#include <atomic>
#include <memory>
#include <cstddef>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/vector.h"
#include "ucm/lib/log/writer.h"
#include "ucm/lib/log/message.h"
#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/mem/stream_buf.h"
#include "ucm/lib/fun/source_location.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace log {

class Stream
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_LIB_UTL_Stream, Simple);
#endif

public:
    using StreamBuff = mem::StreamBuf<512U, true, false>;

    explicit Stream(std::ostream& ostream, StreamBuff& sbuff,
                    std::vector<std::unique_ptr<Writer>>& writers) noexcept;

    explicit Stream(ara::ARATypes::LogLevelType level, std::ostream& ostream,
                    StreamBuff& sbuff,
                    std::vector<std::unique_ptr<Writer>>& writers) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false)
    Stream(Stream&&)      = default;
    Stream(const Stream&) = delete;

    Stream& operator=(Stream&&)      = delete;
    Stream& operator=(const Stream&) = delete;

    ~Stream();
    // coverity[autosar_cpp14_m0_1_8_violation:FALSE]:#68036 This function is used to terminate the process of another function.
    void print() const noexcept {}

    /// @brief The method specializes on saving the location into
    /// the \ref Message
    void print(const fun::source_location& sloc) noexcept;

    /// @brief The method specializes on saving the log level into
    /// the \ref Message
    void print(ara::ARATypes::LogLevelType level) noexcept;

    /// @brief Anything that does not have specializer goes to the std::ostream
    template <class First, class... Rest>
    void print(const First& first, Rest&&... rest)
    {
        // RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "AZB-63018 - The enum is not used as an operand and a string is used instead", false);
        ostream_ << first;
        print(std::forward<Rest>(rest)...);
    }

    /// @brief Send send everythig to the printer, except for control sequences
    template <typename T>
    Stream& operator<<(T&& v) noexcept
    {
        print(std::forward<T>(v));
        return *this;
    }

    /// @brief Handle control sequences
    Stream& operator<<(std::ostream& (*f)(std::ostream&)) noexcept;

private:
    Message message_;
    StreamBuff& sbuff_;
    std::ostream& ostream_;
    std::vector<std::unique_ptr<Writer>>& writers_;
    static std::size_t seqnum_counter_;

    static std::size_t next_seqnum() noexcept;
};

}  // namespace log
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_LOG_STREAM_H_
