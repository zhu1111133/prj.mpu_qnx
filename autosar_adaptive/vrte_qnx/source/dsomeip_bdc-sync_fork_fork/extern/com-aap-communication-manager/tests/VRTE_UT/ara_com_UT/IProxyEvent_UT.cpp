//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Proxy_Mocks_UT.cpp
/// @brief     Test cases for proxy-side mock classes
/// @author    crg2fe
//=============================================================================

#include "mocks/ara/com/Mock_IProxyEvent.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace testing
{
using SampleType          = uint8_t;
using SamplePointer       = ara::com::SamplePtr<const SampleType>;
using ComErrc             = ara::com::ComErrc;
using GetSampleReturnCode = ara::com::testing::Mock_IProxyEvent<SampleType>::GetSampleReturnCode;
using SubscriptionState   = ara::com::SubscriptionState;
using Result              = ara::core::Result<SamplePointer, GetSampleReturnCode>;
using namespace ::testing;

/// @defgroup IProxyEvent_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: IProxyEvent_UT
///     :id: TS_UT_IProxyEvent
///     :status: accepted
///     :tests: SWS_CM_EXT_00703_1, SWS_CM_EXT_00704_1, SWS_CM_EXT_90003
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Unit tests for IProxyEvent.
///
///     **Test Design**
///
///         Google test that mocks a IProxyEvent instance and calls the various member functions.
///
///         .. doxygengroup:: IProxyEvent_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class IProxyEvent_UT : public testing::Test
{
public:
    ara::com::testing::Mock_IProxyEvent<SampleType> mockIProxyEvent;
};

/// @addtogroup IProxyEvent_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the returned ara::core::Result of GetNewSaples() is according to the different conditions**
///
/// **Test Steps**
///  1. Call GetNewSamples() with different combinations of Subscription States, Samples and Errors.
///
/// **Expected Result**
///  The expectations described in the test are satisfied.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00703_1]}
// @ID{[SWS_CM_EXT_00704_1]}
TEST_F(IProxyEvent_UT, GetNewSamples)
{
    // No service subscription.
    {
        EXPECT_CALL(mockIProxyEvent, GetSubscriptionState())
            .WillOnce(Return(ara::com::SubscriptionState::kNotSubscribed));

        auto result = mockIProxyEvent.GetNewSamples([](auto) {});
        EXPECT_TRUE(result.CheckError(ComErrc::kServiceNotAvailable));
    }

    // Subscription pending and no sample available.
    {
        EXPECT_CALL(mockIProxyEvent, GetSubscriptionState())
            .WillOnce(Return(ara::com::SubscriptionState::kSubscriptionPending));
        EXPECT_CALL(mockIProxyEvent, GetSample(true))
            .WillOnce(Return(ByMove(Result::FromError(GetSampleReturnCode::kNoSample))));

        auto result = mockIProxyEvent.GetNewSamples([](auto) {});
        EXPECT_TRUE(result.HasValue());
        EXPECT_EQ(result.Value(), 0);
    }

    // Service subscription and sample has value.
    {
        EXPECT_CALL(mockIProxyEvent, GetSubscriptionState()).WillOnce(Return(ara::com::SubscriptionState::kSubscribed));
        EXPECT_CALL(mockIProxyEvent, GetSample(true))
            .WillOnce(Return(ByMove(Result::FromValue(SamplePointer(pipc::loan::LoanedSamplePtr<const SampleType>())))));
        EXPECT_CALL(mockIProxyEvent, GetSample(false))
            .WillRepeatedly(Return(ByMove(Result::FromError(GetSampleReturnCode::kNoSample))));

        auto result = mockIProxyEvent.GetNewSamples([](auto) {});
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(result.Value(), 1U);
    }

    // Service subscription but no sample available.
    {
        EXPECT_CALL(mockIProxyEvent, GetSubscriptionState()).WillOnce(Return(ara::com::SubscriptionState::kSubscribed));
        EXPECT_CALL(mockIProxyEvent, GetSample(true))
            .WillOnce(Return(ByMove(Result::FromError(GetSampleReturnCode::kNoSample))));

        auto result = mockIProxyEvent.GetNewSamples([](auto) {});
        EXPECT_TRUE(result.HasValue());
        EXPECT_EQ(result.Value(), 0);
    }

    // Max Samples reached, reading last sample
    {
        EXPECT_CALL(mockIProxyEvent, GetSubscriptionState()).WillOnce(Return(ara::com::SubscriptionState::kSubscribed));
        EXPECT_CALL(mockIProxyEvent, GetSample(true))
            .WillOnce(Return(ByMove(Result::FromValue(SamplePointer(pipc::loan::LoanedSamplePtr<const SampleType>())))));
        EXPECT_CALL(mockIProxyEvent, GetSample(false))
            .WillRepeatedly(Return(ByMove(Result::FromError(GetSampleReturnCode::kMaxSamplesReached))));

        auto result = mockIProxyEvent.GetNewSamples([](auto) {}, 2);
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(result.Value(), 1U);
    }

    // Max Samples reached, no samples were read
    {
        EXPECT_CALL(mockIProxyEvent, GetSubscriptionState()).WillOnce(Return(ara::com::SubscriptionState::kSubscribed));
        EXPECT_CALL(mockIProxyEvent, GetSample(true))
            .WillOnce(Return(ByMove(Result::FromError(GetSampleReturnCode::kMaxSamplesReached))));

        auto result = mockIProxyEvent.GetNewSamples([](auto) {}, 1);
        EXPECT_TRUE(result.CheckError(ComErrc::kMaxSamplesExceeded));
    }

    // Serialized Error.
    {
        EXPECT_CALL(mockIProxyEvent, GetSubscriptionState()).WillOnce(Return(ara::com::SubscriptionState::kSubscribed));
        EXPECT_CALL(mockIProxyEvent, GetSample(true))
            .WillRepeatedly(Return(ByMove(Result::FromError(GetSampleReturnCode::kSerializerError))));

        auto result = mockIProxyEvent.GetNewSamples([](auto) {});
        EXPECT_TRUE(result.CheckError(ComErrc::kNetworkBindingFailure));
    }

    // E2E Error.
    {
        EXPECT_CALL(mockIProxyEvent, GetSubscriptionState()).WillOnce(Return(ara::com::SubscriptionState::kSubscribed));
        EXPECT_CALL(mockIProxyEvent, GetSample(true))
            .WillRepeatedly(Return(ByMove(Result::FromError(GetSampleReturnCode::kE2EError))));

        auto result = mockIProxyEvent.GetNewSamples([](auto) {});
        EXPECT_TRUE(result.CheckError(ComErrc::kCommunicationStackError));
    }

    // samplesRead < maxNumberOfSamples
    {
        EXPECT_CALL(mockIProxyEvent, GetSubscriptionState()).WillOnce(Return(ara::com::SubscriptionState::kSubscribed));

        auto result = mockIProxyEvent.GetNewSamples([](auto) {}, 0);
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(result.Value(), 0U);
    }

    // SomeIpHeaderBroken Error.
    {
        EXPECT_CALL(mockIProxyEvent, GetSubscriptionState()).WillOnce(Return(ara::com::SubscriptionState::kSubscribed));
        EXPECT_CALL(mockIProxyEvent, GetSample(true))
            .WillRepeatedly(Return(ByMove(Result::FromError(GetSampleReturnCode::kSomeIpHeaderBroken))));

        auto result = mockIProxyEvent.GetNewSamples([](auto) {});
        EXPECT_TRUE(result.CheckError(ComErrc::kCommunicationStackError));
    }

    // Invalid Error.
    {
        EXPECT_CALL(mockIProxyEvent, GetSubscriptionState()).WillOnce(Return(ara::com::SubscriptionState::kSubscribed));
        EXPECT_CALL(mockIProxyEvent, GetSample(true))
            .WillRepeatedly(Return(ByMove(Result::FromError(static_cast<GetSampleReturnCode>(0xFF)))));

        auto result = mockIProxyEvent.GetNewSamples([](auto) {});
        EXPECT_TRUE(result.CheckError(ComErrc::kNetworkBindingFailure));
    }

    // IAM grant denied
    {
        EXPECT_CALL(mockIProxyEvent, isGrantDenied).WillOnce(Return(true));

        auto result = mockIProxyEvent.GetNewSamples([](auto) {});
        EXPECT_TRUE(result.CheckError(ComErrc::kGrantEnforcementError));
    }
}

} // namespace testing
} // namespace com
