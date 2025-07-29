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
#include "binding/CallerClassFireForgetSerialized.hpp"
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

void CallerClassFireForgetSerialized_UT_FuncArg0()
{
}

void CallerClassFireForgetSerialized_UT_FuncArg1(int32_t)
{
}

void CallerClassFireForgetSerialized_UT_FuncArg2(int32_t, int32_t)
{
}

/// @defgroup CallerClassFireForgetSerialized_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CallerClassFireForgetSerialized_UT
///     :id: TS_UT_CallerClassFireForgetSerialized
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of CallerClassFireForgetSerialized.
///
///     **Test Design**
///
///         Set the I/F parameters and call the callerfunction function.
///
///     .. doxygengroup:: CallerClassFireForgetSerialized_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class CallerClassFireForgetSerialized_UT : public ::testing::Test
{
};

/// @addtogroup CallerClassFireForgetSerialized_UT_Test_Cases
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
TEST_F(CallerClassFireForgetSerialized_UT, NumberOfArgumentIs0)
{
    std::function<void()> mFunc = CallerClassFireForgetSerialized_UT_FuncArg0;
    uint64_t deserializeStart   = 1U;
    const binding::SerializedSample requestSample{4294967296};
    serializer::ArgumentDeserializerCarrier<0U> deserializerCarrierP;

    binding::CallerClassFireForgetSerialized<> callerC;
    callerC.callerfunction(mFunc, deserializeStart, requestSample, &deserializerCarrierP);
}

/// @addtogroup CallerClassFireForgetSerialized_UT_Test_Cases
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
TEST_F(CallerClassFireForgetSerialized_UT, NumberOfArgumentIs1)
{
    std::function<void(uint32_t)> mfunc = CallerClassFireForgetSerialized_UT_FuncArg1;
    uint64_t deserializeStart           = 1U;
    const binding::SerializedSample requestSample(4294967296);

    auto mockDeserializer = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto next             = UniquePtr<ArgumentDeserializerCarrier<0>>{new ArgumentDeserializerCarrier<0>};

    EXPECT_CALL(*mockDeserializer, deserialize(_, _, _, _)).WillRepeatedly(Return(true));

    UniquePtr<ArgumentDeserializerCarrier<1U, uint32_t>> argDeserializer{
        new ArgumentDeserializerCarrier<1U, uint32_t>(std::move(mockDeserializer), std::move(next))};

    binding::CallerClassFireForgetSerialized<uint32_t> callerC;
    callerC.callerfunction(mfunc, deserializeStart, requestSample, argDeserializer.get());
}

/// @addtogroup CallerClassFireForgetSerialized_UT_Test_Cases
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
TEST_F(CallerClassFireForgetSerialized_UT, NumberOfArgumentIs1AndRequestSampleIsMinimum)
{
    std::function<void(uint32_t)> mfunc = CallerClassFireForgetSerialized_UT_FuncArg1;
    uint64_t deserializeStart           = 1U;
    const binding::SerializedSample requestSample;
    auto mockDeserializer = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto next             = UniquePtr<ArgumentDeserializerCarrier<0>>{new ArgumentDeserializerCarrier<0>};

    EXPECT_CALL(*mockDeserializer, deserialize(_, _, _, _)).WillRepeatedly(Return(true));

    UniquePtr<ArgumentDeserializerCarrier<1U, uint32_t>> argDeserializer{
        new ArgumentDeserializerCarrier<1U, uint32_t>(std::move(mockDeserializer), std::move(next))};

    binding::CallerClassFireForgetSerialized<uint32_t> callerC;
    callerC.callerfunction(mfunc, deserializeStart, requestSample, argDeserializer.get());
}

/// @addtogroup CallerClassFireForgetSerialized_UT_Test_Cases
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
TEST_F(CallerClassFireForgetSerialized_UT, NumberOfArgumentIs1AndDeserializeFail)
{
    std::function<void(uint32_t)> mFunc;
    uint64_t deserializeStart = 1U;
    const binding::SerializedSample requestSample{4294967296};
    auto mockDeserializer = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto next             = UniquePtr<ArgumentDeserializerCarrier<0>>{new ArgumentDeserializerCarrier<0>};

    EXPECT_CALL(*mockDeserializer, deserialize(_, _, _, _)).WillRepeatedly(Return(false));

    UniquePtr<ArgumentDeserializerCarrier<1U, uint32_t>> argDeserializer{
        new ArgumentDeserializerCarrier<1U, uint32_t>(std::move(mockDeserializer), std::move(next))};

    binding::CallerClassFireForgetSerialized<uint32_t> callerC;
    callerC.callerfunction(mFunc, deserializeStart, requestSample, argDeserializer.get());
}

