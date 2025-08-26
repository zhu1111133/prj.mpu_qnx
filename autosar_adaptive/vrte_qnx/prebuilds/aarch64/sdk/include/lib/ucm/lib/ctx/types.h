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

/// @file         ucm/lib/ctx/types.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_PLATFORM__UCM_LIB_CTX__TYPES_H_
#define UCM_PLATFORM__UCM_LIB_CTX__TYPES_H_

#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ctx {

// clang-format off

template<typename C, typename T, typename Enable = void>
class GenericType {
    static_assert(std::is_same<T, void>::value,
                  "This template can only be instantiated for specific types.");
};

template<typename C, typename T>
class GenericType<C, T, typename std::enable_if<
                                    std::is_integral<T>::value>::type>
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ctx__Types, Integral);
    FRIEND_TEST(TestUT__ucm_lib_ctx__Types, ConstChar);
#endif

    // coverity[autosar_cpp14_a0_1_3_violation] This method should be part of the interface, it can be used later
    constexpr static T defvalue() noexcept { return static_cast<T>(0); }

public:
    GenericType() noexcept = default;

    template<typename U,
        std::enable_if_t<std::is_enum<U>::value, bool> = true>
    GenericType(U value) noexcept
        : value_{static_cast<T>(value)}
    {}

    template<typename U,
        std::enable_if_t<std::is_integral<U>::value, bool> = true>
    GenericType(U value) noexcept
        : value_{static_cast<T>(value)}
    {}

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    GenericType(GenericType&&)      = default;
    GenericType(const GenericType&) = default;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    GenericType& operator=(GenericType&&)      = default;
    GenericType& operator=(const GenericType&) = default;

    ~GenericType() = default;

    const T& operator()() const noexcept { return value_; }

private:
    T value_{defvalue()};
};

template<typename C>
class GenericType<C, const char*>
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ctx__Types, Integral);
    FRIEND_TEST(TestUT__ucm_lib_ctx__Types, ConstChar);
#endif

    // coverity[autosar_cpp14_a0_1_3_violation] This method should be part of the interface, it can be used later
    constexpr static const char* defvalue() noexcept { return "undefined"; }

public:
    constexpr GenericType() noexcept = default;

    constexpr GenericType(const char* value) noexcept
        : value_{value}
    {}

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    GenericType(GenericType&&)      = default;
    GenericType(const GenericType&) = default;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    GenericType& operator=(GenericType&&)      = default;
    GenericType& operator=(const GenericType&) = default;

    ~GenericType() = default;

    const char* operator()() const noexcept { return value_; }

private:
    const char* value_{defvalue()};
};

struct TransIdType{};
struct GroupIdType{};
struct PointIdType{};
struct UContextType{};
struct FacilityType{};

// clang-format on

}  // namespace ctx
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_PLATFORM__UCM_LIB_CTX__TYPES_H_
