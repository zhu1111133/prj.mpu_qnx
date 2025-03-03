//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//===============================================================================================

#include "mocks/ara/com/Mock_ISkeletonEvent.hpp"
#include "mocks/ara/com/Mock_ISkeletonMethod.hpp"

#include <vector>

#define private public
#define protected public
#include "binding/FieldPublisher.hpp"
#undef private
#undef protected
#include "gtest/gtest.h"
#include <ara/core/initialization.h>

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

/// @defgroup FieldPublisher_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FieldPublisher_UT
///     :id: TS_FieldPublisher_UT
///     :status: accepted
///     :tests: SWS_CM_EXT_00119_1, SWS_CM_EXT_00128_1, SWS_CM_EXT_00129_1, SWS_CM_EXT_10415_1, SWS_CM_EXT_10363
///     :tags: test_req_based, test_boundary, test_equi_class
///
///     **Test Scope**
///
///         This unit test case is to verify the functionalities of FieldPublisher.
///
///     **Test Design**
///
///         Check the various member functions of FieldPublisher.
///
///     .. doxygengroup:: FieldPublisher_UT_Test_Cases
///         :project: VRTE
/// @endverbatim

class FieldPublisher_UT : public ::testing::Test
{
public:
    using SampleType         = uint32_t;
    using FieldType          = SampleType;
    using Mock_Notifier      = Mock_ISkeletonEvent<SampleType>;
    using SampleAllocateePtr = Mock_Notifier::SampleAllocateePtr;
    using Mock_Getter        = Mock_ISkeletonMethod<SampleType>;
    // TODO: Make setter input 'const FieldType&'
    using Mock_Setter = Mock_ISkeletonMethod<SampleType, SampleType>;
    using ComErrc     = ara::com::ComErrc;

    using FieldPublisher = com::binding::FieldPublisher<SampleType>;

    void SetUp() override
    {
        UniquePtr<Mock_Notifier> tmpNotifier{new Mock_Notifier()};
        UniquePtr<Mock_Getter> tmpGetter{new Mock_Getter()};
        UniquePtr<Mock_Setter> tmpSetter{new Mock_Setter()};

        fieldPublisher.reset(new FieldPublisher{std::move(tmpNotifier), std::move(tmpGetter), std::move(tmpSetter)});
    }

    /** \brief Retrieve the mock notifier inside the field publisher */
    Mock_Notifier* getNotifier()
    {
        return static_cast<Mock_Notifier*>(fieldPublisher->notifier_.get());
    }

    /** \brief Retrieve the mock getter inside the field publisher */
    Mock_Getter* getGetter()
    {
        return static_cast<Mock_Getter*>(fieldPublisher->getter_.get());
    }

    /** \brief Retrieve the mock setter inside the field publisher */
    Mock_Setter* getSetter()
    {
        return static_cast<Mock_Setter*>(fieldPublisher->setter_.get());
    }

