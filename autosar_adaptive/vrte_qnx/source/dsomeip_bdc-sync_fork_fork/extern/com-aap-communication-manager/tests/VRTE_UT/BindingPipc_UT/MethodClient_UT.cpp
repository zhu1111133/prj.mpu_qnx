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
/// @defgroup MethodClientWithoutInput_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MethodClientWithoutInput_UT
///     :id: TS_UT_METHODCLIENTWITHOUTINPUT
///     :status: accepted
///     :tests: SWS_CM_EXT_90001
///     :tags: test_interface, test_req_based
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          MethodClient class without input.
///
///      **Test Design**
///
///          Create an instance with the provider id 1, 2, 3 and call various
///          member functions on it.
///
///     .. doxygengroup:: MethodClientWithoutInput_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class MethodClientWithoutInput_UT : public ::testing::Test
{
public:
    /** @brief Provider Id. */
    pipc::session::ProviderId providerId{1, 2, 3};
    /** @brief Unit Under Test. */
    MethodClient<void, void> testMethodClient{providerId};
};

/// @addtogroup MethodClientWithoutInput_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test the () operator.**
///
/// **Test Steps**
///
///  #. Mock isGrantDenied() of the internal client implementation to return true.
///  #. Call the () operator.
///  #. Mock sendRequest() of the internal client implementation to return
///     kGeneralError.
///  #. Call the () operator.
///  #. Mock sendRequest() of the internal client implementation to return
///     kOk.
///  #. Call the () operator.
///
/// **Expected Result**
///
///  #. The returned future of the 1st call is ready and indicates a
///     kGrantEnforcementError.
///  #. The request map is empty after the first call.
///  #. The returned future of the 2nd call is ready and indicates a
///     kNetworkBindingFailure.
///  #. The request map has one element after the second call.
///  #. The returned future of the 3rd call is not ready.
///
/// @endverbatim
TEST_F(MethodClientWithoutInput_UT, CallOperator)
{
    // IAM grant error
    {
        EXPECT_CALL(testMethodClient.methodClientImpl_, isGrantDenied).WillOnce(Return(true));
        auto future = testMethodClient();
        EXPECT_EQ(testMethodClient.requestMap_.size(), 0);
        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(result.Error(), ara::com::ComErrc::kGrantEnforcementError);
    }

    // PIPC's sendRequest returns an error
    {
        EXPECT_CALL(testMethodClient.methodClientImpl_, isGrantDenied).WillOnce(Return(false));
        EXPECT_CALL(testMethodClient.methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
            .WillOnce(Return(pipc::ReturnCode::kGeneralError));
        auto future = testMethodClient();
        EXPECT_EQ(testMethodClient.requestMap_.size(), 0);
        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
    }

    // PIPC's sendRequest returns kOk
    {
        EXPECT_CALL(testMethodClient.methodClientImpl_, isGrantDenied).WillOnce(Return(false));
        EXPECT_CALL(testMethodClient.methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
            .WillOnce(Return(pipc::ReturnCode::kOk));
        auto future = testMethodClient();
        EXPECT_EQ(testMethodClient.requestMap_.size(), 1);
        ASSERT_FALSE(future.is_ready());
    }
}

/// @defgroup MethodClientWithInput_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MethodClientWithInput_UT
///     :id: TS_UT_METHODCLIENTWITHINPUT
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          MethodClient class with input.
///
///      **Test Design**
///
///          Create an instance with the provider id 1, 2, 3 and call various
///          member functions on it.
///
///     .. doxygengroup:: MethodClientWithInput_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class MethodClientWithInput_UT : public ::testing::Test
{
public:
    /** @brief Provider Id. */
    pipc::session::ProviderId providerId{1, 2, 3};
    /** @brief Unit Under Test. */
    MethodClient<void, int> testMethodClient{providerId};
};

/// @addtogroup MethodClientWithInput_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test the () operator.**
///
/// **Test Steps**
///
///  #. Mock isGrantDenied() of the internal client implementation to return true.
///  #. Call the () operator with some argument.
///  #. Mock sendRequest() of the internal client implementation to return
///     kGeneralError.
///  #. Call the () operator with some argument.
///  #. Mock sendRequest() of the internal client implementation to return
///     kOk.
///  #. Call the () operator with some argument.
///
/// **Expected Result**
///
///  #. The returned future of the 1st call is ready and indicates a
///     kGrantEnforcementError.
///  #. The request map is empty after the first call.
///  #. The returned future of the 2nd call is ready and indicates a
///     kNetworkBindingFailure.
///  #. The request map has one element after the second call.
///  #. The returned future of the 3rd call is not ready.
///
/// @endverbatim
TEST_F(MethodClientWithInput_UT, CallOperator)
{
    // IAM grant error
    {
        EXPECT_CALL(testMethodClient.methodClientImpl_, isGrantDenied).WillOnce(Return(true));
        auto future = testMethodClient(42);
        EXPECT_EQ(testMethodClient.requestMap_.size(), 0);
        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(result.Error(), ara::com::ComErrc::kGrantEnforcementError);
    }

    // PIPC's sendRequest returns an error
    {
        EXPECT_CALL(testMethodClient.methodClientImpl_, isGrantDenied).WillOnce(Return(false));
        EXPECT_CALL(testMethodClient.methodClientImpl_, sendRequest(_, _, pipc::utils::NoLock{}))
            .WillOnce(Return(pipc::ReturnCode::kGeneralError));
        auto future = testMethodClient(42);
        EXPECT_EQ(testMethodClient.requestMap_.size(), 0);
        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
    }

    // PIPC's sendRequest returns kOk
    {
        EXPECT_CALL(testMethodClient.methodClientImpl_, isGrantDenied).WillOnce(Return(false));
        EXPECT_CALL(testMethodClient.methodClientImpl_, sendRequest(_, _, pipc::utils::NoLock{}))
            .WillOnce(Return(pipc::ReturnCode::kOk));
        auto future = testMethodClient(42);
        EXPECT_EQ(testMethodClient.requestMap_.size(), 1);
        ASSERT_FALSE(future.is_ready());
    }
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
