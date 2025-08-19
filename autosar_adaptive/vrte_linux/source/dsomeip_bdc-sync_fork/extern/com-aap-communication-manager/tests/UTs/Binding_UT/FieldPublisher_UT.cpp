//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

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

/// @defgroup FieldPublisher_UT_tests field_publisher UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FieldPublisher_UT
///     :id: TS_FieldPublisher_UT
///     :status: new
///     :tests: SWS_CM_00119, SWS_CM_00128, SWS_CM_00129, SWS_CM_10415
///
///         **Test Design**
///            The test cases cover all methods and members of FieldPublisher.
///
///         .. doxygengroup:: FieldPublisher_UT_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class FieldPublisher_UT : public Test
{
public:
    using SampleType         = uint32_t;
    using FieldType          = SampleType;
    using Mock_Notifier      = Mock_ISkeletonEvent<SampleType>;
    using SampleAllocateePtr = Mock_Notifier::SampleAllocateePtr;
    using Mock_Getter        = Mock_ISkeletonMethod<SampleType>;
    // TODO: Make setter input 'const FieldType&'
    using Mock_Setter = Mock_ISkeletonMethod<SampleType, SampleType>;
    using ComErrc    = ara::com::ComErrc;

    /**
     * @brief Field publisher specialization for testing.
     *
     * Defines implementation for the pure virtual methods of the test class.
     */
    class MyFieldPublisher : public com::binding::FieldPublisher<SampleType>
    {
        using BaseClass = com::binding::FieldPublisher<SampleType>;

    public:
        using BaseClass::BaseClass;

        void init() override
        {
        }
        void deinit() override
        {
        }
    };
    using FieldPublisher = MyFieldPublisher;

    FieldPublisher_UT()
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
/// **Test Case: Function redirection of the Field Publisher to the notifier, getter & setter.**
///
/// **Test Steps**
///
///  1. Create Getters and Setters
///  2. Offer and StopOffer the Field
///  3. Check that all field options are offered or stoppped
///
/// **Expected Result:**
///  Getter, Setter and Notifier are successfully offered and stopOffered afterwards.
///
/// @endverbatim
//@ID{[SWS_CM_00413]}
TEST_F(FieldPublisher_UT, FunctionRedirection)
{
    std::function<ara::core::Future<FieldType>()> getHandler;
    std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler;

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
/// **Test Case: Check whether the default attributes are set correctly.**
///
/// **Test Steps**
///
///  1. Check fieldPublisher members to be initialized correctly
///
/// **Expected Result:**
///  All tested members are initialized with boolean false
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
/// **Test Case: Set and call the default getter.**
///
/// **Test Steps**
///
///  1. Set the Default Getter and call it with a value
///
/// **Expected Result:**
///  The value returned by default Getter is equal to value_
///
/// @endverbatim
TEST_F(FieldPublisher_UT, CallDefaultGetHandler_OK)
{
    EXPECT_CALL(*getGetter(), RegisterProcessingFunction());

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
/// **Test Case: Set a custom getter.**
///
/// **Test Steps**
///
///  1. Set a custom getHandler
///  2. Change value_ before and after the Getter registration
///
/// **Expected Result:**
///  1. The hasDefaultGetter_ is false after custom Getter registration
///  2. The value_ does not change unexpected
///
/// @endverbatim
TEST_F(FieldPublisher_UT, CallCustomGetHandler_OK)
{
    std::function<ara::core::Future<FieldType>()> getHandler;

    EXPECT_CALL(*getGetter(), RegisterProcessingFunction());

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
/// **Test Case: Set and call a custom setter with a default getter.**
///
/// **Test Steps**
///
///  1. Set Default Getter
///  2. Set a custom Setter which returns the value parameter as future
///  3. Check that the value_ can be set
///
/// **Expected Result:**
///  1. The custom Setter is called and returns a valid promise
///  2. The fieldPublisher value_ is updated with the value passed to the Setter
///
/// @endverbatim
TEST_F(FieldPublisher_UT, CallCustomSetHandlerWithDefaultGetHandler_OK)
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
/// **Test Case: Set and call a custom setter with a default getter.**
///
/// **Test Steps**
///
///  1. Set Default Getter
///  2. Set a custom Setter which returns the value parameter as future
///  3. Check that the value_ can be set
///
/// **Expected Result:**
///  1. The custom Setter is called and returns a valid promise
///  2. The fieldPublisher value_ is updated with the value passed to the Setter
///
/// @endverbatim
//@ID{[SWS_CM_10415]}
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
/// **Test Case: Set and call a custom setter, which returns an error.**
///
/// **Test Steps**
///
///  1. Set Default Getter
///  2. Set a custom Setter which returns an error as future
///  3. Check that the value_ is not set
///
/// **Expected Result:**
///  1. The Setter is called and returns an error
///  2. The fieldPublisher value_ is not updated with the value passed to the Setter
///
/// @endverbatim
//@ID{[SWS_CM_10415]}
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

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if checkFieldReady returns correctly the field state.**
///
/// **Test Steps**
///
///  1. Call checkFieldReady with different combinations
///
///  # | notifier_ | setter_ | getter_ | hasDefaultGetter_ | setHandlerValid_ | fieldValueValid_ | expected Result
/// ---------------------------------------------------------------------------------------------------------------
///  1 |     X     |    0    |    0    |         0         |        0         |         0        | kFieldValueIsNotValid
///  2 |     X     |    0    |    0    |         0         |        0         |         X        | VALID
///  3 |     X     |    X    |    0    |         0         |        0         |         0        | kFieldValueIsNotValid
///  4 |     X     |    X    |    0    |         0         |        0         |         X        | kSetHandlerNotSet
///  5 |     X     |    X    |    0    |         0         |        X         |         0        | kFieldValueIsNotValid
///  6 |     X     |    X    |    0    |         0         |        X         |         X        | VALID
///  7 |     X     |    0    |    X    |         X         |        0         |         0        | kFieldValueIsNotValid
///  8 |     X     |    0    |    X    |         X         |        0         |         X        | VALID
///  9 |     X     |    0    |    X    |         0         |        0         |         0        | kFieldValueIsNotValid
/// 10 |     X     |    0    |    X    |         0         |        0         |         X        | VALID
/// 11 |     X     |    X    |    X    |         X         |        0         |         0        | kFieldValueIsNotValid
/// 12 |     X     |    X    |    X    |         X         |        0         |         X        | kSetHandlerNotSet
/// 13 |     X     |    X    |    X    |         X         |        X         |         0        | kFieldValueIsNotValid
/// 14 |     X     |    X    |    X    |         X         |        X         |         X        | VALID
/// 15 |     X     |    X    |    X    |         0         |        0         |         0        | kFieldValueIsNotValid
/// 16 |     X     |    X    |    X    |         0         |        0         |         X        | kSetHandlerNotSet
/// 17 |     X     |    X    |    X    |         0         |        X         |         0        | kFieldValueIsNotValid
/// 18 |     X     |    X    |    X    |         0         |        X         |         X        | VALID
/// 19 |     0     |    X    |    0    |         0         |        0         |         0        | kSetHandlerNotSet
/// 20 |     0     |    X    |    0    |         0         |        0         |         X        | kSetHandlerNotSet
/// 21 |     0     |    X    |    0    |         0         |        X         |         0        | VALID
/// 22 |     0     |    X    |    0    |         0         |        X         |         X        | VALID
/// 23 |     0     |    X    |    X    |         X         |        0         |         0        | kFieldValueIsNotValid
/// 24 |     0     |    X    |    X    |         X         |        0         |         X        | kSetHandlerNotSet
/// 25 |     0     |    X    |    X    |         X         |        X         |         0        | kFieldValueIsNotValid
/// 26 |     0     |    X    |    X    |         X         |        X         |         X        | VALID
/// 27 |     0     |    X    |    X    |         0         |        0         |         0        | kSetHandlerNotSet
/// 28 |     0     |    X    |    X    |         0         |        0         |         X        | kSetHandlerNotSet
/// 29 |     0     |    X    |    X    |         0         |        X         |         0        | VALID
/// 30 |     0     |    X    |    X    |         0         |        X         |         X        | VALID
/// 31 |     0     |    0    |    X    |         X         |        0         |         0        | kFieldValueIsNotValid
/// 32 |     0     |    0    |    X    |         X         |        0         |         X        | VALID
/// 33 |     0     |    0    |    X    |         0         |        0         |         0        | VALID
/// 34 |     0     |    0    |    X    |         0         |        0         |         X        | VALID
///
/// **Expected Result:**
///  checkFieldReady return either ComErrcs or an empty valid Result
///
/// @endverbatim
//@ID{[SWS_CM_00128, SWS_CM_00129]}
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
/// **Test Case: Call the internal setter with errornous Update Call.**
///
/// **Test Steps**
///
///  1. Set a custom Setter which return a valid future
///  2. Set the default GetHandler
///  3. Set the notifier's Send function to return a ComErrc
///  4. Call the Setter with a new value
///
/// **Expected Result:**
///  1. The fieldPublisher value_ is not changed
///  2. the Setter futures carries the error of the Update call in the Setter
///
/// @endverbatim
//@ID{[SWS_CM_00119]}
TEST_F(FieldPublisher_UT, CallInternalSetHandlerWithErrornousUpdate)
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
/// **Test Case: Check that the Field internal value_ is not updated without notifier and default Getter.**
///
/// **Test Steps**
///
///  1.
///
/// **Expected Result:**
///
/// @endverbatim
//@ID{[SWS_CM_00119]}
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
/// **Test Case: Check that the Field internal value_ is updated after a successfull notification.**
///
/// **Test Steps**
///
///  1. Expect that notifier's Send is called and returns a valid Result
///  2. Call Update with a new value
///  3. Check that the value_ is updated
///
/// **Expected Result:**
///  The fieldPublisher value_ is equal to the new value
///
/// @endverbatim
//@ID{[SWS_CM_00119]}
TEST_F(FieldPublisher_UT, updateWithNotificationOk)
{
    unsigned int testValue = 1;

    fieldPublisher->value_                  = 0;
    fieldPublisher->hasDefaultGetter_       = true;

    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>())).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto result = fieldPublisher->Update(testValue);
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(fieldPublisher->value_, testValue);
}
/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the Field internal value_ is not updated after a not succesfull notification.**
///
/// **Test Steps**
///
///  1. Expect that notifier's Send is called and returns an Error Result
///  2. Call Update with a new value
///  3. Check that the value_ is not updated
///
/// **Expected Result:**
///  The fieldPublisher value_ is not changed
///
/// @endverbatim
//@ID{[SWS_CM_00119]}
TEST_F(FieldPublisher_UT, updateWithNotificationErrorResult)
{
    unsigned int testValue = 1;

    fieldPublisher->value_                  = 0;
    fieldPublisher->hasDefaultGetter_       = true;

    EXPECT_CALL(*getNotifier(), Send(An<const SampleType&>()))
        .WillOnce(
            Return(ara::core::Result<void>::FromError(MakeErrorCode(ara::com::ComErrc::kCommunicationStackError))));

    auto result = fieldPublisher->Update(testValue);
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
    EXPECT_NE(fieldPublisher->value_, testValue);
}

/// @addtogroup FieldPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check return of setter and getter handlers when the object is initialized with nullprt for setters and
/// getters.**
///
/// **Test Steps**
///
///  1. initialize the FieldPublisher just with notifier enabled.
///  2. Set Set and Get Handlers
///
/// **Expected Result:**
///  Set and Get Handler registration returns an Error
///
/// @endverbatim
TEST_F(FieldPublisher_UT, invalidSetterAndGetter)
{
    UniquePtr<Mock_Notifier> tmpNotifier{new Mock_Notifier()};
    fieldPublisher.reset(new FieldPublisher{std::move(tmpNotifier), nullptr, nullptr});

    // Null Setter, registering should return ServiceNotAvailable
    {
        std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler;
        auto checkResult = fieldPublisher->RegisterSetHandler(setHandler);
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kServiceNotAvailable);
    }

    // Null Getter, registering should return ServiceNotAvailable
    {
        std::function<ara::core::Future<FieldType>()> getHandler;
        auto checkResult = fieldPublisher->RegisterGetHandler(getHandler);
        EXPECT_EQ(checkResult.Error(), ara::com::ComErrc::kServiceNotAvailable);
    }
}

} // namespace testing
} // namespace binding
} // namespace com