/// @addtogroup CallerClassFireForgetSerialized_UT_Test_Cases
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
TEST_F(CallerClassFireForgetSerialized_UT, NumberOfArgumentIs2)
{
    std::function<void(uint32_t, uint32_t)> mFunc = CallerClassFireForgetSerialized_UT_FuncArg2;
    uint64_t deserializeStart                     = 1U;
    const binding::SerializedSample requestSample(4294967296);
    auto mockDeserializer1 = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto mockDeserializer2 = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto next              = UniquePtr<ArgumentDeserializerCarrier<0>>{new ArgumentDeserializerCarrier<0>};

    // Set the return value of deserialization to true.
    EXPECT_CALL(*mockDeserializer1, deserialize(_, _, _, _)).WillRepeatedly(Return(true));
    // Set the return value of deserialization to true.
    EXPECT_CALL(*mockDeserializer2, deserialize(_, _, _, _)).WillRepeatedly(Return(true));

    UniquePtr<ArgumentDeserializerCarrier<1U, uint32_t>> argDeserializer1{
        new ArgumentDeserializerCarrier<1U, uint32_t>(std::move(mockDeserializer2), std::move(next))};
    UniquePtr<ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>> argDeserializer2{
        new ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>(std::move(mockDeserializer1),
                                                                std::move(argDeserializer1))};

    binding::CallerClassFireForgetSerialized<uint32_t, uint32_t> callerC;
    callerC.callerfunction(mFunc, deserializeStart, requestSample, argDeserializer2.get());
}

/// @addtogroup CallerClassFireForgetSerialized_UT_Test_Cases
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
TEST_F(CallerClassFireForgetSerialized_UT, NumberOfArgumentIs2AndRequestSampleIsMinimum)
{
    std::function<void(uint32_t, uint32_t)> mFunc = CallerClassFireForgetSerialized_UT_FuncArg2;
    uint64_t deserializeStart                     = 0U;
    const binding::SerializedSample requestSample;
    auto mockDeserializer1 = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto mockDeserializer2 = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto next              = UniquePtr<ArgumentDeserializerCarrier<0>>{new ArgumentDeserializerCarrier<0>};

    // Set the return value of deserialization to true.
    EXPECT_CALL(*mockDeserializer1, deserialize(_, _, _, _)).WillRepeatedly(Return(true));
    // Set the return value of deserialization to true.
    EXPECT_CALL(*mockDeserializer2, deserialize(_, _, _, _)).WillRepeatedly(Return(true));

    UniquePtr<ArgumentDeserializerCarrier<1U, uint32_t>> argDeserializer1{
        new ArgumentDeserializerCarrier<1U, uint32_t>(std::move(mockDeserializer2), std::move(next))};
    UniquePtr<ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>> argDeserializer2{
        new ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>(std::move(mockDeserializer1),
                                                                std::move(argDeserializer1))};

    binding::CallerClassFireForgetSerialized<uint32_t, uint32_t> callerC;
    callerC.callerfunction(mFunc, deserializeStart, requestSample, argDeserializer2.get());
}

/// @addtogroup CallerClassFireForgetSerialized_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call callerfunction when the number of arguments to deserialize is 2 and deserialize returns false**
///
/// **Test Steps**
///  1. Create I/F parameters(arg is 2).
///  2. Set the return value of instance1-deserialization(Mock) to true.
///  3. Set the return value of instance2-deserialization(Mock) to false.
///  4. Create ArgumentDeserializerCarrier<1U, uint32_t>.
///  5. Create ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>.
///  6. Call to callerfunction function.
///
/// **Expected Result**
///  Finish without error.
///
/// @endverbatim
TEST_F(CallerClassFireForgetSerialized_UT, NumberOfArgumentIs2AndDeserializeFail)
{
    std::function<void(uint32_t, uint32_t)> mFunc = CallerClassFireForgetSerialized_UT_FuncArg2;
    uint64_t deserializeStart                     = 1U;
    const binding::SerializedSample requestSample(4294967296);
    auto mockDeserializer1 = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto mockDeserializer2 = UniquePtr<Mock_IDeserializer<uint32_t>>{new Mock_IDeserializer<uint32_t>{}};
    auto next              = UniquePtr<ArgumentDeserializerCarrier<0>>{new ArgumentDeserializerCarrier<0>};

    // Set the return value of deserialization to true.
    EXPECT_CALL(*mockDeserializer1, deserialize(_, _, _, _)).WillRepeatedly(Return(true));
    // Set the return value of deserialization to false.
    EXPECT_CALL(*mockDeserializer2, deserialize(_, _, _, _)).WillOnce(Return(false));

    UniquePtr<ArgumentDeserializerCarrier<1U, uint32_t>> argDeserializer1{
        new ArgumentDeserializerCarrier<1U, uint32_t>(std::move(mockDeserializer2), std::move(next))};
    UniquePtr<ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>> argDeserializer2{
        new ArgumentDeserializerCarrier<2U, uint32_t, uint32_t>(std::move(mockDeserializer1),
                                                                std::move(argDeserializer1))};

    binding::CallerClassFireForgetSerialized<uint32_t, uint32_t> callerC;
    callerC.callerfunction(mFunc, deserializeStart, requestSample, argDeserializer2.get());
}

} // namespace testing
} // namespace binding
} // namespace com
