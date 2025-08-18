//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/ppl/token/ucm/lib/ppl/token.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__TOKEN_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__TOKEN_H_

#include <array>
#include <memory>

#include "ucm/mock/sequence.h"
#include "ucm/lib/types.h"
#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/mem/aligned_object.h"
#include "ucm/lib/ppl/types.h"
#include "ucm/lib/ppl/ident.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class Token final : virtual protected ucm::mock::Sequence
{
public:
    constexpr static std::size_t buffer_size =
        fun::align_up(iob_size_max, usize_type(2));

    struct VBuffInfo
    {
        const std::size_t asize_{0};
        std::size_t dsize_{0};
        void* const arena_{nullptr};
    };

    struct CBuffInfo
    {
        std::size_t asize_{0};
        std::size_t dsize_{0};
        const void* arena_{nullptr};
    };

    enum class Reply : uint8_t
    {
        kError,
        kSuccess,
        kFailure,
        kTimeout,
    };

    static const char* cstr(Reply) noexcept { return ""; }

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

    static const char* cstr(Command) noexcept { return ""; }

    enum class Direction : uint8_t
    {
        kForward,
        kBackward,
    };

    static const char* cstr(Direction) noexcept { return ""; }

    explicit Token(key_type) noexcept {}

    Token(Token&&)      = delete;
    Token(const Token&) = delete;

    Token& operator=(Token&&)      = delete;
    Token& operator=(const Token&) = delete;

    ~Token() = default;

    key_type key() const noexcept { return pop<key_type>(); }

    Reply reply() const noexcept { return pop<Reply>(); }

    void reply(Reply) noexcept {}

    Command command() const noexcept { return pop<Command>(); }

    void command(Command) noexcept {};

    Direction direction() const noexcept { return pop<Direction>(); }

    void direction(Direction) noexcept {}

    VBuffInfo& vbuffer() noexcept { return pop<VBuffInfo&>(); }

    const VBuffInfo& vbuffer() const noexcept
    {
        return pop<const VBuffInfo&>();
    }

    const CBuffInfo& cbuffer() const noexcept
    {
        return pop<const CBuffInfo&>();
    }

    void cbuffer(const void*, std::size_t) noexcept {}
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__TOKEN_H_
