// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/utl/lifo.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__LIFO_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__LIFO_H_

#include <array>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

/// @brief Implementation of generic LIFO (a.k.a stack)
/// The class provides a generic implementation of LIFO storage.
template <class _Type, std::size_t _Size,
          std::enable_if_t<std::is_default_constructible<_Type>::value &&
                               std::is_nothrow_move_constructible<_Type>::value,
                           bool> = true>
class LIFO final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_utl__LIFO, CTor);
    FRIEND_TEST(Test__ucm_lib_utl__LIFO, func);
#endif

public:
    /// @brief Return the maximum size to which the LIFO can grow.
    constexpr std::size_t maxsize() const noexcept { return _Size; }

    using value_type             = _Type;
    using pointer_type           = _Type*;
    using cpointer_type          = const _Type*;

    LIFO()                       = default;

    LIFO(LIFO&&)                 = default;
    LIFO(LIFO const&)            = delete;

    LIFO& operator=(LIFO&&)      = default;
    LIFO& operator=(LIFO const&) = delete;

    ~LIFO()                      = default;

    /// @brief Push a value ontop of stack.
    bool push(_Type&& value) noexcept
    {
        if ((maxsize() == 0) or (sp_ > maxsize() - 1)) {
            return false;
        }
        stack_[sp_++] = std::move(value);
        return true;
    }

    /// @brief peek a value from the stack.
    const _Type* curr() const noexcept
    {
        if (sp_ > 0U) {
            return &stack_[sp_ - 1U];
        }
        return nullptr;
    }

    /// @brief peek a value from the stack.
    const _Type* prev() const noexcept
    {
        if (sp_ > 1U) {
            return &stack_[sp_ - 2U];
        }
        return nullptr;
    }

    /// @brief peek a value from the stack at give position.
    const _Type* peek(std::size_t at) const noexcept
    {
        if (at < sp_) {
            return &stack_[at];
        }
        return nullptr;
    }

    /// @brief Remove the top element from the stack.
    bool pop() noexcept
    {
        if (sp_ == 0U) {
            return false;
        }
        else {
            --sp_;
            return true;
        }
    }

    /// @brief Reset the stack to empty state.
    void reset() noexcept { sp_ = 0; }

    /// @brief Return the current stack size.
    std::size_t size() const noexcept { return sp_; }

private:
    std::size_t sp_{0U};
    std::array<_Type, _Size> stack_{};
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__LIFO_H_
