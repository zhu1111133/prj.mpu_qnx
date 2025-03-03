#include "utils/checked_arithmetic.h"

#include <gtest/gtest.h>

using ara::core::Result;
using utils::CheckedArithmetic;

namespace checked_arithmetic_ut
{

/// @brief Tests the internal arithmetic utils
///
/// @page CheckedArithmeticUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CheckedArithmetic_UT
///      :id: TS_UT_CHECKED_ARITHMETIC
///      :status: accepted
///      :tags: test_equi_class, test_boundary
///
///  **Test Goal:**
///
///  All functions of the CheckedArithmetic are tested.
///
///  **Test Overview:**
///
///  Tests the checked arithmetic `add`, `sub`, `safeIncrement`, `increment`,
///  `multiply` functions.
///
///  Operator methods such as `add` and `sub` are tested with negative and
///  positive integers.
///  All methods are tested with inputs that do cause an overflow and don't.
///
/// @endverbatim
/// @}

TEST(checked_arithmetic_UT, add_Int64AddSuccess)
{
    int64_t lhs { -1 };
    int64_t rhs { 2 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::add(lhs, rhs);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), 1);
}

TEST(checked_arithmetic_UT, add_UInt64AddMaxSideOverflowOk)
{
    uint64_t lhs { 1U };
    uint64_t rhs { 2U };
    Result<uint64_t> result = CheckedArithmetic<uint64_t>::add(lhs, rhs);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), 3U);
}

TEST(checked_arithmetic_UT, add_UInt64AddMaxSideOverflowFailed)
{
    uint64_t lhs { std::numeric_limits<uint64_t>::max() };
    uint64_t rhs { 1U };
    Result<uint64_t> result = CheckedArithmetic<uint64_t>::add(lhs, rhs);
    EXPECT_EQ(result.HasValue(), false);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST(checked_arithmetic_UT, add_Int64AddMinSideOverflowOk)
{
    int64_t lhs { -1 };
    int64_t rhs { -2 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::add(lhs, rhs);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), -3);
}

TEST(checked_arithmetic_UT, add_Int64AddMinSideOverflowFailed)
{
    int64_t lhs { std::numeric_limits<int64_t>::min() };
    int64_t rhs { -1 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::add(lhs, rhs);
    EXPECT_EQ(result.HasValue(), false);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST(checked_arithmetic_UT, sub_Int64SubPlusSuccess)
{
    int64_t lhs { 1 };
    int64_t rhs { 2 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::sub(lhs, rhs);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), -1);
}

TEST(checked_arithmetic_UT, sub_Int64SubMinusSuccess)
{
    int64_t lhs { -1 };
    int64_t rhs { -2 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::sub(lhs, rhs);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), 1);
}

TEST(checked_arithmetic_UT, sub_Int64SubMaxSideOverflowOk)
{
    int64_t lhs { 1 };
    int64_t rhs { -2 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::sub(lhs, rhs);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), 3);
}

