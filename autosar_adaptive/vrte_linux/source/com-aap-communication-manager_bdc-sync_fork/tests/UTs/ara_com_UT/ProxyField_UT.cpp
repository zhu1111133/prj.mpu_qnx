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

#include "mocks/ara/com/Mock_IProxyField.hpp"
#include "utils/type_traits_utils.hpp"

#include "gtest/gtest.h"

#define private public
#include "ara/com/ProxyField.hpp"
#undef private

namespace com
{
namespace testing
{
using FieldType     = uint8_t;
using SamplePointer = ara::com::SamplePtr<const FieldType>;
using ComErrc       = ara::com::ComErrc;
using namespace ::testing;
using GetSampleReturnCode = ara::com::testing::Mock_IProxyField<FieldType>::GetSampleReturnCode;

// Stubbed sample processor
auto SampleProcessor = [](ara::com::SamplePtr<FieldType const> sample) {
    (void)sample;
    return;
};

/// @defgroup ProxyField_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProxyField_CT
///     :id: TS_UT_ProxyField
///     :status: accepted
///     :tests: SWS_CM_00112, SWS_CM_00113
///
///         **Test Design**
///             Unit tests for ProxyField.
///
///         .. doxygengroup:: ProxyField_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class ProxyField_UT : public testing ::Test
{
private:
    ara::com::UniquePtr<::ara::com::testing::Mock_IProxyField<FieldType>> tmp
        = std::make_unique<ara::com::testing::Mock_IProxyField<FieldType>>();

public:
    ara::com::testing::Mock_IProxyField<FieldType>* mockIProxyField{tmp.get()};
    ara::com::ProxyField<FieldType> proxyField{std::move(tmp)};
};

/// @addtogroup ProxyField_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the signatures of API functions are as expected**
///
/// **Test Steps:**
///
///   1. Check the function signature of Get.
///
///   **Expected Result:**
///   The return type is ara::core::Future<FieldType> with no argument.
///
///   2. Check the function signature of Set.
///
///   **Expected Result:**
///   The return type is ara::core::Future<FieldType> and argument type is const FieldType& value
///
/// @ID{[SWS_CM_00112]}
/// @ID{[SWS_CM_00113]}
/// @endverbatim
TEST_F(ProxyField_UT, API_Signatures)
{
    EXPECT_TRUE((is_same_v<decltype(proxyField.Get()), ara::core::Future<FieldType>>));

    EXPECT_TRUE((is_same_v<decltype(proxyField.Set(std::declval<const FieldType&>())), ara::core::Future<FieldType>>));
}

/// @addtogroup ProxyField_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that function calls are redirected as expected**
///
/// **Test Steps:**
///
///     1. Call the Field's API functions.
///
///         **Expected Result:**
///         The impl mock is called.
///
/// @endverbatim
TEST_F(ProxyField_UT, FunctionRedirection)
{
    EXPECT_CALL(*mockIProxyField, GetSubscriptionState())
        .Times(2)
        .WillRepeatedly(Return(ara::com::SubscriptionState::kSubscribed));
    EXPECT_CALL(*mockIProxyField, Subscribe(_)).WillOnce(Return(ByMove(ara::core::Result<void>::FromValue())));
    EXPECT_CALL(*mockIProxyField, Unsubscribe());
    EXPECT_CALL(*mockIProxyField, SetSubscriptionStateChangeHandler(_))
        .WillOnce(Return(ByMove(ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable))));
    EXPECT_CALL(*mockIProxyField, UnsetSubscriptionStateChangeHandler());
    EXPECT_CALL(*mockIProxyField, SetReceiveHandler(_)).WillOnce(Return(ByMove(ara::core::Result<void>::FromValue())));
    EXPECT_CALL(*mockIProxyField, UnsetReceiveHandler()).WillOnce(Return(ByMove(ara::core::Result<void>::FromValue())));
    EXPECT_CALL(*mockIProxyField, GetFreeSampleCount()).WillOnce(Return(1));
    EXPECT_CALL(*mockIProxyField, GetE2EStateMachineState()).WillOnce(Return(ara::com::e2e::SMState::kValid));
    EXPECT_CALL(*mockIProxyField, GetSample(_))
        .WillOnce(Return(ByMove(ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
            GetSampleReturnCode::kIpcTransportError))));
    EXPECT_CALL(*mockIProxyField, Get()).WillOnce(Invoke([]() {
        ::ara::core::Promise<FieldType> p;
        p.set_value(1);
        return p.get_future();
    }));
    EXPECT_CALL(*mockIProxyField, Set(_)).WillOnce(Invoke([](const FieldType& value) {
        ::ara::core::Promise<FieldType> p;
        p.set_value(value);
        return p.get_future();
    }));

    EXPECT_EQ(proxyField.GetSubscriptionState(), ara::com::SubscriptionState::kSubscribed);

    ::ara::core::Result<void> result = proxyField.Subscribe(0U);
    EXPECT_TRUE(result.HasValue());

    proxyField.Unsubscribe();

    result = proxyField.SetSubscriptionStateChangeHandler(ara::com::SubscriptionStateChangeHandler());
    EXPECT_TRUE(result.CheckError(ComErrc::kServiceNotAvailable));

    proxyField.UnsetSubscriptionStateChangeHandler();

    result = proxyField.SetReceiveHandler(ara::com::EventReceiveHandler());
    EXPECT_TRUE(result.HasValue());

    result = proxyField.UnsetReceiveHandler();
    EXPECT_TRUE(result.HasValue());

    EXPECT_EQ(proxyField.GetFreeSampleCount(), 1);

