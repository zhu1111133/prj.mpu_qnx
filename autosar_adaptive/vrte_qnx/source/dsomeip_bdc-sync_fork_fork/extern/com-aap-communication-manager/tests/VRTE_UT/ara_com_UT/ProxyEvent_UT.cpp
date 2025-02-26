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

// utils for API signature tests
#include "utils/type_traits_utils.hpp"

// Unit under Test
#include "ara/com/ProxyEvent.hpp"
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

/// @defgroup ProxyEvent_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProxyEvent_UT
///     :id: TS_UT_ProxyEvent
///     :status: accepted
///     :tests: SWS_CM_EXT_00141_1, SWS_CM_EXT_00183_1, SWS_CM_EXT_00701_1, SWS_CM_EXT_00705_1, SWS_CM_EXT_00300
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Unit tests for ProxyEvent.
///
///     **Test Design**
///
///         Check the creation of a new ProxyEvent instance and call the various member functions.
///
///         .. doxygengroup:: ProxyEvent_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class ProxyEvent_UT : public testing::Test
{
private:
    ara::com::UniquePtr<::ara::com::testing::Mock_IProxyEvent<SampleType>> tmp
        = std::make_unique<ara::com::testing::Mock_IProxyEvent<SampleType>>();

public:
    ara::com::testing::Mock_IProxyEvent<SampleType>* mockIProxyEvent{tmp.get()};
    ara::com::ProxyEvent<SampleType> proxyEvent{std::move(tmp)};
};

/// @addtogroup ProxyEvent_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the signatures of API functions are as expected**
///
/// **Test Steps:**
///  1. Check the function signature of Subscribe.
///  2. Check the function signature of GetSubscriptionState.
///  3. Check the function signature of GetNewSamples.
///  4. Check the function signature of GetFreeSampleCount.
///  5. Check the function signature of UnsetReceiveHandler.
///
/// **Expected Result:**
///  1. Subscribe returns a ara::core::Result<void> and takes one argument
///     of std::size_t.
///  2. GetSubscriptionState returns a ara::com::SubscriptionState and takes no argument.
///  3. GetNewSamples returns a ara::core::Result<std::size_t> and takes two arguments
///     of type F&& (template) and std::size_t.
///  4. GetFreeSampleCount returns a std::size_t and takes no argument.
///  5. UnsetReceiveHandler returns a ara::core::Result<void> and takes no argument.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00141_1]}
// @ID{[SWS_CM_EXT_00183_1]}
// @ID{[SWS_CM_EXT_00701_1]}
// @ID{[SWS_CM_EXT_00705_1]}
// @ID{[SWS_CM_EXT_00300]}
TEST_F(ProxyEvent_UT, API_Signatures)
{
    using SubscribeTraits = function_traits<decltype(&ara::com::ProxyEvent<SampleType>::Subscribe)>;
    EXPECT_TRUE((is_same_v<SubscribeTraits::return_type, ara::core::Result<void>>));
    EXPECT_TRUE((is_same_v<SubscribeTraits::arg<0>::type, std::size_t>));
    EXPECT_EQ(SubscribeTraits().NArgs, 1);

    using GetSubscriptionStateTraits = function_traits<decltype(&ara::com::ProxyEvent<SampleType>::GetSubscriptionState)>;
    EXPECT_TRUE((is_same_v<GetSubscriptionStateTraits::return_type, ara::com::SubscriptionState>));
    EXPECT_EQ(GetSubscriptionStateTraits().NArgs, 0);

    // using GetNewSamplesTraits = function_traits<decltype(&ara::com::ProxyEvent<SampleType>::GetNewSamples)>; <--
    // <-- decltype doesn't work in this case because GetNewSamples is overloaded and we need to specify which version
    // do we want to use
    EXPECT_TRUE(
        (is_same_v<
            decltype(proxyEvent.GetNewSamples(std::declval<std::function<void(ara::com::SamplePtr<SampleType const>)>>(),
                                              std::declval<std::size_t>())),
            ara::core::Result<std::size_t>>));

    using GetFreeSampleCountTraits = function_traits<decltype(&ara::com::ProxyEvent<SampleType>::GetFreeSampleCount)>;
    EXPECT_TRUE((is_same_v<GetFreeSampleCountTraits::return_type, std::size_t>));
    EXPECT_EQ(GetFreeSampleCountTraits().NArgs, 0);

    using UnsetReceiveHandlerTraits = function_traits<decltype(&ara::com::ProxyEvent<SampleType>::UnsetReceiveHandler)>;
    EXPECT_TRUE((is_same_v<UnsetReceiveHandlerTraits::return_type, ara::core::Result<void>>));
    EXPECT_EQ(UnsetReceiveHandlerTraits().NArgs, 0);
}

