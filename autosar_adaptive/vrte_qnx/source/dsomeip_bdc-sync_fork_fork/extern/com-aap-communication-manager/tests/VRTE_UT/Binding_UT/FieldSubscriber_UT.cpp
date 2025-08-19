//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "mocks/ara/com/Mock_IProxyEvent.hpp"
#include "mocks/ara/com/Mock_IProxyMethod.hpp"
#include "stubs/ara/log/logger.h"

#include "gtest/gtest.h"

#define private public
#define protected public
#include "binding/FieldSubscriber.hpp"
#undef private
#undef protected

#include <memory>

namespace com
{
namespace binding
{
namespace testing
{
using namespace ::testing;
using namespace ::com::binding;
using namespace ::ara::com;
using namespace ::ara::com::testing;

using SampleType = uint8_t;

/// @defgroup FieldSubscriber_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FieldSubscriber_UT
///     :id: TS_UT_FieldSubscriber
///     :status: accepted
///     :tests: SWS_CM_EXT_00100, SWS_CM_EXT_00109, SWS_CM_EXT_90003
///     :tags: test_req_based, test_boundary
///
///     **Test Scope**
///
///         This unit test case is to verify the functionalities of FieldSubscriber.
///
///     **Test Design**
///
///         Check the various member functions of FieldSubscriber.
///
///     .. doxygengroup:: FieldSubscriber_UT_Test_Cases
///         :project: VRTE
/// @endverbatim

class FieldSubscriber_UT : public ::testing::Test
{
public:
    using Mock_Notifier = Mock_IProxyEvent<SampleType>;
    using SamplePointer = Mock_Notifier::SamplePointer;
    using Mock_Getter   = Mock_IProxyMethod<SampleType>;
    // TODO: Make setter input 'const FieldType&'
    using Mock_Setter         = Mock_IProxyMethod<SampleType, SampleType>;
    using GetSampleReturnCode = ara::com::testing::Mock_IProxyEvent<SampleType>::GetSampleReturnCode;
    using FieldSubscriber     = com::binding::FieldSubscriber<SampleType>;

