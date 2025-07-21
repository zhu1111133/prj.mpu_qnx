//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/utl/versioned_value.h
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

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

template <class _T>
class VersionedValue final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_utl__VersionedValue, CTor);
#endif

public:
    using value_type = _T;

    constexpr VersionedValue() noexcept : pair_(0, 0) {};

    constexpr VersionedValue(const _T& value) noexcept : pair_(0, value) {}

    constexpr VersionedValue(std::size_t counter, const _T& value) noexcept
        : pair_(counter, value)
    {}

    VersionedValue(VersionedValue&&) noexcept = default;
    VersionedValue(VersionedValue const&) noexcept = default;

    VersionedValue& operator=(VersionedValue&&)  noexcept    = default;
    VersionedValue& operator=(VersionedValue const&) noexcept = default;

    ~VersionedValue()                                = default;

    VersionedValue& operator=(const _T& value) noexcept
    {
        pair_.second = value;
        pair_.first++;
        return *this;
    }

    VersionedValue& operator=(_T&& value) noexcept
    {
        pair_.second = std::move(value);
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644: Because the implementation is designed not to overflow
        pair_.first++;
        return *this;
    }

    VersionedValue& operator--() noexcept
    {
        --pair_.second;
        pair_.first++;
        return *this;
    }

    VersionedValue operator--(int) noexcept
    {
        VersionedValue tmp{*this};
        --*this;
        return tmp;
    }

    VersionedValue& operator++() noexcept
    {
        ++pair_.second;
        pair_.first++;
        return *this;
    }

    VersionedValue operator++(int) noexcept
    {
        VersionedValue tmp{*this};
        ++*this;
        return tmp;
    }

    void reset() noexcept { pair_.first = 0; }

    void reset(const _T& value) noexcept
    {
        pair_.second = value;
        pair_.first  = 0;
    }

    void reset(_T&& value) noexcept
    {
        pair_.second = std::move(value);
        pair_.first  = 0;
    }

    _T& value() & noexcept { return pair_.second; }

    _T value() && noexcept { return std::move(pair_.second); }

    const _T& value() const& noexcept { return pair_.second; }

    std::size_t counter() const noexcept { return pair_.first; }

protected:
    std::pair<std::size_t, _T> pair_{};
};

template <class _T1, class _T2>
inline constexpr bool operator==(const VersionedValue<_T1>& x, const _T2& y) noexcept
{
    return x.value() == y;
}

template <class _T1, class _T2>
inline constexpr bool operator==(const _T1& x, const VersionedValue<_T2>& y) noexcept
{
    return x == y.value();
}

template <class _T1, class _T2>
inline constexpr bool operator==(const VersionedValue<_T1>& x,
                                 const VersionedValue<_T2>& y) noexcept
{
    return x.value() == y.value();
}

template <class _T1, class _T2>
inline constexpr bool operator!=(const VersionedValue<_T1>& x, const _T2& y) noexcept
{
    return x.value() != y;
}

template <class _T1, class _T2>
inline constexpr bool operator!=(const _T1& x, const VersionedValue<_T2>& y) noexcept
{
    return x != y.value();
}

template <class _T1, class _T2>
inline constexpr bool operator!=(const VersionedValue<_T1>& x,
                                 const VersionedValue<_T2>& y) noexcept
{
    return !(x == y);
}

template <class _T1, class _T2>
inline constexpr bool operator<(const _T1& x, const VersionedValue<_T2>& y) noexcept
{
    return x < y.value();
}

template <class _T1, class _T2>
inline constexpr bool operator<(const VersionedValue<_T1>& y, const _T2& x) noexcept
{
    return y.value() < x;
}

template <class _T1, class _T2>
inline constexpr bool operator<(const VersionedValue<_T1>& x,
                                const VersionedValue<_T2>& y) noexcept
{
    return x.value() < y.value();
}

template <class _T1, class _T2>
inline constexpr bool operator>(const _T1& x, const VersionedValue<_T2>& y) noexcept
{
    return x > y.value();
}

template <class _T1, class _T2>
inline constexpr bool operator>(const VersionedValue<_T1>& y, const _T2& x) noexcept
{
    return y.value() > x;
}

template <class _T1, class _T2>
inline constexpr bool operator>(const VersionedValue<_T1>& x,
                                const VersionedValue<_T2>& y) noexcept
{
    return y < x;
}

template <class _T1, class _T2>
inline constexpr bool operator>=(const _T1& x, const VersionedValue<_T2>& y) noexcept
{
    return !(x < y);
}

template <class _T1, class _T2>
inline constexpr bool operator>=(const VersionedValue<_T1>& y, const _T2& x) noexcept
{
    return !(y < x);
}

template <class _T1, class _T2>
inline constexpr bool operator>=(const VersionedValue<_T1>& x,
                                 const VersionedValue<_T2>& y) noexcept
{
    return !(x < y);
}

template <class _T1, class _T2>
inline constexpr bool operator<=(const _T1& x, const VersionedValue<_T2>& y) noexcept
{
    return !(y < x);
}

template <class _T1, class _T2>
inline constexpr bool operator<=(const VersionedValue<_T1>& y, const _T2& x) noexcept
{
    return !(x < y);
}

template <class _T1, class _T2>
inline constexpr bool operator<=(const VersionedValue<_T1>& x,
                                 const VersionedValue<_T2>& y) noexcept
{
    return !(y < x);
}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__VERSIONED_VALUE_H_
