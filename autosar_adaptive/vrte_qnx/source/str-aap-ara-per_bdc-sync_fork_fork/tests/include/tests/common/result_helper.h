/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef COMMON_RESULT_HELPER_H
#define COMMON_RESULT_HELPER_H

#include <ara/per/per_error_domain.h>

#include <ara/core/result.h>
#include <ara/core/vector.h>

#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <type_traits>

namespace tests
{
namespace common
{

/// @brief Helper comparison function for isKeyValueEqual
/// @param[in]  value1      value to compare
/// @param[in]  value2      value to compare
/// @retval true if values are equal, otherwise false
template <typename T, typename U = T>
bool
areValuesEqual(const T& value1, const U& value2)
{
    return (value1 == value2);
}

/// @brief Helper comparison function for isKeyValueEqual
/// @param[in]  value1      value to compare
/// @param[in]  value2      value to compare
/// @retval true if values are equal, otherwise false
bool
areValuesEqual(const float& value1, const float& value2)
{
    const ::testing::internal::FloatingPoint<float> lhs(value1), rhs(value2);
    return lhs.AlmostEquals(rhs);
}

/// @brief Helper comparison function for isKeyValueEqual
/// @param[in]  value1      value to compare
/// @param[in]  value2      value to compare
/// @retval true if values are equal, otherwise false
bool
areValuesEqual(const double& value1, const double& value2)
{
    const ::testing::internal::FloatingPoint<double> lhs(value1), rhs(value2);
    return lhs.AlmostEquals(rhs);
}

/// @brief Checks that the given result is successful
/// @param[in]  result      result to check
/// @retval assertion success if result was successful, otherwise assertion failure
template <typename T>
testing::AssertionResult
isResultSuccess(const ara::core::Result<T>& result)
{
    // Check if execution result is ok or not
    if (result)
    {
        return testing::AssertionSuccess() << "Function was executed successfully";
    }
    else
    {
        return testing::AssertionFailure()
               << "Function failed with: '" << result.Error().Message() << "' (Error code: " << result.Error() << ")";
    }
}

/// @brief Checks whether the Result<> of a function is error and has a given error code
/// @param[in]  result      result to check
/// @param[in]  errorCode   expected error code
/// @retval assertion success if result failed with the given error code, otherwise assertion failure
template <typename T>
testing::AssertionResult
isResultFailedWithCode(const ara::core::Result<T>& result, ara::per::PerErrc errorCode)
{
    // Check if execution result is an error
    if (result)
    {
        return testing::AssertionFailure() << "Function was successful while an error was expected";
    }
    else
    {
        if (errorCode == result.Error())
        {
            return testing::AssertionSuccess() << "Function failed and returned the requested error";
        }
        else
        {
            return testing::AssertionFailure() << "Function failed but with wrong error code: " << result.Error()
                                               << " expected: " << ara::core::Result<T>::FromError(errorCode).Error();
        }
    }
}

/* template <class T> */
template <class T, std::enable_if_t<sizeof(T) != 1U && !std::is_arithmetic<T>::value, int> = 0>
T&&
as_streamable(T&& t) noexcept
{
    return std::forward<T>(t);
}

template <class I, std::enable_if_t<sizeof(I) == 1U && std::is_arithmetic<I>::value, int> = 0>
std::string
as_streamable(I i) noexcept
{
    std::stringstream ss;
    ss << "'" << static_cast<unsigned char>(i) << "' (" << static_cast<int>(i) << ")";
    return ss.str();
}

unsigned char
as_streamable(ara::core::Byte b) noexcept
{
    return static_cast<unsigned char>(b);
}

template <class T>
std::string
as_streamable(const ara::core::Vector<T>& vec) noexcept
{
    if (vec.empty())
    {
        return "{}";
    }
    std::stringstream ss;
    ss << "{ ";
    for (std::size_t i = 0; i < (vec.size() - 1); ++i)
    {
        ss << vec[i] << ", ";
    }
    ss << vec.back() << " }";
    return ss.str();
};

/// @brief Checks whether the value of the Result<T> of a function is equal to the given value
/// @param[in]  result      result to check
/// @param[in]  value       expected value
/// @retval assertion success if result succeeded with the given value, otherwise assertion failure
template <typename T, typename U = T>
testing::AssertionResult
isResultValueEqual(const ara::core::Result<T>& result, const U& value)
{
    // Check if execution result is ok or not
    if (result)
    {
        if (areValuesEqual(value, result.Value()))
        {
            return testing::AssertionSuccess() << "Function succeeded and returned the requested value";
        }
        else
        {
            return testing::AssertionFailure()
                   << "Function succeeded with wrong value: " << as_streamable(result.Value())
                   << " expected: " << as_streamable(value);
        }
    }
    else
    {
        return testing::AssertionFailure()
               << "Function failed with: '" << result.Error().Message() << "' (Error code: " << result.Error() << ")";
    }
}

}  // namespace common
}  // namespace tests

// EXPECT/ASSERT that the result of a function call is successful/failed
#define EXPECT_RESULT_SUCCESS(result) EXPECT_TRUE(tests::common::isResultSuccess((result)))
#define EXPECT_RESULT_ERROR(result) EXPECT_FALSE(tests::common::isResultSuccess((result)))
#define ASSERT_RESULT_SUCCESS(result) ASSERT_TRUE(tests::common::isResultSuccess((result)))
#define ASSERT_RESULT_ERROR(result) ASSERT_FALSE(tests::common::isResultSuccess((result)))

// EXPECT/ASSERT that the result of a function call has failed with a certain error code
#define EXPECT_RESULT_ERRORCODE_EQ(result, code) EXPECT_TRUE(tests::common::isResultFailedWithCode((result), (code)))
#define ASSERT_RESULT_ERRORCODE_EQ(result, code) ASSERT_TRUE(tests::common::isResultFailedWithCode((result), (code)))

// EXPECT/ASSERT that the value of a Result<T> type object is equivalent to a specific value
#define EXPECT_RESULT_VALUE_EQ(result, value) EXPECT_TRUE(tests::common::isResultValueEqual((result), (value)))
#define ASSERT_RESULT_VALUE_EQ(result, value) ASSERT_TRUE(tests::common::isResultValueEqual((result), (value)))

#endif  // COMMON_RESULT_HELPER_H