    UniquePtr<Mock_Notifier> tmpNotifier{new Mock_Notifier()};
    Mock_Notifier* notifier{tmpNotifier.get()};
    UniquePtr<Mock_Getter> tmpGetter{new Mock_Getter()};
    Mock_Getter* getter{tmpGetter.get()};
    UniquePtr<Mock_Setter> tmpSetter{new Mock_Setter()};
    Mock_Setter* setter{tmpSetter.get()};
};

/// @addtogroup FieldSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that function calls are redirected as expected**
///
/// **Test Steps**
///  1. Check the types of notifier, getter & setter.
///  2. Call all functions of FieldSubscriber.
///
/// **Expected Result**
///  1. Notifier, getter & setter type correspond to IProxyEvent & IProxyMethod.
///  2. All function calls are redirected to the corresponding instances
///     of notifier, getter or setter.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_00100, SWS_CM_EXT_00109]}
TEST_F(FieldSubscriber_UT, FunctionRedirection)
{
    FieldSubscriber fieldSubscriber{std::move(tmpNotifier), std::move(tmpGetter), std::move(tmpSetter)};

    // Check that the instances correspond to the correct interfaces
    static_assert(std::is_same<decltype(fieldSubscriber.notifier)::element_type, ara::com::IProxyEvent<SampleType>>::value,
                  "Notifier type check failed.");
    static_assert(std::is_same<decltype(fieldSubscriber.getter)::element_type, ara::com::IProxyMethod<SampleType>>::value,
                  "Getter type check failed.");
    static_assert(std::is_same<decltype(fieldSubscriber.setter)::element_type,
                               ara::com::IProxyMethod<SampleType, SampleType>>::value,
                  "Setter type check failed.");

    // Check that notifier calls are forwarded
    {
        // GetSubscriptionState() is called within Subscribe().
        EXPECT_CALL(*notifier, GetSubscriptionState()).Times(2);
        EXPECT_CALL(*notifier, Subscribe(_));
        EXPECT_CALL(*notifier, Unsubscribe());
        EXPECT_CALL(*notifier, SetSubscriptionStateChangeHandler(_));
        EXPECT_CALL(*notifier, UnsetSubscriptionStateChangeHandler());
        EXPECT_CALL(*notifier, SetReceiveHandler(_));
        EXPECT_CALL(*notifier, UnsetReceiveHandler());
        EXPECT_CALL(*notifier, GetFreeSampleCount());
        EXPECT_CALL(*notifier, GetE2EStateMachineState());
        EXPECT_CALL(*notifier, GetSample(_))
            .WillOnce(Return(ByMove(ara::core::Result<SamplePointer, GetSampleReturnCode>::FromError(
                GetSampleReturnCode::kIpcTransportError))));
        EXPECT_CALL(*notifier, isGrantDenied()).Times(2);

        fieldSubscriber.GetSubscriptionState();
        fieldSubscriber.Subscribe(0U);
        fieldSubscriber.Unsubscribe();
        fieldSubscriber.SetSubscriptionStateChangeHandler(ara::com::SubscriptionStateChangeHandler());
        fieldSubscriber.UnsetSubscriptionStateChangeHandler();
        fieldSubscriber.SetReceiveHandler(ara::com::EventReceiveHandler());
        fieldSubscriber.UnsetReceiveHandler();
        fieldSubscriber.GetFreeSampleCount();
        fieldSubscriber.GetE2EStateMachineState();
        fieldSubscriber.GetNewSamples([](auto) {});
        fieldSubscriber.isGrantDenied();
    }

    // Check that getter calls are forwarded
    {
        EXPECT_CALL(*getter, BracketOperator());

        fieldSubscriber.Get();
    }

    // Check that setter calls are forwarded
    {
        EXPECT_CALL(*setter, BracketOperator());

        fieldSubscriber.Set(42);
    }
}

/// @addtogroup FieldSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if FieldSubscriber behaves correctly when nullptr is passed as notifier initializer**
///
/// **Test Steps**
///  1. Set nullptr to notifier.
///  2. Call GetSubscriptionState.
///  3. Call Subscribe.
///  4. Call SetSubscriptionStateChangeHandler.
///  5. Call SetReceiveHandler.
///  6. Call UnsetReceiveHandler.
///  7. Call GetFreeSampleCount.
///  8. Call GetE2EStateMachineState.
///  9. Call GetSample.
///     Call GetSample directly instead of GetNewSample because GetNewSample does not call GetSample when the
///     notifier of GetSample is null.
///  10. Call Unsubscribe.
///  11. Call UnsetSubscriptionStateChangeHandler.
///
/// **Expected Result**
///  1. Notifier is equal to nullptr.
///  2. Returning a not subscription state.
///  3. Unable to subscribe, returning unavailable service.
///  4. SetSubscriptionStateChangeHandler should return ServiceNotAvailable.
///  5. SetReceiveHandler should return ServiceNotAvailable.
///  6. Attempting to UnsetReceiveHandler should return UnsetFailure.
///  7. Fetching sample count should return 0.
///  8. SM State should be disabled.
///  9. GetSample should return kIpcTransportError.
///  10. Unsubscribe should not do anything.
///  11. UnsetSubscriptionStateChangeHandler should not do anything.
///
/// @endverbatim
TEST_F(FieldSubscriber_UT, InvalidNotifier)
{
    // Prepare the UniquePtr objects for FieldSubscriber and move them in
    UniquePtr<Mock_Getter> tmpGetter{new Mock_Getter()};
    UniquePtr<Mock_Setter> tmpSetter{new Mock_Setter()};

    FieldSubscriber fieldSubscriber{nullptr, std::move(tmpGetter), std::move(tmpSetter)};
    EXPECT_EQ(nullptr, fieldSubscriber.notifier);

    // Returning a not subscription state
    {
        auto checkResult = fieldSubscriber.GetSubscriptionState();
        EXPECT_EQ(checkResult, SubscriptionState::kNotSubscribed);
    }

    // Unable to subscribe, returning unavailable service
    {
        auto checkResult = fieldSubscriber.Subscribe(0U);
        EXPECT_FALSE(checkResult.HasValue());
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kServiceNotAvailable);
    }

    // SetSubscriptionStateChangeHandler should return ServiceNotAvailable
    {
        auto checkResult = fieldSubscriber.SetSubscriptionStateChangeHandler(ara::com::SubscriptionStateChangeHandler());
        EXPECT_FALSE(checkResult.HasValue());
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kServiceNotAvailable);
    }

    // SetReceiveHandler should return ServiceNotAvailable
    {
        auto checkResult = fieldSubscriber.SetReceiveHandler(ara::com::EventReceiveHandler());
        EXPECT_FALSE(checkResult.HasValue());
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kServiceNotAvailable);
    }

    // Attempting to UnsetReceiveHandler should return UnsetFailure
    {
        auto checkResult = fieldSubscriber.UnsetReceiveHandler();
        EXPECT_FALSE(checkResult.HasValue());
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kUnsetFailure);
    }

    // Fetching sample count should return 0
    {
        auto checkResult = fieldSubscriber.GetFreeSampleCount();
        EXPECT_EQ(checkResult, 0U);
    }

    // SM State should be disabled
    {
        auto checkResult = fieldSubscriber.GetE2EStateMachineState();
        EXPECT_EQ(checkResult, ara::com::e2e::SMState::kStateMDisabled);
    }

    // GetSample should return kIpcTransportError
    {
        auto checkResult = fieldSubscriber.GetSample(1);
        EXPECT_FALSE(checkResult.HasValue());
        EXPECT_EQ(checkResult.Error(), GetSampleReturnCode::kIpcTransportError);
    }

    // Unsubscribe should not do anything
    {
        fieldSubscriber.Unsubscribe();
    }

    // UnsetSubscriptionStateChangeHandler should not do anything
    {
        fieldSubscriber.UnsetSubscriptionStateChangeHandler();
    }

    // isGrantDenied should return false
    {
        EXPECT_FALSE(fieldSubscriber.isGrantDenied());
    }
}