    std::unique_ptr<FieldPublisher> fieldPublisher;
};

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the Update() method returns an error if Send() fails**
///
/// **Test Steps**
///  1. Expect that notifier's Send is called and returns an error.
///  2. Call Update with a new value.
///  3. Check that the return is a NetworkBindingFailure error which is translated to kCommunicationStackError.
///
/// **Expected Result**
///  The Update() returns the expected error code.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10363]}
TEST_F(FieldPublisher_UT, updateWithSendError)
{
    ara::core::Result<void> result{};

    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>()))
        .WillOnce(
            Return(ara::core::Result<void>::FromError(MakeErrorCode(ara::com::ComErrc::kCommunicationStackError))));
    EXPECT_CALL(*getGetter(), Offer()).Times(0); // Check that the Getter is not called.
    EXPECT_CALL(*getSetter(), Offer()).Times(0); // Check that the Setter is not called.

    result = fieldPublisher->Update(1);
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ComErrc::kCommunicationStackError);

 }

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the behavior of Offer and StopOffer when the Field Publisher's notifier, getter and setter are
/// nullptr**
///
/// **Test Steps**
///  1. Check the behavior of StopOffer() when notifier, getter and setter are nullptr.
///  2. Check the behavior of Offer() when notifier, getter and setter are nullptr.
///
/// **Expected Result**
///  Notifier, getter and setter are nullptr and processing ends without aborting.
///
/// @endverbatim
TEST_F(FieldPublisher_UT, OfferAndStopOfferFieldNullptr)
{
    ara::core::Result<void> result{};

    fieldPublisher.reset(new FieldPublisher{nullptr, nullptr, nullptr});

    EXPECT_EQ(nullptr, fieldPublisher->notifier_);
    EXPECT_EQ(nullptr, fieldPublisher->getter_);
    EXPECT_EQ(nullptr, fieldPublisher->setter_);

    result = fieldPublisher->Offer();
    EXPECT_TRUE(result.HasValue());

    fieldPublisher->StopOffer();
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Offer fails when checkFieldReady fails**
///
/// **Test Steps**
///  1. Do not set handlers.
///  2. Execute field Update and Offer.
///     checkFieldReady fail(kSetHandlerNotSet) because no handler is set for the field setter.
///
/// **Expected Result**
///  notifier(Offer), getter(Offer) and setter(Offer) are not called.
///  Offer returns the result of checkFieldReady, so the result will contain an error(kSetHandlerNotSet) and a
///  value(nothing).
///
/// @endverbatim
TEST_F(FieldPublisher_UT, OfferCheckFieldReadyFail)
{
    ara::core::Result<void> result{};

    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>()));
    EXPECT_CALL(*getNotifier(), Offer()).Times(0); // Check that the Notifier is not called.
    EXPECT_CALL(*getGetter(), Offer()).Times(0);   // Check that the Getter is not called.
    EXPECT_CALL(*getSetter(), Offer()).Times(0);   // Check that the Setter is not called.

    fieldPublisher->Update(1);
    result = fieldPublisher->Offer(); // Offer (checkFieldReady() result=false)
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ComErrc::kSetHandlerNotSet);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Offer fails when notifier(Offer) fails**
///
/// **Test Steps**
///  1. notifier(Offer) sets the result to error and do an update of the field and an Offer.
///
/// **Expected Result**
///  getter(Offer) and setter(Offer) are not called.
///  Offer returns the result of ``notifier_``->Offer(), so the result contains an error(kCommunicationStackError) and a
///  value(nothing).
///
/// @endverbatim
TEST_F(FieldPublisher_UT, OfferNotifierFail)
{
    ara::core::Result<void> result{};
    std::function<ara::core::Future<FieldType>()> getHandler = []() { return ara::core::Future<FieldType>{}; };
    std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler = [](const FieldType&) {
        return ara::core::Future<FieldType>{};
    };

    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>()));
    EXPECT_CALL(*getGetter(), RegisterProcessingFunction());
    EXPECT_CALL(*getSetter(), RegisterProcessingFunction());
    fieldPublisher->RegisterGetHandler(getHandler);
    fieldPublisher->RegisterSetHandler(setHandler);

    EXPECT_CALL(*getNotifier(), Offer())
        .WillOnce(
            Return(ara::core::Result<void>::FromError(MakeErrorCode(ara::com::ComErrc::kCommunicationStackError))));
    EXPECT_CALL(*getGetter(), Offer()).Times(0); // Check that the Getter is not called.
    EXPECT_CALL(*getSetter(), Offer()).Times(0); // Check that the Setter is not called.

    fieldPublisher->Update(1);
    result = fieldPublisher->Offer(); // Offer (notifier_->Offer() result=false)
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ComErrc::kCommunicationStackError);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Offer fails when getter(Offer) fails**
///
/// **Test Steps**
///  1. getter(Offer) sets the result to error and do an update of the field and an Offer.
///
/// **Expected Result**
///  setter(Offer) are not called.
///  Offer returns the result of ``getter_``->Offer(), so the result contains an error(kCommunicationStackError) and a
///  value(nothing).
///
/// @endverbatim
TEST_F(FieldPublisher_UT, OfferGetterFail)
{
    ara::core::Result<void> result{};
    std::function<ara::core::Future<FieldType>()> getHandler = []() { return ara::core::Future<FieldType>{}; };
    std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler = [](const FieldType&) {
        return ara::core::Future<FieldType>{};
    };

    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>()));
    EXPECT_CALL(*getGetter(), RegisterProcessingFunction());
    EXPECT_CALL(*getSetter(), RegisterProcessingFunction());

    fieldPublisher->RegisterGetHandler(getHandler);
    fieldPublisher->RegisterSetHandler(setHandler);

    EXPECT_CALL(*getNotifier(), Offer());
    EXPECT_CALL(*getGetter(), Offer())
        .WillOnce(
            Return(ara::core::Result<void>::FromError(MakeErrorCode(ara::com::ComErrc::kCommunicationStackError))));
    EXPECT_CALL(*getSetter(), Offer()).Times(0); // Check that the Setter is not called.

    fieldPublisher->Update(1);
    result = fieldPublisher->Offer(); // Offer (getter_->Offer() result=false)
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ComErrc::kCommunicationStackError);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Offer fails when setter(Offer) fails**
///
/// **Test Steps**
///  1. setter(Offer) sets the result to error and do an update of the field and an Offer.
///
/// **Expected Result**
///  Offer returns the result of ``setter_``->Offer(), so the result contains an error(kCommunicationStackError) and a
///  value(nothing).
///
/// @endverbatim
TEST_F(FieldPublisher_UT, OfferSetterFail)
{
    ara::core::Result<void> result{};
    std::function<ara::core::Future<FieldType>()> getHandler = []() { return ara::core::Future<FieldType>{}; };
    std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler = [](const FieldType&) {
        return ara::core::Future<FieldType>{};
    };

    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>()));
    EXPECT_CALL(*getGetter(), RegisterProcessingFunction());
    EXPECT_CALL(*getSetter(), RegisterProcessingFunction());
    fieldPublisher->RegisterGetHandler(getHandler);
    fieldPublisher->RegisterSetHandler(setHandler);

    EXPECT_CALL(*getNotifier(), Offer());
    EXPECT_CALL(*getGetter(), Offer());
    EXPECT_CALL(*getSetter(), Offer())
        .WillOnce(
            Return(ara::core::Result<void>::FromError(MakeErrorCode(ara::com::ComErrc::kCommunicationStackError))));

    fieldPublisher->Update(1);
    result = fieldPublisher->Offer(); // Offer (setter_->Offer() result=false)
    EXPECT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ComErrc::kCommunicationStackError);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Function redirection of the Field Publisher to the notifier, getter & setter**
