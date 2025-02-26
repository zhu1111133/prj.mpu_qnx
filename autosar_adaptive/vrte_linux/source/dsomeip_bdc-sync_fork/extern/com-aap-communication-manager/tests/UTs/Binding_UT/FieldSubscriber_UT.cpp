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

/**
 * @brief Field subscriber specialization for testing.
 *
 * Defines implementations for the pure virtual methods of the class under test.
 */
class MyFieldSubscriber : public com::binding::FieldSubscriber<SampleType>
{
    using BaseClass = com::binding::FieldSubscriber<SampleType>;

public:
    using BaseClass::BaseClass;

    void init() override
    {
    }
    void deinit() override
    {
    }
};

/// @defgroup FieldSubscriber_UT_tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FieldSubscriber_UT
///     :id: TS_UT_FieldSubscriber
///     :status: accepted
///     :tests: SWS_CM_EXT_00100, SWS_CM_EXT_00109
///
///         **Test Design**
///
///            Unit tests for FieldSubscriber.
///
///         .. doxygengroup:: FieldSubscriber_UT_Test_Cases
///             :project: VRTE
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
    using FieldSubscriber     = MyFieldSubscriber;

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
/// **Test Steps:**
///
///     1. Check the types of notifier, getter & setter.
///
///         **Expected Result:**
///         Notifier, getter & setter type correspond to IProxyEvent & IProxyMethod.
///
///     2. Call all functions of FieldSubscriber.
///
///         **Expected Result:**
///         All function calls are redirected to the corresponding instances
///         of Notifier, Getter or Setter.
/// @endverbatim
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

/** \test Check if FieldSubscriber behaves correctly when nullptr is passed as notifier initializer*/
TEST_F(FieldSubscriber_UT, InvalidNotifier)
{
    // Prepare the UniquePtr objects for FieldSubscriber and move them in
    UniquePtr<Mock_Getter> tmpGetter{new Mock_Getter()};
    UniquePtr<Mock_Setter> tmpSetter{new Mock_Setter()};

    FieldSubscriber fieldSubscriber{nullptr, std::move(tmpGetter), std::move(tmpSetter)};

    // Null Notifier, returning a not subscriped state
    {
        auto checkResult = fieldSubscriber.GetSubscriptionState();
        EXPECT_EQ(checkResult, SubscriptionState::kNotSubscribed);
    }

    // Null Notifier, Unable to subscribe, returning unavailable service
    {
        auto checkResult = fieldSubscriber.Subscribe(0U);
        EXPECT_FALSE(checkResult.HasValue());
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kServiceNotAvailable);
    }

    // Null Notifier, setting SS change handler should return ServiceNotAvailable
    {
        auto checkResult = fieldSubscriber.SetSubscriptionStateChangeHandler(ara::com::SubscriptionStateChangeHandler());
        EXPECT_FALSE(checkResult.HasValue());
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kServiceNotAvailable);
    }

    // Null Notifier, setting SS receive handler should return ServiceNotAvailable
    {
        auto checkResult = fieldSubscriber.SetReceiveHandler(ara::com::EventReceiveHandler());
        EXPECT_FALSE(checkResult.HasValue());
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kServiceNotAvailable);
    }

    // Null Notifier, attempting to unset SS receive handler should return UnsetFailure
    {
        auto checkResult = fieldSubscriber.UnsetReceiveHandler();
        EXPECT_FALSE(checkResult.HasValue());
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kUnsetFailure);
    }

    // Null Notifier, fetching sample count should return 0
    {
        auto checkResult = fieldSubscriber.GetFreeSampleCount();
        EXPECT_EQ(checkResult, 0U);
    }

    // Null Notifier, SM State should be disabled
    {
        auto checkResult = fieldSubscriber.GetE2EStateMachineState();
        EXPECT_EQ(checkResult, ara::com::e2e::SMState::kStateMDisabled);
    }

    // Null Notifier, Unsubscribe should not do anything
    {
        fieldSubscriber.Unsubscribe();
    }

    // Null Notifier, UnsetSubscriptionStateChangeHandler should not do anything
    {
        fieldSubscriber.UnsetSubscriptionStateChangeHandler();
    }
}

/** \test Check if FieldSubscriber behaves correctly when nullptr is passed as field Setter initializer*/
TEST_F(FieldSubscriber_UT, InvalidSetter)
{
    // Prepare the UniquePtr objects for FieldSubscriber and move them in
    UniquePtr<Mock_Notifier> tmpNotifier{new Mock_Notifier()};
    UniquePtr<Mock_Getter> tmpGetter{new Mock_Getter()};

    FieldSubscriber fieldSubscriber{std::move(tmpNotifier), std::move(tmpGetter), nullptr};

    auto checkResult = fieldSubscriber.Set(42);
    EXPECT_EQ(checkResult.GetResult().Error(), ara::com::ComErrc::kServiceNotAvailable);
}

/** \test Check if FieldSubscriber behaves correctly when nullptr is passed as field Getter initializer*/
TEST_F(FieldSubscriber_UT, InvalidGetter)
{
    // Prepare the UniquePtr objects for FieldSubscriber and move them in
    UniquePtr<Mock_Notifier> tmpNotifier{new Mock_Notifier()};
    UniquePtr<Mock_Setter> tmpSetter{new Mock_Setter()};

    FieldSubscriber fieldSubscriber{std::move(tmpNotifier), nullptr, std::move(tmpSetter)};

    auto checkResult = fieldSubscriber.Get();
    EXPECT_EQ(checkResult.GetResult().Error(), ara::com::ComErrc::kServiceNotAvailable);
}

} // namespace testing
} // namespace binding
} // namespace com