/// @addtogroup FieldSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if FieldSubscriber behaves correctly when nullptr is passed as setter initializer**
///
/// **Test Steps**
///  1. Create instance of FieldSubscriber with nullptr as setter initializer.
///  2. Call Set() on the instance.
///
/// **Expected Result**
///  Calling Set() results in ara::com::ComErrc::kServiceNotAvailable.
///
/// @endverbatim
TEST_F(FieldSubscriber_UT, InvalidSetter)
{
    // Prepare the UniquePtr objects for FieldSubscriber and move them in
    UniquePtr<Mock_Notifier> tmpNotifier{new Mock_Notifier()};
    UniquePtr<Mock_Getter> tmpGetter{new Mock_Getter()};

    FieldSubscriber fieldSubscriber{std::move(tmpNotifier), std::move(tmpGetter), nullptr};

    auto checkResult = fieldSubscriber.Set(42);
    EXPECT_EQ(checkResult.GetResult().Error(), ara::com::ComErrc::kServiceNotAvailable);
}

/// @addtogroup FieldSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if FieldSubscriber behaves correctly when nullptr is passed as getter initializer**
///
/// **Test Steps**
///  1. Create instance of FieldSubscriber with nullptr as getter initializer.
///  2. Call Get() on the instance.
///
/// **Expected Result**
///  Calling Get() results in ara::com::ComErrc::kServiceNotAvailable.
///
/// @endverbatim
TEST_F(FieldSubscriber_UT, InvalidGetter)
{
    // Prepare the UniquePtr objects for FieldSubscriber and move them in
    UniquePtr<Mock_Notifier> tmpNotifier{new Mock_Notifier()};
    UniquePtr<Mock_Setter> tmpSetter{new Mock_Setter()};

    FieldSubscriber fieldSubscriber{std::move(tmpNotifier), nullptr, std::move(tmpSetter)};

    auto checkResult = fieldSubscriber.Get();
    EXPECT_EQ(checkResult.GetResult().Error(), ara::com::ComErrc::kServiceNotAvailable);
}

/// @addtogroup FieldSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the behavior of init() and deinit() when each object (notifier, setter and getter) is nullptr**
///
/// **Test Steps**
///  1. Check the behavior of init() when the notifier, getter and setter are nullptr.
///  2. Check the behavior of deinit() when the notifier, getter and setter are nullptr.
///
/// **Expected Result**
///  Notifiers, getters and setters are nullptr. Processings end without aborting.
///
/// @endverbatim
TEST_F(FieldSubscriber_UT, InitDeinitNullptr)
{
    FieldSubscriber fieldSubscriber{nullptr, nullptr, nullptr};

    EXPECT_EQ(nullptr, fieldSubscriber.notifier);
    EXPECT_EQ(nullptr, fieldSubscriber.getter);
    EXPECT_EQ(nullptr, fieldSubscriber.setter);
    fieldSubscriber.init();

    EXPECT_EQ(nullptr, fieldSubscriber.notifier);
    EXPECT_EQ(nullptr, fieldSubscriber.getter);
    EXPECT_EQ(nullptr, fieldSubscriber.setter);
    fieldSubscriber.deinit();
}

/// @addtogroup FieldSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the behavior of init() and deinit() when each object (notifier, setter and getter) is valid**
///
/// **Test Steps**
///  1. Check the behavior of init() when the notifier, getter and setter are valid.
///  2. Check the behavior of deinit() when the notifier, getter and setter are valid.
///
/// **Expected Result**
///  Processings end without aborting.
///
/// @endverbatim
TEST_F(FieldSubscriber_UT, InitDeinit)
{
    FieldSubscriber fieldSubscriber{std::move(tmpNotifier), std::move(tmpGetter), std::move(tmpSetter)};

    EXPECT_CALL(*notifier, init()); // Check that the Init Notifier is called.
    EXPECT_CALL(*getter, init());   // Check that the Init Getter is called.
    EXPECT_CALL(*setter, init());   // Check that the Init Setter is called.
    fieldSubscriber.init();

    EXPECT_CALL(*notifier, deinit()); // Check that the Init Notifier is called.
    EXPECT_CALL(*getter, deinit());   // Check that the Init Getter is called.
    EXPECT_CALL(*setter, deinit());   // Check that the Init Setter is called.
    fieldSubscriber.deinit();
}

} // namespace testing
} // namespace binding
} // namespace com