///
/// **Test Steps**
///  1. Create getters and setters.
///  2. Offer and StopOffer the field.
///  3. Check that all field options are offered or stopped.
///
/// **Expected Result**
///  Getter, setter and notifier are successfully offered and stopOffered afterwards.
///
/// @endverbatim
TEST_F(FieldPublisher_UT, FunctionRedirection)
{
    std::function<ara::core::Future<FieldType>()> getHandler = []() { return ara::core::Future<FieldType>{}; };
    std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler = [](const FieldType&) {
        return ara::core::Future<FieldType>{};
    };

    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>())).WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*getGetter(), RegisterProcessingFunction());
    fieldPublisher->RegisterGetHandler(getHandler);

    EXPECT_CALL(*getSetter(), RegisterProcessingFunction());
    fieldPublisher->RegisterSetHandler(setHandler);

    // We do not expect a send call, because field was not offered on Update().
    fieldPublisher->Update(42);

    EXPECT_CALL(*getNotifier(), Offer());
    EXPECT_CALL(*getGetter(), Offer());
    EXPECT_CALL(*getSetter(), Offer());
    (void)fieldPublisher->Offer();

    EXPECT_CALL(*getNotifier(), StopOffer());
    EXPECT_CALL(*getGetter(), StopOffer());
    EXPECT_CALL(*getSetter(), StopOffer());
    fieldPublisher->StopOffer();
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check whether the default attributes are set correctly**
///
/// **Test Steps**
///  1. Check FieldPublisher members to be initialized correctly.
///
/// **Expected Result**
///  All tested members are initialized with boolean false.
///
/// @endverbatim
TEST_F(FieldPublisher_UT, DefaultAttributes)
{
    ASSERT_FALSE(fieldPublisher->hasDefaultGetter_);
    ASSERT_FALSE(fieldPublisher->fieldValueValid_);
    ASSERT_FALSE(fieldPublisher->setHandlerValid_);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set and call the default getter**
///
/// **Test Steps**
///  1. Set the default getter and call it with a value.
///
/// **Expected Result**
///  The value returned by default getter is equal to ``value_``.
///
/// @endverbatim
TEST_F(FieldPublisher_UT, CallDefaultGetHandler_OK)
{
    EXPECT_CALL(*getGetter(), RegisterProcessingFunction());
    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>())).WillOnce(Return(ara::core::Result<void>::FromValue()));

    fieldPublisher->setDefaultGetter();
    ASSERT_FALSE(fieldPublisher->fieldValueValid_);
    ASSERT_TRUE(fieldPublisher->hasDefaultGetter_);

    fieldPublisher->Update(42);
    ASSERT_TRUE(fieldPublisher->fieldValueValid_);
    ASSERT_EQ(fieldPublisher->value_, 42U);

    auto& internalGetHandler = getGetter()->function;
    auto future              = internalGetHandler();
    ASSERT_TRUE(future.valid());
    auto result = future.GetResult();
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(result.Value(), 42U);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set a custom getter**
///
/// **Test Steps**
///  1. Set a custom getHandler.
///  2. Change ``value_`` before and after the getter registration.
///
/// **Expected Result**
///  1. The ``hasDefaultGetter_`` is false after custom getter registration.
///  2. The ``value_`` does not change unexpected.
///
/// @endverbatim
TEST_F(FieldPublisher_UT, CallCustomGetHandler_OK)
{
    std::function<ara::core::Future<FieldType>()> getHandler = []() { return ara::core::Future<FieldType>{}; };

    EXPECT_CALL(*getGetter(), RegisterProcessingFunction());
    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>()))
        .WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    // Change the field value and make sure the internal value doesn't get updated
    auto oldFieldValue     = fieldPublisher->value_;
    fieldPublisher->value_ = oldFieldValue + 1U;
    fieldPublisher->Update(oldFieldValue);
    ASSERT_TRUE(fieldPublisher->fieldValueValid_);
    ASSERT_NE(fieldPublisher->value_, oldFieldValue);

    fieldPublisher->RegisterGetHandler(getHandler);
    ASSERT_FALSE(fieldPublisher->hasDefaultGetter_);

    fieldPublisher->Update(oldFieldValue);
    ASSERT_TRUE(fieldPublisher->fieldValueValid_);
    ASSERT_NE(fieldPublisher->value_, oldFieldValue);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set and call a custom setter with a default getter**