    EXPECT_EQ(proxyField.GetE2EStateMachineState(), ara::com::e2e::SMState::kValid);

    ::ara::core::Result<size_t> sample = proxyField.GetNewSamples(SampleProcessor);
    EXPECT_TRUE(sample.CheckError(ComErrc::kCommunicationStackError));

    ::ara::core::Future<FieldType> future = proxyField.Get();
    ASSERT_TRUE(future.is_ready());
    EXPECT_EQ(future.get(), 1);

    future = proxyField.Set(42);
    ASSERT_TRUE(future.is_ready());
    EXPECT_EQ(future.get(), 42);
}

/**
 * \test Compile-time test for method existence
 *
 * This is a compile-time check to test whether methods are really absent when not configured.
 *
 * \remark This test relies on the condition that the class is really using its internal API
 * to conditionally compile the methods. It is not possible to directly check for the existence
 * of the methods, because the decltype operator required in the checker template would need to
 * explicitly define the enabler condition.
 */
using FieldNoGetter = ara::com::ProxyField<FieldType, false, true, true>;
static_assert(FieldNoGetter::HasGetSubscriptionState(), "Method's existence doesn't match expectation.");
static_assert(FieldNoGetter::HasSubscribe(), "Method's existence doesn't match expectation.");
static_assert(FieldNoGetter::HasUnsubscribe(), "Method's existence doesn't match expectation.");
static_assert(FieldNoGetter::HasSetSubscriptionStateChangeHandler(), "Method's existence doesn't match expectation.");
static_assert(FieldNoGetter::HasUnsetSubscriptionStateChangeHandler(), "Method's existence doesn't match expectation.");
static_assert(FieldNoGetter::HasSetReceiveHandler(), "Method's existence doesn't match expectation.");
static_assert(FieldNoGetter::HasUnsetReceiveHandler(), "Method's existence doesn't match expectation.");
static_assert(FieldNoGetter::HasGetFreeSampleCount(), "Method's existence doesn't match expectation.");
static_assert(FieldNoGetter::HasGetE2EStateMachineState(), "Method's existence doesn't match expectation.");
static_assert(FieldNoGetter::HasGetNewSamples(), "Method's existence doesn't match expectation.");
static_assert(FieldNoGetter::HasGetSample(), "Method's existence doesn't match expectation.");
static_assert(!FieldNoGetter::HasGet(), "Method's existence doesn't match expectation.");
static_assert(FieldNoGetter::HasSet(), "Method's existence doesn't match expectation.");

using FieldNoSetter = ara::com::ProxyField<FieldType, true, false, true>;
static_assert(FieldNoSetter::HasGetSubscriptionState(), "Method's existence doesn't match expectation.");
static_assert(FieldNoSetter::HasSubscribe(), "Method's existence doesn't match expectation.");
static_assert(FieldNoSetter::HasUnsubscribe(), "Method's existence doesn't match expectation.");
static_assert(FieldNoSetter::HasSetSubscriptionStateChangeHandler(), "Method's existence doesn't match expectation.");
static_assert(FieldNoSetter::HasUnsetSubscriptionStateChangeHandler(), "Method's existence doesn't match expectation.");
static_assert(FieldNoSetter::HasSetReceiveHandler(), "Method's existence doesn't match expectation.");
static_assert(FieldNoSetter::HasUnsetReceiveHandler(), "Method's existence doesn't match expectation.");
static_assert(FieldNoSetter::HasGetFreeSampleCount(), "Method's existence doesn't match expectation.");
static_assert(FieldNoSetter::HasGetE2EStateMachineState(), "Method's existence doesn't match expectation.");
static_assert(FieldNoSetter::HasGetNewSamples(), "Method's existence doesn't match expectation.");
static_assert(FieldNoSetter::HasGetSample(), "Method's existence doesn't match expectation.");
static_assert(FieldNoSetter::HasGet(), "Method's existence doesn't match expectation.");
static_assert(!FieldNoSetter::HasSet(), "Method's existence doesn't match expectation.");

using FieldNoNotifier = ara::com::ProxyField<FieldType, true, true, false>;
static_assert(!FieldNoNotifier::HasGetSubscriptionState(), "Method's existence doesn't match expectation.");
static_assert(!FieldNoNotifier::HasSubscribe(), "Method's existence doesn't match expectation.");
static_assert(!FieldNoNotifier::HasUnsubscribe(), "Method's existence doesn't match expectation.");
static_assert(!FieldNoNotifier::HasSetSubscriptionStateChangeHandler(), "Method's existence doesn't match expectation.");
static_assert(!FieldNoNotifier::HasUnsetSubscriptionStateChangeHandler(),
              "Method's existence doesn't match expectation.");
static_assert(!FieldNoNotifier::HasSetReceiveHandler(), "Method's existence doesn't match expectation.");
static_assert(!FieldNoNotifier::HasUnsetReceiveHandler(), "Method's existence doesn't match expectation.");
static_assert(!FieldNoNotifier::HasGetFreeSampleCount(), "Method's existence doesn't match expectation.");
static_assert(!FieldNoNotifier::HasGetE2EStateMachineState(), "Method's existence doesn't match expectation.");
static_assert(!FieldNoNotifier::HasGetNewSamples(), "Method's existence doesn't match expectation.");
static_assert(!FieldNoNotifier::HasGetSample(), "Method's existence doesn't match expectation.");
static_assert(FieldNoNotifier::HasGet(), "Method's existence doesn't match expectation.");
static_assert(FieldNoNotifier::HasSet(), "Method's existence doesn't match expectation.");

} // namespace testing
} // namespace com
