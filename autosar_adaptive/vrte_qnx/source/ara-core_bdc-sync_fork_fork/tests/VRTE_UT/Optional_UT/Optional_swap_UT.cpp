//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "gtest/gtest.h"

#undef USE_ARA_CORE
#define USE_ARA_CORE true

#if USE_ARA_CORE

#include "ara/core/optional.h"
#include "ara/core/vector.h"
using namespace ara::core;
using ara::core::in_place;
using ara::core::internal::is_nothrow_swappable;
using ara::core::internal::is_swappable;
#define opt_t ara::core::Optional

#else
// using namespace std;
#include <optional>
using std::in_place;
#define opt_t std::optional

#endif

namespace core_optional_swap_ut {
/// @brief Unit/Component/Binary Tests for Optional class swap functionality
///
/// @page OptionalSwapUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OptionalSwapTest
///     :id: TS_UT_TS_CT_TS_BT_OPTIONALSWAP
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_OPTIONALSWAP
///     :tests: SWS_CORE_01096, SC_ARA_CORE_RETURN_VALUE,
///             SB_CORETYPES, PUB_CORE_OPTIONAL_INTERFACE
///     :tags: test_req_based, test_interface
///
///     **Test Goal:**
///
///         Verify the behavior of the ``swap()`` API overload for the Optional type in different scenarios.
///
///     .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///        :project: ara-core
///
///     **Test Cases:**
///
///         .. doxygenpage:: OptionalSwapUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

/// @page OptionalSwapUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class swap functionality.
///
/// *Methods under Test:*
///
///    ``ara::core::swap(Optional<T>& lhs, Optional<T>& rhs) noexcept(noexcept(lhs.swap(rhs)))``
///
///    ``ara::core::swap(Optional<T>& lhs, Optional<T>& rhs)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_swap_ut::TEST(OptionalSwapTest, Swap_OptionalInt_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_01096`.
///
/// ========= =========================================== =========================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== =========================================
///     1     Swap two empty Optionals.                   Both Optionals remain empty.
///     2     Swap one empty and one non-empty Optional.  State and Value of Optionals are swapped.
///     3     Swap two non-empty Optionals.               Values of Optionals are swapped.
/// ========= =========================================== =========================================
///
/// @endverbatim
/// @}
TEST(OptionalSwapTest, Swap_OptionalInt_Success) {
    using O = opt_t<int>;
    {
        O o1, o2;
        swap(o1, o2);
        ASSERT_FALSE(o1);
        ASSERT_FALSE(o2);
    }
    {
        O o1{1}, o2;
        swap(o1, o2);
        ASSERT_FALSE(o1);
        ASSERT_TRUE(o2);
        ASSERT_EQ(1, *o2);
    }
    {
        O o1, o2{1};
        swap(o1, o2);
        ASSERT_TRUE(o1);
        ASSERT_FALSE(o2);
        ASSERT_EQ(1, *o1);
    }
    {
        O o1{3}, o2{1};
        swap(o1, o2);
        ASSERT_TRUE(o1);
        ASSERT_TRUE(o2);
        ASSERT_EQ(1, *o1);
        ASSERT_EQ(3, *o2);
    }
}

/// @page OptionalSwapUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class swap functionality with vector type.
///
/// *Methods under Test:*
///
///    ``ara::core::swap(Optional<T>& lhs, Optional<T>& rhs) noexcept(noexcept(lhs.swap(rhs)))``
///
///    ``ara::core::swap(Optional<T>& lhs, Optional<T>& rhs)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_swap_ut::TEST(OptionalSwapTest, Swap_OptionalVector_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_01096`.
///
/// ========= =========================================== =========================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== =========================================
///     1     Swap two empty Optionals.                   Both Optionals remain empty.
///     2     Swap one empty and one non-empty Optional.  State and Value of Optionals are swapped.
///     3     Swap two non-empty Optionals.               Values of Optionals are swapped.
/// ========= =========================================== =========================================
///
/// @endverbatim
/// @}
TEST(OptionalSwapTest, Swap_OptionalVector_Success) {
    using O = opt_t<std::vector<int>>;
    {
        O o1, o2;
        swap(o1, o2);
        ASSERT_FALSE(o1);
        ASSERT_FALSE(o2);
    }
    {
        O o1(in_place, {1}), o2;
        swap(o1, o2);
        ASSERT_FALSE(o1);
        ASSERT_TRUE(o2);
        ASSERT_EQ(1, o2->at(0));
    }
    {
        O o1, o2(in_place, {1});
        swap(o1, o2);
        ASSERT_TRUE(o1);
        ASSERT_FALSE(o2);
        ASSERT_EQ(1, o1->at(0));
    }
    {
        O o1(in_place, {3}), o2(in_place, {1});
        swap(o1, o2);
        ASSERT_TRUE(o1);
        ASSERT_TRUE(o2);
        ASSERT_EQ(1, o1->at(0));
        ASSERT_EQ(3, o2->at(0));
    }
}

struct NothrowSwappable {};

struct SwappableNotNothrow {};
void swap(SwappableNotNothrow&, SwappableNotNothrow&) noexcept(false);

struct NotMoveConstructible {
    NotMoveConstructible(NotMoveConstructible&&) = delete;
};

struct SwapDeleted { };
void swap(SwapDeleted&, SwapDeleted&) = delete;

struct NotConstructible {
    NotConstructible() {}
    ~NotConstructible() {}
    NotConstructible(const NotConstructible&) = delete;
    NotConstructible(NotConstructible&&) = delete;
};

namespace NSTest {
struct NamespacedStruct {
    NamespacedStruct(int j) : i(j) {
    }
    int i = 0;
    bool swapped = false;
};

void swap(NamespacedStruct& lhs, NamespacedStruct& rhs) noexcept {
    std::swap(lhs.i, rhs.i);
    lhs.swapped = true;
    rhs.swapped = true;
}
}  // namespace NSTest

/// @page OptionalSwapUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Check if types are swappable, nothrow swappable & verify swap operation between two core::Optional objects containing these types.
///
/// *Methods under Test:*
///
///    ``ara::core::swap(Optional<T>& lhs, Optional<T>& rhs) noexcept(noexcept(lhs.swap(rhs)))``
///
///    ``ara::core::swap(Optional<T>& lhs, Optional<T>& rhs)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_swap_ut::TEST(OptionalSwapTest, Check_If_Swappable_And_NothrowSwappable)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_01096`.
///
/// ========= =========================================== ===============================================================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ===============================================================================
///     1     Check nothrow swappability for              `is_nothrow_swappable<NothrowSwappable>::value` should be true.
///           NothrowSwappable type.
///     2     Check swappability and nothrow              `is_swappable<SwappableNotNothrow>::value` should be true.
///           swappability for SwappableNotNothrow type.  `is_nothrow_swappable<SwappableNotNothrow>::value` should be false.
///                                                       `is_swappable<opt_t<SwappableNotNothrow>>::value` should be true.
///                                                       `is_nothrow_swappable<opt_t<SwappableNotNothrow>>::value` should be false.
///     3     Check non-move constructibility for         `is_swappable<NotMoveConstructible>::value` should be false.
///           NotMoveConstructible type.                  `is_swappable<opt_t<NotMoveConstructible>>::value` should be false.
///     4     Check non-swappability for SwapDeleted      `is_swappable<SwapDeleted>::value` should be false.
///           type.                                       `is_swappable<opt_t<SwapDeleted>>::value` should be false.
///     5     Check non-swappability for                  `is_swappable<NotConstructible>::value` should be false.
///           NotConstructible type.                      `is_swappable<opt_t<NotConstructible>>::value` should be false.
///     6     Check swap operation between two            swap operation successful with all expectations passing & contents exchanged.
///           core::Optional objects containing the above
///           types.
/// ========= =========================================== ===============================================================================
///
/// @endverbatim
/// @}
TEST(OptionalSwapTest, Check_If_Swappable_And_NothrowSwappable) {
    ASSERT_FALSE(is_swappable<const int&>::value());

    ASSERT_FALSE(is_swappable<int[]>::value());

    ASSERT_TRUE(is_nothrow_swappable<int>::value);
    ASSERT_TRUE(is_nothrow_swappable<opt_t<int>>::value);

    ASSERT_TRUE(is_nothrow_swappable<NothrowSwappable>::value);
    ASSERT_TRUE(is_nothrow_swappable<opt_t<NothrowSwappable>>::value);

    ASSERT_TRUE(is_swappable<SwappableNotNothrow>::value());
    ASSERT_FALSE(is_nothrow_swappable<SwappableNotNothrow>::value);
    ASSERT_TRUE(is_swappable<opt_t<SwappableNotNothrow>>::value());
    ASSERT_FALSE(is_nothrow_swappable<opt_t<SwappableNotNothrow>>::value);

    ASSERT_FALSE(is_swappable<NotMoveConstructible>::value());
    ASSERT_FALSE(is_swappable<opt_t<NotMoveConstructible>>::value());

    ASSERT_FALSE(is_swappable<SwapDeleted>::value());
    ASSERT_FALSE(is_swappable<opt_t<SwapDeleted>>::value());

    ASSERT_FALSE(is_swappable<NotConstructible>::value());
    ASSERT_FALSE(is_swappable<opt_t<NotConstructible>>::value());

    ASSERT_TRUE(is_swappable<NSTest::NamespacedStruct>::value());
    ASSERT_TRUE(is_nothrow_swappable<NSTest::NamespacedStruct>::value);

    {
        using O = opt_t<NSTest::NamespacedStruct>;
        O o1(1);
        O o2(2);
        ASSERT_FALSE(o1->swapped);
        ASSERT_FALSE(o2->swapped);

        swap(o1, o2);

        ASSERT_EQ(o1->i, 2);
        ASSERT_EQ(o2->i, 1);
        ASSERT_TRUE(o1->swapped);
        ASSERT_TRUE(o2->swapped);
    }
}

template <typename T>
void swap(T& lhs, T& rhs) {
    std::swap(lhs, rhs);
}
struct CustomSwap {
    CustomSwap(int x) : i(x) {
    }
    int i;
    bool swapped = false;
};

void swap(CustomSwap& s1, CustomSwap& s2) {
    std::swap(s1.i, s2.i);
    s1.swapped = true;
    s2.swapped = true;
}

/// @page OptionalSwapUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify swap functionality for a custom defined type.
///
/// *Methods under Test:*
///
///    ``ara::core::swap(Optional<T>& lhs, Optional<T>& rhs) noexcept(noexcept(lhs.swap(rhs)))``
///
///    ``ara::core::swap(Optional<T>& lhs, Optional<T>& rhs)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_swap_ut::TEST(OptionalSwapTest, Swap_CustomSwap_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_CORE_01096`.
///
/// ========= =========================================== =====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== =====================================
///     1     Define a swap() method for a custom         The values held inside the Optional
///           defined type that implicitly calls          objects created from the custom type
///           std:swap() on 2 Optional instances          are swapped successfully.
///           created using this type.
/// ========= =========================================== =====================================
///
/// @endverbatim
/// @}
TEST(OptionalSwapTest, Swap_CustomSwap_Success) {
    ASSERT_TRUE(is_swappable<CustomSwap>::value());
    ASSERT_TRUE(is_swappable<opt_t<CustomSwap>>::value());

    opt_t<CustomSwap> s1{1};
    opt_t<CustomSwap> s2{2};

    ASSERT_FALSE(s1->swapped);
    ASSERT_FALSE(s2->swapped);

    swap(s1,s2);

    ASSERT_EQ(s1->i, 2);
    ASSERT_EQ(s2->i, 1);
    ASSERT_TRUE(s1->swapped);
    ASSERT_TRUE(s2->swapped);
}

}  // namespace core_optional_swap_ut
