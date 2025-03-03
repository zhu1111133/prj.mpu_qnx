//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#define constexpr
#include "ara/core/internal/array_holder.h"
#undef constexpr

TEST(ArrayHolder, AccessNonZeroElements_ConstPtrIsReturned) {
    // arrange
    constexpr std::size_t size = 5;
    using AH = ara::core::internal::ArrayHolder<std::size_t, size>;
    const typename AH::Type data = {1, 2, 3, 4, 5};

    // act & assert
    for (std::size_t i = 0; i < size; ++i) {
        const std::size_t *p = AH::ptr(data, i);
        ASSERT_TRUE(*p == i + 1);
    }
}

TEST(ArrayHolder, AccessNonZeroElements_PtrIsReturned) {
    // arrange
    constexpr std::size_t size = 5;
    using AH = ara::core::internal::ArrayHolder<std::size_t, size>;
    typename AH::Type data = {1, 2, 3, 4, 5};

    // act & assert
    for (std::size_t i = 0; i < size; ++i) {
        std::size_t *p = AH::ptr(data, i);
        ASSERT_TRUE(*p == i + 1);
    }
}

TEST(ArrayHolder, ZeroElements_ConstNullptrIsReturned) {
    // arrange
    constexpr std::size_t size = 0;
    using AH = ara::core::internal::ArrayHolder<std::size_t, size>;
    const typename AH::Type data;

    // act & assert
    const std::size_t *p = AH::ptr(data, 42);
    ASSERT_TRUE(p == nullptr);
}

TEST(ArrayHolder, ZeroElements_NullptrIsReturned) {
    // arrange
    constexpr std::size_t size = 0;
    using AH = ara::core::internal::ArrayHolder<std::size_t, size>;
    typename AH::Type data;

    // act & assert
    std::size_t *p = AH::ptr(data, 42);
    ASSERT_TRUE(p == nullptr);
}