///
/// **Test Steps**
///  1. Set default getter.
///  2. Set a custom setter which returns the value parameter as future.
///  3. Check that the ``value_`` can be set.
///
/// **Expected Result**
///  1. The custom setter is called and returns a valid promise.
///  2. The FieldPublisher ``value_`` is updated with the value passed to the setter.
///
/// @endverbatim
TEST_F(FieldPublisher_UT, CallCustomSetHandlerWithDefaultGetHandler_OK)
{
    EXPECT_CALL(*getGetter(), RegisterProcessingFunction());
    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>())).WillOnce(Return(ara::core::Result<void>::FromValue()));

    fieldPublisher->setDefaultGetter();
    ASSERT_FALSE(fieldPublisher->fieldValueValid_);
    ASSERT_TRUE(fieldPublisher->hasDefaultGetter_);

    // Create a dumb setHandler, which justs forwards the value
    std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler = [](const FieldType& value) {
        ara::core::Promise<FieldType> promise;
        promise.set_value(value);
        return promise.get_future();
    };

    EXPECT_CALL(*getSetter(), RegisterProcessingFunction());

    fieldPublisher->RegisterSetHandler(setHandler);
    ASSERT_TRUE(fieldPublisher->setHandlerValid_);

    auto oldFieldValue       = fieldPublisher->value_;
    auto newFieldValue       = oldFieldValue + 1U;
    auto& internalSetHandler = getSetter()->function;
    auto future              = internalSetHandler(newFieldValue);
    ASSERT_TRUE(fieldPublisher->fieldValueValid_);
    ASSERT_EQ(fieldPublisher->value_, newFieldValue);
    ASSERT_TRUE(future.valid());
    auto result = future.GetResult();
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(result.Value(), newFieldValue);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set and call a custom setter with a default getter**
///
/// **Test Steps**
///  1. Set default getter.
///  2. Set a custom setter which returns the value parameter as future.
///  3. Check that the ``value_`` can be set.
///
/// **Expected Result**
///  1. The custom setter is called and returns a valid promise.
///  2. The FieldPublisher ``value_`` is updated with the value passed to the setter.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10415_1]}
TEST_F(FieldPublisher_UT, CallCustomSetHandlerWithDefaultGetHandlerAndNotifier_OK)
{
    EXPECT_CALL(*getGetter(), RegisterProcessingFunction());

    fieldPublisher->setDefaultGetter();
    ASSERT_FALSE(fieldPublisher->fieldValueValid_);
    ASSERT_TRUE(fieldPublisher->hasDefaultGetter_);

    // Create a dumb setHandler, which justs forwards the value
    std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler = [](const FieldType& value) {
        ara::core::Promise<FieldType> promise;
        promise.set_value(value);
        return promise.get_future();
    };

    EXPECT_CALL(*getSetter(), RegisterProcessingFunction());
    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>())).WillOnce(Return(ara::core::Result<void>::FromValue()));

    fieldPublisher->RegisterSetHandler(setHandler);
    ASSERT_TRUE(fieldPublisher->setHandlerValid_);

    auto oldFieldValue       = fieldPublisher->value_;
    auto newFieldValue       = oldFieldValue + 1U;
    auto& internalSetHandler = getSetter()->function;
    auto future              = internalSetHandler(newFieldValue);
    ASSERT_EQ(fieldPublisher->value_, newFieldValue);
    auto result = future.GetResult();
    ASSERT_EQ(result.Value(), newFieldValue);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set and call a custom setter, which returns an error**
///
/// **Test Steps**
///  1. Set default getter.
///  2. Set a custom setter which returns an error as future.
///  3. Check that the ``value_`` is not set.
///
/// **Expected Result**
///  1. The setter is called and returns an error.
///  2. The FieldPublisher ``value_`` is not updated with the value passed to the setter.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10415_1]}
TEST_F(FieldPublisher_UT, CallCustomSetHandler_OK_ErrorInFuture)
{
    // Create a setHandler, which returns an error
    std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler = [](const FieldType& value) {
        static_cast<void>(value);
        ara::core::Promise<FieldType> promise;
        promise.SetError(ComErrc::kFieldValueIsNotValid);
        return promise.get_future();
    };

    EXPECT_CALL(*getSetter(), RegisterProcessingFunction());
    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>())).Times(0);

    fieldPublisher->RegisterSetHandler(setHandler);
    ASSERT_TRUE(fieldPublisher->setHandlerValid_);

    auto oldFieldValue       = fieldPublisher->value_;
    auto newFieldValue       = oldFieldValue + 1U;
    auto& internalSetHandler = getSetter()->function;
    auto future              = internalSetHandler(newFieldValue);
    ASSERT_FALSE(fieldPublisher->fieldValueValid_);
    ASSERT_EQ(fieldPublisher->value_, oldFieldValue);
    ASSERT_TRUE(future.valid());
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error(), ComErrc::kFieldValueIsNotValid);
}