/// @addtogroup ProxyEvent_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that function calls are redirected as expected**
///
/// **Test Steps**
///  1. Call the Event's API functions.
///
/// **Expected Result**
///  The return values of the Event´s API function are es expected.
///
/// @endverbatim
TEST_F(ProxyEvent_UT, FunctionRedirection)
{
    EXPECT_CALL(*mockIProxyEvent, GetSubscriptionState())
        .Times(2)
        .WillRepeatedly(Return(ara::com::SubscriptionState::kSubscribed));

    EXPECT_CALL(*mockIProxyEvent, Subscribe(_)).WillOnce(Return(ByMove(ara::core::Result<void>::FromValue())));
    EXPECT_CALL(*mockIProxyEvent, Unsubscribe());
    EXPECT_CALL(*mockIProxyEvent, SetSubscriptionStateChangeHandler(_))
        .WillOnce(Return(ByMove(ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable))));
    EXPECT_CALL(*mockIProxyEvent, UnsetSubscriptionStateChangeHandler());
    EXPECT_CALL(*mockIProxyEvent, SetReceiveHandler(_)).WillOnce(Return(ByMove(ara::core::Result<void>::FromValue())));
    EXPECT_CALL(*mockIProxyEvent, UnsetReceiveHandler()).WillOnce(Return(ByMove(ara::core::Result<void>::FromValue())));
    EXPECT_CALL(*mockIProxyEvent, GetFreeSampleCount()).WillOnce(Return(1));
    EXPECT_CALL(*mockIProxyEvent, GetE2EStateMachineState()).WillOnce(Return(ara::com::e2e::SMState::kValid));
    EXPECT_CALL(*mockIProxyEvent, GetSample(_))
        .WillOnce(Return(ByMove(ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
            GetSampleReturnCode::kIpcTransportError))));

    EXPECT_EQ(proxyEvent.GetSubscriptionState(), ara::com::SubscriptionState::kSubscribed);

    ::ara::core::Result<void> result = proxyEvent.Subscribe(0U);
    EXPECT_TRUE(result.HasValue());

    proxyEvent.Unsubscribe();

    result = proxyEvent.SetSubscriptionStateChangeHandler(ara::com::SubscriptionStateChangeHandler());
    EXPECT_TRUE(result.CheckError(ComErrc::kServiceNotAvailable));

    proxyEvent.UnsetSubscriptionStateChangeHandler();

    result = proxyEvent.SetReceiveHandler(ara::com::EventReceiveHandler());
    EXPECT_TRUE(result.HasValue());

    result = proxyEvent.UnsetReceiveHandler();
    EXPECT_TRUE(result.HasValue());

    EXPECT_EQ(proxyEvent.GetFreeSampleCount(), 1);

    EXPECT_EQ(proxyEvent.GetE2EStateMachineState(), ara::com::e2e::SMState::kValid);

    ::ara::core::Result<size_t> sample = proxyEvent.GetNewSamples([](auto) {});
    EXPECT_TRUE(sample.CheckError(ComErrc::kCommunicationStackError));
}

} // namespace testing
} // namespace com
