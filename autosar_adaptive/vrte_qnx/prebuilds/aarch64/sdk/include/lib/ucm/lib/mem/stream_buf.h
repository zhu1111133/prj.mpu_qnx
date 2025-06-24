// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/mem/stream_buf.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_MEM__STREAM_BUF_H_
#define UCMS_PLATFORM__UCM_LIB_MEM__STREAM_BUF_H_

#include <array>
#include <limits>
#include <streambuf>
#include <functional>
#include <cstring>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/abort.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace mem {

/// @class StreamBuf stream_buf.h ucm/lib/mem/stream_buf.h
/// @ingroup bosch_vrte_ucm_lib_mem
/// @brief std::streambuf successor for iostreams without dynamic memory.
/// The class overrides std::streambuf to provide C++ iostreams functionality
/// which does not require dynamic memory allocations.
/// Template arguments:
/// -# _Size The memory area available for writing.
/// -# _AutoNull If true it will adjust the buffer size to _Size + 1, and enable
/// functionality, which appends '\0' after every write to the buffer. Note
/// that the available for writing memory is still _Size bytes.
/// -# _AutoFlush If true it will cause the buffer to be flushed via the
/// fn_output functional. If false, writing to the StreamBuf will still report
/// success even if it is full. In this case an external controller should
/// manage the StreamBuf taking care of resetting its put area.
///
template <std::size_t _Size, bool _AutoNull = false, bool _AutoFlush = true>
class StreamBuf : public std::streambuf
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, ctor1);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, ctor2);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, flush1);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, flush2);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, flush3);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, sync1);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, sync2);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, overflow1);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, overflow2);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, overflow3);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, xsputn1);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, xsputn2);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, stream1);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, stream2);
    FRIEND_TEST(Test__ucm_lib_mem__StreamBuf, stream3);
#endif

    constexpr static std::size_t size_adj{_AutoNull ? 1U : 0U};

public:
    static constexpr std::size_t buff_size{_Size + size_adj};

    using buff_type = std::array<char_type, buff_size>;
    using fn_output = std::function<bool(const void* buff, std::size_t size)>;

    explicit StreamBuf() noexcept : std::streambuf{}
    {
        static_assert(buff_size <
                      static_cast<std::size_t>(std::numeric_limits<int>::max()),
                      "StreamBuf _Size exceeds maximum value");
        static_cast<void>(std::memset(&buffer_[0U], '\0', buff_size));
        // coverity[autosar_cpp14_m5_0_15_violation] #62176 - other alternatives lead to excess memory reallocation
        setp(buffer_.data(), buffer_.data() + buffer_.size() - size_adj);
    }

    explicit StreamBuf(fn_output&& output) noexcept : output_{std::move(output)}
    {
        setp(buffer_.data(), buffer_.data() + buffer_.size() - size_adj);
    }

    StreamBuf(StreamBuf&&)      = delete;
    StreamBuf(const StreamBuf&) = delete;

    StreamBuf& operator=(StreamBuf&&)      = delete;
    StreamBuf& operator=(const StreamBuf&) = delete;
    // RULECHECKER_comment(1, 1, check_dynamic_exception_specification, "AZB-48584 - base class implementation is also empty and exception handling is irrelevant.", false);
    ~StreamBuf() = default;

    /// @brief Return pointer to the data area
    const char_type* cdata() const noexcept { return buffer_.data(); }

    /// @brief Check if the buffer is empty.
    bool empty() const noexcept { return pptr() == pbase(); }

    /// @brief Return the current size of the buffer
    std::size_t cur_size() const noexcept
    {
        return static_cast<std::size_t>(pptr() - pbase());
    }

    /// @brief Return the current size of the buffer, without the size_adj
    constexpr std::size_t max_size() const noexcept { return _Size; }

    /// @brief Resets the buffer.
    // coverity[autosar_cpp14_m5_0_15_violation] #62176 - other alternatives lead to excess memory reallocation
    // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644: Because the implementation is designed not to overflow
    void reset() noexcept { pbump(static_cast<int>(pbase() - pptr())); }

protected:
    int_type overflow(int_type ch = traits_type::eof()) override
    {
        if (ch != traits_type::eof()) {
            // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644: Because the implementation is designed not to lose any data
            *pptr() = static_cast<char_type>(ch);
            pbump(1);
            if (_AutoNull) {
                *pptr() = '\0';
            }
        }
        return flush() ? ch : traits_type::eof();
    }

    // RULECHECKER_comment(1, 2, check_pragma_usage, "AZB-59047 - suppressed warnings because GCC gives a false warning", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstrict-overflow"
    std::streamsize xsputn(const char_type* s, std::streamsize count) override
    {
        std::streamsize written{0};
        std::streamsize incount{count};

        while (count > 0) {
            // coverity[autosar_cpp14_m5_0_15_violation] #62176 - other alternatives lead to excess memory reallocation
            std::streamsize space{epptr() - pptr()};
            if (space > 0) {
                std::streamsize chunk{std::min(space, count)};
                static_cast<void>(
                    std::memcpy(pptr(), s, static_cast<size_t>(chunk)));
                // coverity[autosar_cpp14_m5_0_15_violation] #62176 - other alternatives lead to excess memory reallocation
                // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
                s += chunk;
                count -= chunk;
                written += chunk;
                // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644: Because the implementation is designed not to lose data
                pbump(static_cast<int>(chunk));
                if (_AutoNull) {
                    *pptr() = '\0';
                }
            }

            if (count > 0) {
                if (not flush()) {
                    break;
                }
                if (not _AutoFlush) {
                    return incount;
                }
            }
        }

        return written;
    }
    // RULECHECKER_comment(1, 1, check_pragma_usage, "AZB-59047 - suppressed warnings because GCC gives a false warning", false);
#pragma GCC diagnostic pop

    int sync() override { return flush() ? 0 : -1; }

private:
    buff_type buffer_{};  ///< Underlying data area
    fn_output output_{};

    bool flush()
    {
        bool result{true};
        if (_AutoFlush) {
            // coverity[autosar_cpp14_m5_0_15_violation] #62176 - other alternatives lead to excess memory reallocation
            std::ptrdiff_t n{pptr() - pbase()};
            if (output_) {
                result = output_(buffer_.data(), static_cast<size_t>(n));
            }
            reset();
        }
        return result;
    }
};

}  // namespace mem
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_MEM__STREAM_BUF_H_
