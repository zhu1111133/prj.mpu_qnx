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

#include "ara/com/types.h"
#include "mocks/ara/com/Mock_IProxyEvent.hpp"
#include "mocks/ara/com/Mock_IProxyField.hpp"
#include "mocks/ara/com/Mock_IProxyMethod.hpp"

#include "gtest/gtest.h"
#include <gmock/gmock-spec-builders.h>

namespace com
{
namespace testing
{
using SampleType          = uint8_t;
using SamplePointer       = ara::com::SamplePtr<const SampleType>;
using ComErrc             = ara::com::ComErrc;
using GetSampleReturnCode = ara::com::testing::Mock_IProxyEvent<SampleType>::GetSampleReturnCode;

using namespace ::testing;

// Stubbed sample processor
auto SampleProcessor = [](ara::com::SamplePtr<SampleType const> sample) {
    (void)sample;
    return;
};

// Test types for proxy/skeleton method mocks
using Arg0Type   = uint8_t;
using Arg1Type   = bool;
using OutputType = uint8_t;

TEST(Mock_IProxyEvent, BasicTest)
{
    ::ara::com::testing::Mock_IProxyEvent<SampleType> mockIProxyEvent;

    // Call a basic method on the mock
    {
        EXPECT_CALL(mockIProxyEvent, Unsubscribe());
        mockIProxyEvent.Unsubscribe();
    }

    // Call GetNewSamples and return 0 samples
    {
        EXPECT_CALL(mockIProxyEvent, GetSubscriptionState()).WillOnce(Return(ara::com::SubscriptionState::kSubscribed));
        EXPECT_CALL(mockIProxyEvent, GetSample(true))
            .WillOnce(Return(ByMove(
                ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(GetSampleReturnCode::kNoSample))));

        auto result = mockIProxyEvent.GetNewSamples(SampleProcessor);
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(result.Value(), 0);
    }

    // Call GetNewSamples and return 1 sample
    {
        std::function<void(const SampleType*)> l_customDeleter = [&](const SampleType*) {};
        EXPECT_CALL(mockIProxyEvent, GetSubscriptionState()).WillOnce(Return(ara::com::SubscriptionState::kSubscribed));
        EXPECT_CALL(mockIProxyEvent, GetSample(true))
            .WillOnce(Return(ByMove(ara::core::Result<SamplePointer, GetSampleReturnCode>::FromValue(
                SamplePointer(pipc::loan::LoanedSamplePtr<const SampleType>())))));
        EXPECT_CALL(mockIProxyEvent, GetSample(false))
            .WillRepeatedly(Return(ByMove(
                ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(GetSampleReturnCode::kNoSample))));

        auto result = mockIProxyEvent.GetNewSamples(SampleProcessor);
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(result.Value(), 1U);
    }
}

TEST(Mock_IProxyField, BasicTest)
{
    ::ara::com::testing::Mock_IProxyField<SampleType> mockIProxyField;

    // Call a basic method on the mock
    {
        EXPECT_CALL(mockIProxyField, Unsubscribe());
        mockIProxyField.Unsubscribe();
    }

    // Call GetNewSamples and return 0 samples
    {
        EXPECT_CALL(mockIProxyField, GetSubscriptionState()).WillOnce(Return(ara::com::SubscriptionState::kSubscribed));
        EXPECT_CALL(mockIProxyField, GetSample(_))
            .WillOnce(Return(ByMove(
                ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(GetSampleReturnCode::kNoSample))));

        auto result = mockIProxyField.GetNewSamples(SampleProcessor);
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(result.Value(), 0U);
    }
}

// Instantiate Mock_IProxyMethodFireForget and see if everything builds & runs..
TEST(Mock_IProxyMethodFireForget, BasicTest)
{
    // One argument
    {
        ::ara::com::testing::Mock_IProxyMethodFireForgetArg1<Arg0Type> mockIProxyMethod;
        EXPECT_CALL(mockIProxyMethod, BracketOperator(7));
        mockIProxyMethod(7);
    }

    // Two arguments
    {
        ::ara::com::testing::Mock_IProxyMethodFireForgetArg2<Arg0Type, Arg1Type> mockIProxyMethod;
        EXPECT_CALL(mockIProxyMethod, BracketOperator(7, true));
        mockIProxyMethod(7, true);
    }
}

// Instantiate Mock_IProxyMethod and see if everything builds & runs..
TEST(Mock_IProxyMethod, BasicTest)
{
    // One argument
    {
        ::ara::com::testing::Mock_IProxyMethodArg1<OutputType, Arg0Type> mockIProxyMethod;
        EXPECT_CALL(mockIProxyMethod, BracketOperator(7U)).WillOnce(Return((OutputType)8U));
        auto future = mockIProxyMethod(7U);
        ASSERT_EQ(future.get(), 8U);
    }

    // Two arguments
    {
        ::ara::com::testing::Mock_IProxyMethodArg2<OutputType, Arg0Type, Arg1Type> mockIProxyMethod;
        EXPECT_CALL(mockIProxyMethod, BracketOperator(13U, true)).WillOnce(Return((OutputType)11U));
        auto future = mockIProxyMethod(13U, true);
        ASSERT_EQ(future.get(), 11U);
    }
}

} // namespace testing
} // namespace com
