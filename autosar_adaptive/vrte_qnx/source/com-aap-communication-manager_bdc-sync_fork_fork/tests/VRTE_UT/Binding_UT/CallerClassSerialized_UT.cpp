//==============================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

// COM Mocks
#include "mocks/com/serializer/Mock_IDeserializer.hpp"

// Unit Under Test
#include "binding/CallerClassSerialized.hpp"
#include "serializer/ArgumentDeserializerCarrier.hpp"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace binding
{
namespace testing
{
using namespace ::testing;
using namespace ::com::serializer;
using namespace ::com::serializer::testing;

using OutputMethod = uint32_t;

ara::core::Future<OutputMethod> CallerClassSerialized_UT_FuncArg0(void)
{
    ara::core::Future<OutputMethod> output;
    return output;
}

ara::core::Future<OutputMethod> CallerClassSerialized_UT_FuncArg1(int32_t)
{
    ara::core::Future<OutputMethod> output;
    return output;
}

ara::core::Future<OutputMethod> CallerClassSerialized_UT_FuncArg2(int32_t, int32_t)
{
    ara::core::Future<OutputMethod> output;
    return output;
}

/// @defgroup CallerClassSerialized_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CallerClassSerialized_UT
///     :id: TS_UT_CallerClassSerialized
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of CallerClassSerialized.
///
///     **Test Design**
///
///         Set the I/F parameters and call the callerfunction function.
///
///     .. doxygengroup:: CallerClassSerialized_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class CallerClassSerialized_UT : public ::testing::Test
{
};

/// @addtogroup CallerClassSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call callerfunction when the number of arguments to deserialize is 0**
///
/// **Test Steps**
///  1. Create I/F parameters(no arg).
///  2. Call to callerfunction function.
///
/// **Expected Result**
///  Finish without error.
///
/// @endverbatim
TEST_F(CallerClassSerialized_UT, NumberOfArgumentIs0)
{
    std::function<ara::core::Future<OutputMethod>()> mFunc = CallerClassSerialized_UT_FuncArg0;
    uint64_t deserializeStart                              = 1U;
    const binding::SerializedSample requestSample{4294967296};
    serializer::ArgumentDeserializerCarrier<0U> deserializerCarrierP;
    ara::core::Future<OutputMethod> result;

    binding::CallerClassSerialized<OutputMethod> callerC;
    result = callerC.callerfunction(mFunc, deserializeStart, requestSample, &deserializerCarrierP);
    EXPECT_EQ(0, result.valid());
}

/// @addtogroup CallerClassSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call callerfunction when the number of arguments to deserialize is 1**
///
/// **Test Steps**
///  1. Create I/F parameters(arg is 1).
///  2. Set the return value of deserialization(Mock) to true.
///  3. Create ArgumentDeserializerCarrier<1U, uint32_t>.
///  4. Call to callerfunction function.
///
/// **Expected Result**
///  Finish without error.
///
/// @endverbatim
TEST_F(CallerClassSerialized_UT, NumberOfArgumentIs1)
{
    std::function<ara::core::Future<OutputMethod>(uint32_t)> mFunc = CallerClassSerialized_UT_FuncArg1;
    uint64_t deserializeStart                                      = 1U;
    const binding::SerializedSample requestSample{4294967296};
    auto mockDeserializer = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto next             = UniquePtr<ArgumentDeserializerCarrier<0>>{new ArgumentDeserializerCarrier<0>};
    ara::core::Future<OutputMethod> result;

    EXPECT_CALL(*mockDeserializer, deserialize(_, _, _, _)).WillRepeatedly(Return(true));

    UniquePtr<ArgumentDeserializerCarrier<1U, uint32_t>> argDeserializer{
        new ArgumentDeserializerCarrier<1U, uint32_t>(std::move(mockDeserializer), std::move(next))};

    binding::CallerClassSerialized<OutputMethod, uint32_t> callerC;
    result = callerC.callerfunction(mFunc, deserializeStart, requestSample, argDeserializer.get());
    EXPECT_EQ(0, result.valid());
}

/// @addtogroup CallerClassSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call callerfunction with requestSample as the minimum value when the number of arguments to deserialize
/// is 1**
///
/// **Test Steps**
///  1. Create I/F parameters(arg is 1).
///  2. Set the return value of deserialization(Mock) to true.
///  3. Create ArgumentDeserializerCarrier<1U, uint32_t>.
///  4. Call to callerfunction function with minimum requestSample.
///
/// **Expected Result**
///  Finish without error.
///
/// @endverbatim
TEST_F(CallerClassSerialized_UT, NumberOfArgumentIs1AndRequestSampleIsMinimum)
{
    std::function<ara::core::Future<OutputMethod>(uint32_t)> mFunc = CallerClassSerialized_UT_FuncArg1;
    uint64_t deserializeStart                                      = 1U;
    const binding::SerializedSample requestSample;
    auto mockDeserializer = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto next             = UniquePtr<ArgumentDeserializerCarrier<0>>{new ArgumentDeserializerCarrier<0>};
    ara::core::Future<OutputMethod> result;

    EXPECT_CALL(*mockDeserializer, deserialize(_, _, _, _)).WillRepeatedly(Return(true));

    UniquePtr<ArgumentDeserializerCarrier<1U, uint32_t>> argDeserializer{
        new ArgumentDeserializerCarrier<1U, uint32_t>(std::move(mockDeserializer), std::move(next))};

    binding::CallerClassSerialized<OutputMethod, uint32_t> callerC;
    result = callerC.callerfunction(mFunc, deserializeStart, requestSample, argDeserializer.get());
    EXPECT_EQ(0, result.valid());
}

/// @addtogroup CallerClassSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call callerfunction when the number of arguments to deserialize is 1 and deserialize returns false**
///
/// **Test Steps**
///  1. Create I/F parameters(arg is 1).
///  2. Set the return value of deserialization(Mock) to false.
///  3. Create ArgumentDeserializerCarrier<1U, uint32_t>.
///  4. Call to callerfunction function.
///
/// **Expected Result**
///  Finish without error.
///
/// @endverbatim
TEST_F(CallerClassSerialized_UT, NumberOfArgumentIs1AndDeserializeFail)
{
    std::function<ara::core::Future<OutputMethod>(uint32_t)> mFunc;
    uint64_t deserializeStart = 1U;
    const binding::SerializedSample requestSample{4294967296};
    auto mockDeserializer = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto next             = UniquePtr<ArgumentDeserializerCarrier<0>>{new ArgumentDeserializerCarrier<0>};
    ara::core::Future<OutputMethod> result;

    EXPECT_CALL(*mockDeserializer, deserialize(_, _, _, _)).WillRepeatedly(Return(false));

    UniquePtr<ArgumentDeserializerCarrier<1U, uint32_t>> argDeserializer{
        new ArgumentDeserializerCarrier<1U, uint32_t>(std::move(mockDeserializer), std::move(next))};

    binding::CallerClassSerialized<OutputMethod, uint32_t> callerC;
    result = callerC.callerfunction(mFunc, deserializeStart, requestSample, argDeserializer.get());
    EXPECT_EQ(0, result.valid());
}

/// @addtogroup CallerClassSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call callerfunction when the number of arguments to deserialize is 2**
///
/// **Test Steps**
///  1. Create I/F parameters(arg is 2).
///  2. Set the return value of instance1-deserialization(Mock) to true.
///  3. Set the return value of instance2-deserialization(Mock) to true.
///  4. Create ArgumentDeserializerCarrier<1U, uint32_t>.
///  5. Create ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>.
///  6. Call to callerfunction function.
///
/// **Expected Result**
///  Finish without error.
///
/// @endverbatim
TEST_F(CallerClassSerialized_UT, NumberOfArgumentIs2)
{
    std::function<ara::core::Future<OutputMethod>(uint32_t, uint32_t)> mFunc = CallerClassSerialized_UT_FuncArg2;
    uint64_t deserializeStart                                                = 1U;
    const binding::SerializedSample requestSample{4294967296};
    auto mockDeserializer1 = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto mockDeserializer2 = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto next              = UniquePtr<ArgumentDeserializerCarrier<0>>{new ArgumentDeserializerCarrier<0>};
    ara::core::Future<OutputMethod> result;

    // Set the return value of deserialization to true.
    EXPECT_CALL(*mockDeserializer1, deserialize(_, _, _, _)).WillRepeatedly(Return(true));
    // Set the return value of deserialization to true.
    EXPECT_CALL(*mockDeserializer2, deserialize(_, _, _, _)).WillRepeatedly(Return(true));

    UniquePtr<ArgumentDeserializerCarrier<1U, uint32_t>> argDeserializer1{
        new ArgumentDeserializerCarrier<1U, uint32_t>(std::move(mockDeserializer2), std::move(next))};
    UniquePtr<ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>> argDeserializer2{
        new ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>(std::move(mockDeserializer1),
                                                                std::move(argDeserializer1))};

    binding::CallerClassSerialized<OutputMethod, uint32_t, uint32_t> callerC;
    result = callerC.callerfunction(mFunc, deserializeStart, requestSample, argDeserializer2.get());
    EXPECT_EQ(0, result.valid());
}

/// @addtogroup CallerClassSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call callerfunction with requestSample as the minimum value when the number of arguments to deserialize
/// is 2**
///
/// **Test Steps**
///  1. Create I/F parameters(arg is 2).
///  2. Set the return value of instance1-deserialization(Mock) to true.
///  3. Set the return value of instance2-deserialization(Mock) to true.
///  4. Create ArgumentDeserializerCarrier<1U, uint32_t>.
///  5. Create ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>.
///  6. Call to callerfunction function with minimum requestSample.
///
/// **Expected Result**
///  Finish without error.
///
/// @endverbatim
TEST_F(CallerClassSerialized_UT, NumberOfArgumentIs2AndRequestSampleIsMinimum)
{
    std::function<ara::core::Future<OutputMethod>(uint32_t, uint32_t)> mFunc = CallerClassSerialized_UT_FuncArg2;
    uint64_t deserializeStart                                                = 0U;
    const binding::SerializedSample requestSample;
    auto mockDeserializer1 = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto mockDeserializer2 = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto next              = UniquePtr<ArgumentDeserializerCarrier<0>>{new ArgumentDeserializerCarrier<0>};
    ara::core::Future<OutputMethod> result;

    // Set the return value of deserialization to true.
    EXPECT_CALL(*mockDeserializer1, deserialize(_, _, _, _)).WillRepeatedly(Return(true));
    // Set the return value of deserialization to true.
    EXPECT_CALL(*mockDeserializer2, deserialize(_, _, _, _)).WillRepeatedly(Return(true));

    UniquePtr<ArgumentDeserializerCarrier<1U, uint32_t>> argDeserializer1{
        new ArgumentDeserializerCarrier<1U, uint32_t>(std::move(mockDeserializer2), std::move(next))};
    UniquePtr<ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>> argDeserializer2{
        new ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>(std::move(mockDeserializer1),
                                                                std::move(argDeserializer1))};

    binding::CallerClassSerialized<OutputMethod, uint32_t, uint32_t> callerC;
    result = callerC.callerfunction(mFunc, deserializeStart, requestSample, argDeserializer2.get());
    EXPECT_EQ(0, result.valid());
}

/// @addtogroup CallerClassSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call callerfunction when the number of arguments to deserialize is 2 and deserialize returns false**
///
/// **Test Steps**
///  1. Create I/F parameters(arg is 2).
///  2. Set the return value of instance1-deserialization(Mock) to true.
///  3. Set the return value of instance2-deserialization(Mock) to false.
///  3. Set the return value of the second deserialize(Mock) to false.
///  4. Create ArgumentDeserializerCarrier<1U, uint32_t>.
///  5. Create ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>.
///  6. Call to callerfunction function.
///
/// **Expected Result**
///  Finish without error.
///
/// @endverbatim
TEST_F(CallerClassSerialized_UT, NumberOfArgumentIs2AndDeserializeFail)
{
    std::function<ara::core::Future<OutputMethod>(uint32_t, uint32_t)> mFunc = CallerClassSerialized_UT_FuncArg2;
    uint64_t deserializeStart                                                = 1U;
    const binding::SerializedSample requestSample{4294967296};
    auto mockDeserializer1 = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto mockDeserializer2 = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto next              = UniquePtr<ArgumentDeserializerCarrier<0>>{new ArgumentDeserializerCarrier<0>};
    ara::core::Future<OutputMethod> result;

    // Set the return value of deserialization to true.
    EXPECT_CALL(*mockDeserializer1, deserialize(_, _, _, _)).WillRepeatedly(Return(true));
    // Set the return value of deserialization to false.
    EXPECT_CALL(*mockDeserializer2, deserialize(_, _, _, _)).WillOnce(Return(false));

    UniquePtr<ArgumentDeserializerCarrier<1U, uint32_t>> argDeserializer1{
        new ArgumentDeserializerCarrier<1U, uint32_t>(std::move(mockDeserializer2), std::move(next))};
    UniquePtr<ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>> argDeserializer2{
        new ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>(std::move(mockDeserializer1),
                                                                std::move(argDeserializer1))};

    binding::CallerClassSerialized<OutputMethod, uint32_t, uint32_t> callerC;
    result = callerC.callerfunction(mFunc, deserializeStart, requestSample, argDeserializer2.get());
    EXPECT_EQ(0, result.valid());
}

} // namespace testing
} // namespace binding
} // namespace com