// clang-format off
/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if checkFieldReady returns correctly the field state**
///
/// **Test Steps**
///  1. Call checkFieldReady with different combinations.
///
/// === ============= =========== =========== ===================== ==================== ==================== ==========================
///  #  ``notifier_`` ``setter_`` ``getter_`` ``hasDefaultGetter_`` ``setHandlerValid_`` ``fieldValueValid_``      expected Result
/// === ============= =========== =========== ===================== ==================== ==================== ==========================
///  1         X            0           0                0                    0                       0            kFieldValueIsNotValid
///  2         X            0           0                0                    0                       X            VALID
///  3         X            X           0                0                    0                       0            kFieldValueIsNotValid
///  4         X            X           0                0                    0                       X            kSetHandlerNotSet
///  5         X            X           0                0                    X                       0            kFieldValueIsNotValid
///  6         X            X           0                0                    X                       X            VALID
///  7         X            0           X                X                    0                       0            kFieldValueIsNotValid
///  8         X            0           X                X                    0                       X            VALID
///  9         X            0           X                0                    0                       0            kFieldValueIsNotValid
/// 10         X            0           X                0                    0                       X            VALID
/// 11         X            X           X                X                    0                       0            kFieldValueIsNotValid
/// 12         X            X           X                X                    0                       X            kSetHandlerNotSet
/// 13         X            X           X                X                    X                       0            kFieldValueIsNotValid
/// 14         X            X           X                X                    X                       X            VALID
/// 15         X            X           X                0                    0                       0            kFieldValueIsNotValid
/// 16         X            X           X                0                    0                       X            kSetHandlerNotSet
/// 17         X            X           X                0                    X                       0            kFieldValueIsNotValid
/// 18         X            X           X                0                    X                       X            VALID
/// 19         0            X           0                0                    0                       0            kSetHandlerNotSet
/// 20         0            X           0                0                    0                       X            kSetHandlerNotSet
/// 21         0            X           0                0                    X                       0            VALID
/// 22         0            X           0                0                    X                       X            VALID
/// 23         0            X           X                X                    0                       0            kFieldValueIsNotValid
/// 24         0            X           X                X                    0                       X            kSetHandlerNotSet
/// 25         0            X           X                X                    X                       0            kFieldValueIsNotValid
/// 26         0            X           X                X                    X                       X            VALID
/// 27         0            X           X                0                    0                       0            kSetHandlerNotSet
/// 28         0            X           X                0                    0                       X            kSetHandlerNotSet
/// 29         0            X           X                0                    X                       0            VALID
/// 30         0            X           X                0                    X                       X            VALID
/// 31         0            0           X                X                    0                       0            kFieldValueIsNotValid
/// 32         0            0           X                X                    0                       X            VALID
/// 33         0            0           X                0                    0                       0            VALID
/// 34         0            0           X                0                    0                       X            VALID
/// === ============= =========== =========== ===================== ==================== ==================== ==========================
///
/// **Expected Result**
///  checkFieldReady return either `ComErrc`s or an empty valid result.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00128_1, SWS_CM_EXT_00129_1]}
// clang-format on
TEST_F(FieldPublisher_UT, checkFieldReady_checkReturns)
{
    struct TestCondition
    {
        TestCondition(bool _notifier,
                      bool _setter,
                      bool _getter,
                      bool _hasDefaultGetter,
                      bool _setHandlerValid,
                      bool _fieldValueValid,
                      ComErrc _expectedResult)
            : notifier(_notifier),
              setter(_setter),
              getter(_getter),
              hasDefaultGetter(_hasDefaultGetter),
              setHandlerValid(_setHandlerValid),
              fieldValueValid(_fieldValueValid),
              expectedResult(_expectedResult){};

        bool notifier;
        bool setter;
        bool getter;
        bool hasDefaultGetter;
        bool setHandlerValid;
        bool fieldValueValid;
        ComErrc expectedResult;
    };

    std::vector<TestCondition> testConditions
        = {TestCondition(true, false, false, false, false, false, ComErrc::kFieldValueIsNotValid),
           TestCondition(true, false, false, false, false, true, ComErrc::kOk),
           TestCondition(true, true, false, false, false, false, ComErrc::kFieldValueIsNotValid),
           TestCondition(true, true, false, false, false, true, ComErrc::kSetHandlerNotSet),
           TestCondition(true, true, false, false, true, false, ComErrc::kFieldValueIsNotValid),
           TestCondition(true, true, false, false, true, true, ComErrc::kOk),
           TestCondition(true, false, true, true, false, false, ComErrc::kFieldValueIsNotValid),
           TestCondition(true, false, true, true, false, true, ComErrc::kOk),
           TestCondition(true, false, true, false, false, false, ComErrc::kFieldValueIsNotValid),
           TestCondition(true, false, true, false, false, true, ComErrc::kOk),
           TestCondition(true, true, true, true, false, false, ComErrc::kFieldValueIsNotValid),
           TestCondition(true, true, true, true, false, true, ComErrc::kSetHandlerNotSet),
           TestCondition(true, true, true, true, true, false, ComErrc::kFieldValueIsNotValid),
           TestCondition(true, true, true, true, true, true, ComErrc::kOk),
           TestCondition(true, true, true, false, false, false, ComErrc::kFieldValueIsNotValid),
           TestCondition(true, true, true, false, false, true, ComErrc::kSetHandlerNotSet),
           TestCondition(true, true, true, false, true, false, ComErrc::kFieldValueIsNotValid),
           TestCondition(true, true, true, false, true, true, ComErrc::kOk),
           TestCondition(false, true, false, false, false, false, ComErrc::kSetHandlerNotSet),
           TestCondition(false, true, false, false, false, true, ComErrc::kSetHandlerNotSet),
           TestCondition(false, true, false, false, true, false, ComErrc::kOk),
           TestCondition(false, true, false, false, true, true, ComErrc::kOk),
           TestCondition(false, true, true, true, false, false, ComErrc::kFieldValueIsNotValid),
           TestCondition(false, true, true, true, false, true, ComErrc::kSetHandlerNotSet),
           TestCondition(false, true, true, true, true, false, ComErrc::kFieldValueIsNotValid),
           TestCondition(false, true, true, true, true, true, ComErrc::kOk),
           TestCondition(false, true, true, false, false, false, ComErrc::kSetHandlerNotSet),
           TestCondition(false, true, true, false, false, true, ComErrc::kSetHandlerNotSet),
           TestCondition(false, true, true, false, true, false, ComErrc::kOk),
           TestCondition(false, true, true, false, true, true, ComErrc::kOk),
           TestCondition(false, false, true, true, false, false, ComErrc::kFieldValueIsNotValid),
           TestCondition(false, false, true, true, false, true, ComErrc::kOk),
           TestCondition(false, false, true, false, false, false, ComErrc::kOk),
           TestCondition(false, false, true, false, false, true, ComErrc::kOk)};

    for (TestCondition condition : testConditions)
    {
        if (condition.notifier)
        {
            std::unique_ptr<Mock_Notifier> notifier = std::make_unique<Mock_Notifier>();
            fieldPublisher->notifier_               = std::move(notifier);
        }
        else
        {
            fieldPublisher->notifier_.reset(nullptr);
        }

        if (condition.setter)
        {
            std::unique_ptr<Mock_Setter> setter = std::make_unique<Mock_Setter>();
            fieldPublisher->setter_             = std::move(setter);
        }
        else
        {
            fieldPublisher->setter_.reset(nullptr);
        }

        if (condition.getter)
        {
            std::unique_ptr<Mock_Getter> getter = std::make_unique<Mock_Getter>();
            fieldPublisher->getter_             = std::move(getter);
        }
        else
        {
            fieldPublisher->getter_.reset(nullptr);
        }

        fieldPublisher->hasDefaultGetter_ = condition.hasDefaultGetter;
        fieldPublisher->setHandlerValid_  = condition.setHandlerValid;
        fieldPublisher->fieldValueValid_  = condition.fieldValueValid;

        auto checkResult = fieldPublisher->checkFieldReady();

        if (condition.expectedResult == ComErrc::kOk)
        {
            EXPECT_TRUE(checkResult.HasValue());
        }
        else if (condition.expectedResult == ComErrc::kFieldValueIsNotValid)
        {
            EXPECT_FALSE(checkResult.HasValue());
            EXPECT_EQ(checkResult.Error(), ComErrc::kFieldValueIsNotValid);
        }
        else if (condition.expectedResult == ComErrc::kSetHandlerNotSet)
        {
            EXPECT_FALSE(checkResult.HasValue());
            EXPECT_EQ(checkResult.Error(), ComErrc::kSetHandlerNotSet);
        }
        else
        {
            FAIL();
        }
    }
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call the internal setter with erroneous update call**
///
/// **Test Steps**
///  1. Set a custom setter which return a valid future.
///  2. Set the default GetHandler.
///  3. Set the notifier's Send function to return a ComErrc.
///  4. Call the setter with a new value.
///
/// **Expected Result**
///  1. The FieldPublisher ``value_`` is not changed.
///  2. The setter futures carries the error of the update call in the setter.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00119_1]}
TEST_F(FieldPublisher_UT, CallInternalSetHandlerWithErroneousUpdate)
{
    ASSERT_FALSE(fieldPublisher->fieldValueValid_);
    EXPECT_CALL(*getGetter(), RegisterProcessingFunction());
    fieldPublisher->setDefaultGetter();

    std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler = [](const FieldType& value) {
        ara::core::Promise<FieldType> promise;
        promise.set_value(value);
        return promise.get_future();
    };

    EXPECT_CALL(*getSetter(), RegisterProcessingFunction());

    fieldPublisher->RegisterSetHandler(setHandler);
    ASSERT_TRUE(fieldPublisher->setHandlerValid_);

    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>()))
        .WillOnce(
            Return(ara::core::Result<void>::FromError(MakeErrorCode(ara::com::ComErrc::kCommunicationStackError))));

    fieldPublisher->value_ = 0;

    auto& internalSetHandler = getSetter()->function;
    auto future              = internalSetHandler(1);
    auto result              = future.GetResult();
    // TODO: how to return that not the future but the Update broke?
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
    EXPECT_EQ(fieldPublisher->value_, 0);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the FieldPublisher´s internal ``value_`` is not updated without notifier and default getter**
