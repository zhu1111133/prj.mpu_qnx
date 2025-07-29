//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/utl/offset.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__OFFSET_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__OFFSET_H_

#include <limits>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/cpputils.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
class Offset
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_utl__Offset, CTor);
#endif

public:
    using type = T;

    constexpr Offset(T value) noexcept : address_{value} {}

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Offset(Offset&&) noexcept                 = default;
    Offset(Offset const&) noexcept            = default;

    Offset& operator=(Offset&&) noexcept      = default;
    Offset& operator=(Offset const&) noexcept = default;

    ~Offset()                                 = default;

    Offset& operator++() noexcept
    {
        ++address_;
        return *this;
    }

    Offset& operator--() noexcept
    {
        --address_;
        return *this;
    }

    Offset operator++(int) noexcept
    {
        auto val{address_};
        operator++();
        return val;
    }

    Offset operator--(int) noexcept
    {
        auto val{address_};
        operator--();
        return val;
    }

    Offset<T>& operator+=(const Offset<T>& rhs) noexcept
    {
        address_ += rhs();
        return *this;
    }

    Offset<T>& operator-=(const Offset<T>& rhs) noexcept
    {
        address_ -= rhs();
        return *this;
    }

    Offset<T>& operator+=(const T& rhs) noexcept
    {
        static_cast<void>(lib::fun::add_overflow(address_ , rhs , &address_));
        return *this;
    }

    Offset<T>& operator-=(const T& rhs) noexcept
    {
        static_cast<void>(lib::fun::sub_overflow(address_ , rhs , &address_));
        return *this;
    }

    T operator()() const noexcept { return address_; }
    T operator()(T value) const noexcept { return address_ + value; }
    T operator()(Offset<T> value) const noexcept { return address_ + value(); }

private:
    T address_;
};

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
inline bool operator<(const Offset<T>& lhs, const Offset<T>& rhs) noexcept
{
    return lhs() < rhs();
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline bool operator<(const Offset<T>& lhs, const U& rhs) noexcept
{
    return lhs() < static_cast<T>(rhs);
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline bool operator<(const U& lhs, const Offset<T>& rhs) noexcept
{
    return static_cast<T>(lhs) < rhs();
}

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
inline bool operator>(const Offset<T>& lhs, const Offset<T>& rhs) noexcept
{
    return lhs() > rhs();
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline bool operator>(const Offset<T>& lhs, const U& rhs) noexcept
{
    return lhs() > static_cast<T>(rhs);
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline bool operator>(const U& lhs, const Offset<T>& rhs) noexcept
{
    return static_cast<T>(lhs) > rhs();
}

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
inline bool operator<=(const Offset<T>& lhs, const Offset<T>& rhs) noexcept
{
    return !(lhs > rhs);
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline bool operator<=(const Offset<T>& lhs, const U& rhs) noexcept
{
    return !(lhs > rhs);
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline bool operator<=(const U& lhs, const Offset<T>& rhs) noexcept
{
    return !(lhs > rhs);
}

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
inline bool operator>=(const Offset<T>& lhs, const Offset<T>& rhs) noexcept
{
    return !(lhs < rhs);
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline bool operator>=(const Offset<T>& lhs, const U& rhs) noexcept
{
    return !(lhs < rhs);
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline bool operator>=(const U& lhs, const Offset<T>& rhs) noexcept
{
    return !(lhs < rhs);
}

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
inline bool operator==(const Offset<T>& lhs, const Offset<T>& rhs) noexcept
{
    return lhs() == rhs();
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline bool operator==(const Offset<T>& lhs, const U& rhs) noexcept
{
    return lhs() == static_cast<T>(rhs);
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline bool operator==(const U& lhs, const Offset<T>& rhs) noexcept
{
    return static_cast<T>(lhs) == rhs();
}

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
inline bool operator!=(const Offset<T>& lhs, const Offset<T>& rhs) noexcept
{
    return !(lhs == rhs);
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline bool operator!=(const Offset<T>& lhs, const U& rhs) noexcept
{
    return !(lhs == rhs);
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline bool operator!=(const U& lhs, const Offset<T>& rhs) noexcept
{
    return !(lhs == rhs);
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline U operator+(Offset<T> lhs, U rhs) noexcept
{
    U res{};
    static_cast<void>(lib::fun::add_overflow(lhs() , rhs , &res));
    return res;
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline U operator+(U lhs, const Offset<T>& rhs) noexcept
{
    U res{};
    static_cast<void>(lib::fun::add_overflow(lhs , rhs() , &res));
    return res;
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline U operator-(Offset<T> lhs, U rhs) noexcept
{
    return lhs() - rhs;
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline U operator-(U lhs, const Offset<T>& rhs) noexcept
{
    U res{};
    static_cast<void>(lib::fun::sub_overflow(lhs , rhs() , &res));
    return res;
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline U& operator-=(U& lhs, const Offset<T>& rhs) noexcept
{
    lhs -= rhs();
    return lhs;
}

template <
    typename T, typename U,
    std::enable_if_t<(std::is_integral<T>::value && std::is_integral<U>::value),
                     bool> = true>
inline U& operator+=(U& lhs, const Offset<T>& rhs) noexcept
{
    lhs += rhs();
    return lhs;
}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__OFFSET_H_
