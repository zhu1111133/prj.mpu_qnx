//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/ppl/token.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__TOKEN_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__TOKEN_H_

#include <array>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/mem/aligned_object.h"
#include "ucm/lib/ppl/types.h"
#include "ucm/lib/ppl/ident.h"

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class Token token.h ucm/lib/ppl/token.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief A signal/data Token for the PPL
///
class Token final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_ppl__Token, cstr_reply);
    FRIEND_TEST(Test__ucm_lib_ppl__Token, cstr_command);
    FRIEND_TEST(Test__ucm_lib_ppl__Token, cstr_direction);
    FRIEND_TEST(Test__ucm_lib_ppl__Token, ctor);
#endif

public:
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static std::size_t buffer_size{ops_buf_size};

    struct VBuffInfo
    {
        const std::size_t asize_{0U};
        std::size_t dsize_{0U};
        void* const arena_{nullptr};
    };

    struct CBuffInfo
    {
        std::size_t asize_{0U};
        std::size_t dsize_{0U};
        const void* arena_{nullptr};
    };

    enum class Reply : uint8_t
    {
        kError,
        kSuccess,
        kFailure,
        kTimeout,
    };

    static const char* cstr(Reply cname) noexcept;

    enum class Command : uint8_t
    {
        kPing,
        kQuit,
        kCData,
        kVData,
        kError,
        kCancel,
        kFinish,
    };

    static const char* cstr(Command cname) noexcept;

    enum class Direction : uint8_t
    {
        kForward,
        kBackward,
    };

    static const char* cstr(Direction cname) noexcept;

    explicit Token(key_type key) noexcept;

    Token(Token&&)      = delete;
    Token(const Token&) = delete;

    Token& operator=(Token&&)      = delete;
    Token& operator=(const Token&) = delete;

    ~Token() = default;

    key_type key() const noexcept;

    Reply reply() const noexcept;

    void reply(Reply cname) noexcept;

    Command command() const noexcept;

    void command(Command cname) noexcept;

    Direction direction() const noexcept;

    void direction(Direction cname) noexcept;

    VBuffInfo& vbuffer() noexcept;

    const VBuffInfo& vbuffer() const noexcept;

    const CBuffInfo& cbuffer() const noexcept;

    void cbuffer(const void* data, std::size_t size) noexcept;

private:
    key_type key_;
    Reply reply_;
    Command command_;
    Direction direction_;
    std::array<std::uint8_t, buffer_size> vbuffer_{};
    VBuffInfo vbuffinfo_;
    CBuffInfo cbuffinfo_;
};

inline key_type Token::key() const noexcept
{
    return key_;
}

inline Token::Reply Token::reply() const noexcept
{
    return reply_;
}

inline void Token::reply(Token::Reply cname) noexcept
{
    reply_ = cname;
}

inline Token::Command Token::command() const noexcept
{
    return command_;
}

inline void Token::command(Token::Command cname) noexcept
{
    command_ = cname;
}

inline Token::Direction Token::direction() const noexcept
{
    return direction_;
}

inline void Token::direction(Direction cname) noexcept
{
    direction_ = cname;
}

inline Token::VBuffInfo& Token::vbuffer() noexcept
{
    return vbuffinfo_;
}

inline const Token::VBuffInfo& Token::vbuffer() const noexcept
{
    return vbuffinfo_;
}

inline const Token::CBuffInfo& Token::cbuffer() const noexcept
{
    return cbuffinfo_;
}

inline void Token::cbuffer(const void* data, std::size_t size) noexcept
{
    cbuffinfo_ = CBuffInfo{size, size, data};
}

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__TOKEN_H_