///
/// **Test Steps**
///  1. Create instance of FieldPublisher with nullptr as notifier and getter initializer.
///  2. Initialize ``value_`` with a value.
///  3. Call Update() with a different value.
///
/// **Expected Result**
///  The FieldPublisher ``value_`` is not changed.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00119_1]}
TEST_F(FieldPublisher_UT, noDefaultGetter_noNotifierOk)
{
    unsigned int testValue = 21;

    UniquePtr<Mock_Getter> getter{new Mock_Getter()};
    fieldPublisher.reset(new FieldPublisher{nullptr, nullptr, nullptr});
    fieldPublisher->value_ = 0;

    auto result = fieldPublisher->Update(testValue);
    EXPECT_TRUE(result.HasValue());
    EXPECT_NE(fieldPublisher->value_, testValue);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the FieldPublisher´s internal ``value_`` is updated after a successful notification**
///
/// **Test Steps**
///  1. Expect that notifier's Send is called and returns a valid result.
///  2. Call Update with a new value.
///  3. Check that the ``value_`` is updated.
///
/// **Expected Result**
///  The FieldPublisher ``value_`` is equal to the new value.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00119_1]}
TEST_F(FieldPublisher_UT, updateWithNotificationOk)
{
    unsigned int testValue = 1;

    fieldPublisher->value_            = 0;
    fieldPublisher->hasDefaultGetter_ = true;

    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>())).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto result = fieldPublisher->Update(testValue);
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(fieldPublisher->value_, testValue);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the FieldPublisher´s internal ``value_`` is not updated after a not successful notification**
///
/// **Test Steps**
///  1. Expect that notifier's Send is called and returns an error result.
///  2. Call Update with a new value.
///  3. Check that the ``value_`` is not updated.
///
/// **Expected Result**
///  The FieldPublisher ``value_`` is not changed.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00119_1]}
TEST_F(FieldPublisher_UT, updateWithNotificationErrorResult)
{
    unsigned int testValue = 1;

    fieldPublisher->value_            = 0;
    fieldPublisher->hasDefaultGetter_ = true;

    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>()))
        .WillOnce(
            Return(ara::core::Result<void>::FromError(MakeErrorCode(ara::com::ComErrc::kCommunicationStackError))));

    auto result = fieldPublisher->Update(testValue);
    EXPECT_TRUE(result.CheckError(ara::com::ComErrc::kCommunicationStackError));
    EXPECT_NE(fieldPublisher->value_, testValue);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the FieldPublisher´s internal ``value_`` is updated after a not successful notification
