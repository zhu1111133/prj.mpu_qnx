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
/** @brief Tests for MethodClient without input arguments. */
class MethodClientWithoutInput_UT : public ::testing::Test
{
public:
    /** @brief Provider Id. */
    pipc::session::ProviderId providerId{1, 2, 3};
    /** @brief Unit Under Test. */
    MethodClient<void, void> testMethodClient{providerId};
};

/** @test Call operator. */
TEST_F(MethodClientWithoutInput_UT, CallOperator)
{
    // PIPC's sendRequest returns an error
    {
        EXPECT_CALL(testMethodClient.methodClientImpl_, sendRequest(_, pipc::utils::NoLock{})).WillOnce(Return(pipc::ReturnCode::kGeneralError));
        auto future = testMethodClient();
        EXPECT_EQ(testMethodClient.requestMap_.size(), 0);
        ASSERT_TRUE(future.is_ready());
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
        ASSERT_EQ(result.Error(), ara::com::ComErrc::kNetworkBindingFailure);
    }

    // PIPC's sendRequest returns kOk
    {
        EXPECT_CALL(testMethodClient.methodClientImpl_, sendRequest(_, pipc::utils::NoLock{})).WillOnce(Return(pipc::ReturnCode::kOk));
        auto future = testMethodClient();
        EXPECT_EQ(testMethodClient.requestMap_.size(), 1);
        ASSERT_FALSE(future.is_ready());
    }
}

/** @brief Tests for MethodClient with input arguments. */
class MethodClientWithInput_UT : public ::testing::Test
{
public:
    /** @brief Provider Id. */
    pipc::session::ProviderId providerId{1, 2, 3};
    /** @brief Unit Under Test. */
    MethodClient<void, int> testMethodClient{providerId};
};

/** @test Call operator. */
TEST_F(MethodClientWithInput_UT, CallOperator)
{
    // PIPC's sendRequest returns an error
    {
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
