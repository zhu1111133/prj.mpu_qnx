//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/utl/lifo/ucm/lib/utl/lifo.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__LIFO_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__LIFO_H_

#include <array>
#include <type_traits>

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

template <class _Type, std::size_t _Size,
          std::enable_if_t<std::is_default_constructible<_Type>::value &&
                               std::is_nothrow_move_constructible<_Type>::value,
                           bool> = true>
class LIFO final : virtual protected ucm::mock::Sequence
{
public:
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

    bool push(_Type&&) noexcept { return pop<bool>(); }

    const _Type* curr() const noexcept { return pop<const _Type*>(); }

    const _Type* prev() const noexcept { return pop<const _Type*>(); }

    bool pop() noexcept { return pop<bool>(); }

    void reset() noexcept {}

    std::size_t size() const noexcept { return pop<std::size_t>(); }
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__LIFO_H_