/// because of kBusy**
///
/// **Test Steps**
///  1. Expect that notifier's Send is called and returns an error result.
///  2. Call Update with a new value.
///  3. Check that the ``value_`` is updated.
///
/// **Expected Result**
///  The FieldPublisher ``value_`` is changed.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00119_1]}
TEST_F(FieldPublisher_UT, updateWithNotificationErrorBusy)
{
    unsigned int testValue = 1;

    fieldPublisher->value_            = 0;
    fieldPublisher->hasDefaultGetter_ = true;

    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>()))
        .WillOnce(Return(ara::core::Result<void>::FromError(
            MakeErrorCode(ara::com::ComErrc::kCommunicationStackError,
                          static_cast<ara::com::ComErrorDomain::SupportDataType>(pipc::ReturnCode::kBusy)))));

    auto result = fieldPublisher->Update(testValue);
    EXPECT_TRUE(result.CheckError(ara::com::ComErrc::kCommunicationStackError));
    EXPECT_EQ(fieldPublisher->value_, testValue);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that ``kServiceNotOffered`` is returned when not offering, but ``value_`` is updated.**
///
/// **Test Steps**
///  1. Mock notifier's Send is called and return ``kServiceNotOffered``.
///  2. Call ``Update`` with new value
///
/// **Expected Result**
///  1. Expect that FieldPublisher ``value_`` is changed.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00119_1]}
TEST_F(FieldPublisher_UT, updateWithNotificationServiceNotOffered)
{
    const unsigned int oldValue = 1;
    const unsigned int newValue = 2;

    fieldPublisher->value_            = oldValue;
    fieldPublisher->hasDefaultGetter_ = true;

    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>()))
        .WillOnce(Return(ara::core::Result<void>::FromError(MakeErrorCode(ara::com::ComErrc::kServiceNotOffered))));

    auto result = fieldPublisher->Update(newValue);
    EXPECT_TRUE(result.CheckError(ara::com::ComErrc::kServiceNotOffered));
    EXPECT_EQ(fieldPublisher->value_, newValue);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: If notifier is a nullptr and default getter is True, check if the field internal value is updated after
