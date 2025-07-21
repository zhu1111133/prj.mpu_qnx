//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/utl/versioned_value/ucm/lib/utl/versioned_value.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__VERSIONED_VALUE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__VERSIONED_VALUE_H_

#include <limits>
#include <utility>
#include <type_traits>

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

template <class _T>
class VersionedValue final : virtual protected ucm::mock::Sequence
{
public:
    using value_type = _T;

    constexpr VersionedValue() = default;

    constexpr VersionedValue(const _T& value) : pair_(0, value) {}

    constexpr VersionedValue(std::size_t counter, const _T& value)
        : pair_(counter, value)
    {}

    VersionedValue(VersionedValue&&)                 = default;
    VersionedValue(VersionedValue const&)            = default;

    VersionedValue& operator=(VersionedValue&&)      = default;
    VersionedValue& operator=(VersionedValue const&) = default;

    ~VersionedValue()                                = default;

    VersionedValue& operator=(const _T& value)
    {
        pair_.second = value;
        pair_.first++;
        return *this;
    }

    VersionedValue& operator=(_T&& value)
    {
        pair_.second = std::move(value);
        pair_.first++;
        return *this;
    }

    _T& value() & noexcept { return pair_.second; }

    _T value() && noexcept { return std::move(pair_.second); }

    const _T& value() const& noexcept { return pair_.second; }

    std::size_t counter() const noexcept { return pair_.first; }

protected:
    std::pair<std::size_t, _T> pair_{};
};

template <class _T>
inline constexpr bool operator==(const VersionedValue<_T>& x, const _T& y)
{
    return x() == y;
}

template <class _T>
inline constexpr bool operator==(const _T& x, const VersionedValue<_T>& y)
{
    return x == y.value();
}

template <class _T>
inline constexpr bool operator==(const VersionedValue<_T>& x,
                                 const VersionedValue<_T>& y)
{
    return x.value() == y.value();
}

template <class _T>
inline constexpr bool operator!=(const VersionedValue<_T>& x,
                                 const VersionedValue<_T>& y)
{
    return !(x == y);
}

template <class _T>
inline constexpr bool operator<(const VersionedValue<_T>& x,
                                const VersionedValue<_T>& y)
{
    return x.value() < y.value();
}

template <class _T>
inline constexpr bool operator>(const VersionedValue<_T>& x,
                                const VersionedValue<_T>& y)
{
    return y < x;
}

template <class _T>
inline constexpr bool operator>=(const VersionedValue<_T>& x,
                                 const VersionedValue<_T>& y)
{
    return !(x < y);
}

template <class _T>
inline constexpr bool operator<=(const VersionedValue<_T>& x,
                                 const VersionedValue<_T>& y)
{
    return !(y < x);
}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__VERSIONED_VALUE_H_
