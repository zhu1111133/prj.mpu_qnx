//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

// PIPC Mockins
#include "mockins/pipc/loan/SamplePtr.hpp"
#include "mockins/pipc/rpc/Client.hpp"
#include "mockins/pipc/rpc/LoanClient.hpp"
#include "mockins/pipc/rte/StandaloneRuntime.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

#define private public
#define protected public
#include "binding_pipc/MethodClient.hpp"
#undef protected
#undef private

#include "gtest/gtest.h"

using namespace ::testing;
namespace com
{
namespace binding_pipc
{
namespace testing
{
/// @defgroup MethodClientBase_VoidOutput_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodClientBase_VoidOutput_UT
///     :id: TS_UT_MethodClientBase_VoidOutput
///     :status: accepted
///     :tests: SWS_CM_EXT_00200
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Unit tests for MethodClientBase without output.
///
///     **Test Design**
///
///         Check the various member functions without output of MethodClientBase.
///
///         .. doxygengroup:: MethodClientBase_VoidOutput_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class MethodClientBase_VoidOutput_UT : public ::testing::Test
{
public:
    /** @brief Provider Id. */
    pipc::session::ProviderId providerId{1, 2, 3};
    /** @brief Unit Under Test. */
    MethodClient<void, void> testMethodClient{providerId};
};

/// @addtogroup MethodClientBase_VoidOutput_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check init and deinit**
///
/// **Test Steps**
///  1. Call init.
///  2. Call deinit.
///
/// **Expected Result**
///  1. doRegistration is called.
///  2. doUnregistration is called.
///
/// @endverbatim
TEST_F(MethodClientBase_VoidOutput_UT, init_deinit)
{
    EXPECT_CALL(testMethodClient.methodClientImpl_, doRegistration);
    testMethodClient.init();

    EXPECT_CALL(testMethodClient.methodClientImpl_, doUnregistration);
    testMethodClient.deinit();
}

/// @addtogroup MethodClientBase_VoidOutput_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check default GetE2EStateMachineState**
///
/// **Test Steps**
///  1. Call GetE2EStateMachineState.
///
/// **Expected Result**
///  GetE2EStateMachineState returns ara::com::e2e::SMState::kStateMDisabled.
///
/// @endverbatim
TEST_F(MethodClientBase_VoidOutput_UT, GetE2EStateMachineState)
{
    EXPECT_EQ(testMethodClient.GetE2EStateMachineState(), ara::com::e2e::SMState::kStateMDisabled);
}

/// @addtogroup MethodClientBase_VoidOutput_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check onServerAvailabilityChange**
///
/// **Test Steps**
///  1. Call onServerAvailabilityChange with available set to false.
///  2. Call onServerAvailabilityChange with available set to true.
///
/// **Expected Result**
///  1. The result of the future returns the error ara::com::ComErrc::kCommunicationLinkError.
///  2. No result expected.
///
/// @endverbatim
TEST_F(MethodClientBase_VoidOutput_UT, onServerAvailabilityChange)
{
    // Call with available = false, one item in request map
    {
        auto future = testMethodClient.requestMap_[0U].get_future();
        testMethodClient.onServerAvailabilityChange(false);
        EXPECT_EQ(testMethodClient.requestMap_.size(), 0);
        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(result.Error(), ara::com::ComErrc::kCommunicationLinkError);
    }

    // Call with available = true (nothing to do)
    testMethodClient.onServerAvailabilityChange(true);
}

/// @addtogroup MethodClientBase_VoidOutput_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that received replies are handled correctly**
///
/// **Test Steps**
///  1. Receive a reply with unknown request id.
///  2. Receive a valid reply.
///  3. Receive an invalid reply.
///
/// **Expected Result**
///  1. The future is not ready.
///  2. The future is ready and contains a value.
///  3. The future is ready and contains an error.
///
/// @endverbatim
TEST_F(MethodClientBase_VoidOutput_UT, onPipcReplyReceived)
{
    auto futureOk    = testMethodClient.requestMap_[0U].get_future();
    auto futureNotOk = testMethodClient.requestMap_[1U].get_future();

    // Call with unknown request id
    {
        testMethodClient.onPipcReplyReceived({}, 2U, false);
        EXPECT_EQ(testMethodClient.requestMap_.size(), 2);
        ASSERT_FALSE(futureOk.is_ready());
        ASSERT_FALSE(futureNotOk.is_ready());
    }

    // Ok reply
    {
        testMethodClient.onPipcReplyReceived(true, 0U, false);
        EXPECT_EQ(testMethodClient.requestMap_.size(), 1);
        ASSERT_TRUE(futureOk.is_ready());
        auto result = futureOk.GetResult();
        ASSERT_TRUE(result.HasValue());
        ASSERT_FALSE(futureNotOk.is_ready());
    }

    // NotOk reply
    {
        testMethodClient.onPipcReplyReceived(false, 1U, false);
        EXPECT_EQ(testMethodClient.requestMap_.size(), 0);
        ASSERT_TRUE(futureNotOk.is_ready());
        auto result = futureNotOk.GetResult();
        ASSERT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
    }
}

/// @defgroup MethodClientBase_NonVoidOutput_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodClientBase_NonVoidOutput_UT
///     :id: TS_UT_MethodClientBase_NonVoidOutput
///     :status: accepted
///     :tests: SWS_CM_EXT_00200
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Unit tests for MethodClientBase with output.
///
///     **Test Design**
///
///         Check the various member functions with output of MethodClientBase.
///
///         .. doxygengroup:: MethodClientBase_NonVoidOutput_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class MethodClientBase_NonVoidOutput_UT : public ::testing::Test
{
public:
    /** @brief Some test output value. */
    int output = 42;
    /** @brief Mocked(-in) PIPC sample pointer. */
    pipc::loan::SamplePtr<int> samplePtr{&output};
    /** @brief Provider Id. */
    pipc::session::ProviderId providerId{1, 2, 3};
    /** @brief Unit Under Test. */
    MethodClient<int, void> testMethodClient{providerId};
};

/// @addtogroup MethodClientBase_NonVoidOutput_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that received replies are handled correctly**
///
/// **Test Steps**
///  1. Receive a reply with unknown request id.
///  2. Receive a valid reply.
///  3. Receive an invalid reply.
///
/// **Expected Result**
///  1. The future is not ready.
///  2. The future is ready and contains a value.
///  3. The future is ready and contains an error.
///
/// @endverbatim
TEST_F(MethodClientBase_NonVoidOutput_UT, onPipcReplyReceived)
{
    auto futureOk    = testMethodClient.requestMap_[0U].get_future();
    auto futureNotOk = testMethodClient.requestMap_[1U].get_future();

    // Call with unknown request id
    {
        testMethodClient.onPipcReplyReceived({}, 2U, false);
        EXPECT_EQ(testMethodClient.requestMap_.size(), 2);
        ASSERT_FALSE(futureOk.is_ready());
        ASSERT_FALSE(futureNotOk.is_ready());
    }

    // Ok reply
    {
        testMethodClient.onPipcReplyReceived(std::move(samplePtr), 0U, false);
        EXPECT_EQ(testMethodClient.requestMap_.size(), 1);
        ASSERT_TRUE(futureOk.is_ready());
        auto result = futureOk.GetResult();
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(result.Value(), output);
        ASSERT_FALSE(futureNotOk.is_ready());
    }

    // NotOk reply
    {
        testMethodClient.onPipcReplyReceived({}, 1U, false);
        EXPECT_EQ(testMethodClient.requestMap_.size(), 0);
        ASSERT_TRUE(futureNotOk.is_ready());
        auto result = futureNotOk.GetResult();
        ASSERT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
    }
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