/// executing FieldPublisher´s update**
///
/// **Test Steps**
///  1. Set the internal value of the field to 0.
///  2. Set the default getter to True.
///  3. Set the notifier to nullptr.
///  4. Call Update.
///
/// **Expected Result**
///  The internal value of the field is the updated value.
///
/// @endverbatim
TEST_F(FieldPublisher_UT, UpdateInternalValueWithoutNotifierWithDefaultGetter)
{
    unsigned int testValue = 1;

    fieldPublisher->value_            = 0;
    fieldPublisher->hasDefaultGetter_ = true;
    fieldPublisher->notifier_         = nullptr;

    auto result = fieldPublisher->Update(testValue);
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(fieldPublisher->value_, testValue);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check return of setter and getter handlers when the object is initialized with nullptr for setter and
/// getter**
///
/// **Test Steps**
///  1. Initialize the FieldPublisher just with notifier enabled.
///  2. Set Set and Get Handlers.
///
/// **Expected Result**
///  Set and Get Handlers registration returns an error.
///
/// @endverbatim
TEST_F(FieldPublisher_UT, setNotConfiguredSetterAndGetter)
{
    UniquePtr<Mock_Notifier> tmpNotifier{new Mock_Notifier()};
    fieldPublisher.reset(new FieldPublisher{std::move(tmpNotifier), nullptr, nullptr});

    // Null Setter, registering should return ServiceNotAvailable
    {
        std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler;
        EXPECT_FALSE(setHandler) << "The setHandler has to evaluate to false that the function is considered 'empty' "
                                    "so that the functional flow is correct.";
        auto checkResult = fieldPublisher->RegisterSetHandler(setHandler);
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kServiceNotAvailable);
    }

    // Empty Setter, registering should return ServiceNotAvailable
    {
        std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler = [](const FieldType&) {
            return ara::core::Future<FieldType>{};
        };
        EXPECT_TRUE(setHandler) << "The setHandler has to evaluate to true so that the functional flow is correct.";
        auto checkResult = fieldPublisher->RegisterSetHandler(setHandler);
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kServiceNotAvailable);
    }

    // Null Getter, registering should return ServiceNotAvailable
    {
        std::function<ara::core::Future<FieldType>()> getHandler;
        EXPECT_FALSE(getHandler) << "The getHandler has to evaluate to false that the function is considered 'empty' "
                                    "so that the functional flow is correct.";
        auto checkResult = fieldPublisher->RegisterGetHandler(getHandler);
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kServiceNotAvailable);
    }

    // Empty Getter, registering should return ServiceNotAvailable
    {
        std::function<ara::core::Future<FieldType>()> getHandler = []() -> ara::core::Future<FieldType> { return {}; };
        EXPECT_TRUE(getHandler) << "The getHandler has to evaluate to true so that the functional flow is correct.";
        auto checkResult = fieldPublisher->RegisterGetHandler(getHandler);
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kServiceNotAvailable);
    };
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check return of the registration of setter and getter when the to be registered function is empty**
///
/// **Test Steps**
///  1. Initialize the FieldPublisher with notifier enabled and set getter and setter.
///  2. Register Set and Get Handlers with empty functions, check cpp reference std::function::operator bool().
///
/// **Expected Result**
///  Set and Get Handlers registration returns an error.
///
/// @endverbatim
TEST_F(FieldPublisher_UT, nullSetterAndGetter)
{
    // Empty Setter, registering should return CommunicationStackError
    {
        std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler;
        EXPECT_FALSE(setHandler) << "The setHandler has to evaluate to false that the function is considered 'empty' "
                                    "so that the functional flow is correct.";
        auto checkResult = fieldPublisher->RegisterSetHandler(setHandler);
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kCommunicationStackError);
    }

    // Empty Getter, registering should return CommunicationStackError
    {
        std::function<ara::core::Future<FieldType>()> getHandler;
        EXPECT_FALSE(getHandler) << "The getHandler has to evaluate to false that the function is considered 'empty' "
                                    "so that the functional flow is correct.";
        auto checkResult = fieldPublisher->RegisterGetHandler(getHandler);
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kCommunicationStackError);
    }
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the behavior of init() and deinit() when each object (notifier, setter and getter) is nullptr**
///
/// **Test Steps**
///  1. Check the behavior of init() when the notifier, getter and setter are nullptr.
///  2. Check the behavior of deinit() when the notifier, getter and setter are nullptr.
///
/// **Expected Result**
///  Notifier, getter and setter are nullptr.
///  Processing ends without aborting.
///
/// @endverbatim
TEST_F(FieldPublisher_UT, InitDeinitNullptr)
{
    fieldPublisher.reset(new FieldPublisher{nullptr, nullptr, nullptr});

    EXPECT_EQ(nullptr, fieldPublisher->notifier_);
    EXPECT_EQ(nullptr, fieldPublisher->getter_);
    EXPECT_EQ(nullptr, fieldPublisher->setter_);

    fieldPublisher->init();

    fieldPublisher->deinit();
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the behavior of init() and deinit() when each object (notifier, setter and getter) is valid**
///
/// **Test Steps**
///  1. Check the behavior of init() when the notifier, getter and setter are valid.
///  2. Check the behavior of deinit() when the notifier, getter and setter are valid.
///
/// **Expected Result**
///  Processing ends without aborting.
///
/// @endverbatim
TEST_F(FieldPublisher_UT, InitDeinit)
{
    EXPECT_CALL(*getNotifier(), init()); // Check that the Init Notifier is called.
    EXPECT_CALL(*getGetter(), init());   // Check that the Init Getter is called.
    EXPECT_CALL(*getSetter(), init());   // Check that the Init Setter is called.
    fieldPublisher->init();

    EXPECT_CALL(*getNotifier(), deinit()); // Check that the Init Notifier is called.
    EXPECT_CALL(*getGetter(), deinit());   // Check that the Init Getter is called.
    EXPECT_CALL(*getSetter(), deinit());   // Check that the Init Setter is called.
    fieldPublisher->deinit();
}

} // namespace testing
} // namespace binding
} // namespace com