TEST(checked_arithmetic_UT, sub_Int64SubMaxSideOverflowFailed)
{
    int64_t lhs { std::numeric_limits<int64_t>::max() };
    int64_t rhs { -1 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::sub(lhs, rhs);
    EXPECT_EQ(result.HasValue(), false);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST(checked_arithmetic_UT, sub_Int64SubMinSideOverflowOk)
{
    int64_t lhs { -1 };
    int64_t rhs { 2 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::sub(lhs, rhs);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), -3);
}

TEST(checked_arithmetic_UT, sub_Int64SubMinSideOverflowFailed)
{
    int64_t lhs { std::numeric_limits<int64_t>::min() };
    int64_t rhs { 1 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::sub(lhs, rhs);
    EXPECT_EQ(result.HasValue(), false);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST(checked_arithmetic_UT, sub_UInt64SubMinSideOverflowFailed)
{
    uint64_t lhs { 1 };
    uint64_t rhs { 2 };
    Result<uint64_t> result = CheckedArithmetic<uint64_t>::sub(lhs, rhs);
    EXPECT_EQ(result.HasValue(), false);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST(checked_arithmetic_UT, safeIncrement_IncrementNonMax)
{
    int64_t value { std::numeric_limits<int64_t>::max() - 1 };
    int64_t resultValue = CheckedArithmetic<int64_t>::safeIncrement(value);
    EXPECT_EQ(resultValue, std::numeric_limits<int64_t>::max());
}

TEST(checked_arithmetic_UT, safeIncrement_IncrementMax)
{
    int64_t value { std::numeric_limits<int64_t>::max() };
    int64_t resultValue = CheckedArithmetic<int64_t>::safeIncrement(value);
    EXPECT_EQ(resultValue, std::numeric_limits<int64_t>::max());
}

TEST(checked_arithmetic_UT, increment_IncrementNonMax)
{
    int64_t value { std::numeric_limits<int64_t>::max() - 1 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::increment(value);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), std::numeric_limits<int64_t>::max());
}

TEST(checked_arithmetic_UT, increment_IncrementMax)
{
    int64_t value { std::numeric_limits<int64_t>::max() };
    Result<int64_t> result = CheckedArithmetic<int64_t>::increment(value);
    EXPECT_EQ(result.HasValue(), false);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST(checked_arithmetic_UT, multiply_Int64MultiplyPlusPlusSuccess)
{
    int64_t lhs { 2 };
    int64_t rhs { 4 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::multiply(lhs, rhs);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), 8);
}

TEST(checked_arithmetic_UT, multiply_Int64MultiplyMinusMinusSuccess)
{
    int64_t lhs { -2 };
    int64_t rhs { -4 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::multiply(lhs, rhs);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), 8);
}

TEST(checked_arithmetic_UT, multiply_Int64MultiplyPlusMinusSuccess)
{
    int64_t lhs { 2 };
    int64_t rhs { -4 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::multiply(lhs, rhs);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), -8);
}

TEST(checked_arithmetic_UT, multiply_Int64MultiplyMinusPlusSuccess)
{
    int64_t lhs { -2 };
    int64_t rhs { 4 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::multiply(lhs, rhs);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), -8);
}

TEST(checked_arithmetic_UT, multiply_Int64MultiplyPlusPlusOverflow)
{
    int64_t lhs { std::numeric_limits<int64_t>::max() };
    int64_t rhs { 2 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::multiply(lhs, rhs);
    EXPECT_EQ(result.HasValue(), false);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST(checked_arithmetic_UT, multiply_Int64MultiplysLhsMinRhsMinusOverflow)
{
    int64_t lhs { std::numeric_limits<int64_t>::min() };
    int64_t rhs { -1 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::multiply(lhs, rhs);
    EXPECT_EQ(result.HasValue(), false);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST(checked_arithmetic_UT, multiply_Int64MultiplysLhsMinuxRhsMinOverflow)
{
    int64_t lhs { -1 };
    int64_t rhs { std::numeric_limits<int64_t>::min() };
    Result<int64_t> result = CheckedArithmetic<int64_t>::multiply(lhs, rhs);
    EXPECT_EQ(result.HasValue(), false);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST(checked_arithmetic_UT, multiply_Int64MultiplyMinusMinusOverflow)
{
    int64_t lhs { std::numeric_limits<int64_t>::max() / -2 };
    int64_t rhs { -3 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::multiply(lhs, rhs);
    EXPECT_EQ(result.HasValue(), false);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST(checked_arithmetic_UT, multiply_Int64MultiplyPlusMinusOverflow)
{
    int64_t lhs { std::numeric_limits<int64_t>::max() };
    int64_t rhs { -2 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::multiply(lhs, rhs);
    EXPECT_EQ(result.HasValue(), false);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST(checked_arithmetic_UT, multiply_Int64MultiplyMinusPlusOverflow)
{
    int64_t lhs { std::numeric_limits<int64_t>::max() / -1 };
    int64_t rhs { 2 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::multiply(lhs, rhs);
    EXPECT_EQ(result.HasValue(), false);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST(checked_arithmetic_UT, multiply_Int64MultiplyLhsZero)
{
    int64_t lhs { 0 };
    int64_t rhs { 1 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::multiply(lhs, rhs);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), 0);
}

TEST(checked_arithmetic_UT, multiply_Int64MultiplyRhsZero)
{
    int64_t lhs { 1 };
    int64_t rhs { 0 };
    Result<int64_t> result = CheckedArithmetic<int64_t>::multiply(lhs, rhs);
    EXPECT_EQ(result.HasValue(), true);
    EXPECT_EQ(result.Value(), 0);
}

}  //namespace checked_arithmetic_ut

/// @brief generic main for tests
///
/// @param[in] argc number of arguments
/// @param[in] argv argument list
/// @return 0 if all tests run successfully
///
int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
