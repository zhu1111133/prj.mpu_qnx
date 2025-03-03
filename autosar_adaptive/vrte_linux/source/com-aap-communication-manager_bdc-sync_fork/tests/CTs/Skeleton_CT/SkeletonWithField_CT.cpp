// Mockins etc.
// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Stubs for offering Setter and Getter
#include "stubs/com/binding_pipc/MethodServerSerialized.hpp"
#include "stubs/com/binding_pipc/EventPublisherSerialized.hpp"

// ... COM Mockins
#include "mockins/com/sd/Runtime.hpp"

// Unit(s) under Test
#include "com/testing/ct/skeleton/ifield_skeleton.cpp"
#include "com/testing/ct/skeleton/ifieldnonotifier_skeleton.cpp"
#include "com/testing/ct/skeleton/ifieldjustgetter_skeleton.cpp"
#include "com/testing/ct/skeleton/ifieldjustsetter_skeleton.cpp"
#include "com/testing/ct/skeleton/ifieldjustnotifier_skeleton.cpp"
#include "com/testing/ct/skeleton/ifieldmixed_skeleton.cpp"

// Other includes
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace com
{
namespace testing
{
namespace ct
{
namespace skeleton
{
#define APP_NAME "/Skeleton_CT"

using namespace com::testing::ct::skeleton::skeleton;
using namespace ::testing;

class IFieldNoNotifierSkeletonImpl : public IFieldNoNotifierSkeleton
{
using BaseClass = IFieldNoNotifierSkeleton;
public:
    using BaseClass::BaseClass;

    std::function<ara::core::Future<uint32_t>()> customGetter = [&]() {
        ara::core::Promise<uint32_t> promise;
        promise.set_value(fieldData);

        return promise.get_future();
    };

    std::function<ara::core::Future<uint32_t>(const uint32_t& value)> customSetter = [&](const uint32_t& dataToBeSet) {
        ara::core::Promise<uint32_t> promise;
        fieldData = dataToBeSet;
        promise.set_value(fieldData);

        return promise.get_future();
    };

    uint32_t fieldData;
};

class IFieldSkeletonImpl : public IFieldSkeleton
{
using BaseClass = IFieldSkeleton;
public:
    using BaseClass::BaseClass;

    std::function<ara::core::Future<uint32_t>()> customGetter = [&]() {
        ara::core::Promise<uint32_t> promise;
        promise.set_value(fieldData);

        return promise.get_future();
    };

    std::function<ara::core::Future<uint32_t>(const uint32_t& value)> customSetter = [&](const uint32_t& dataToBeSet) {
        ara::core::Promise<uint32_t> promise;
        fieldData = dataToBeSet;
        promise.set_value(fieldData);

        return promise.get_future();
    };

    uint32_t fieldData;
};

class IFieldJustGetterSkeletonImpl : public IFieldJustGetterSkeleton
{
using BaseClass = IFieldJustGetterSkeleton;
public:
    using BaseClass::BaseClass;

    std::function<ara::core::Future<uint32_t>()> customGetter = [&]() {
        ara::core::Promise<uint32_t> promise;
        promise.set_value(fieldData);

        return promise.get_future();
    };

    uint32_t fieldData;
};

class IFieldJustSetterSkeletonImpl : public IFieldJustSetterSkeleton
{
using BaseClass = IFieldJustSetterSkeleton;
public:
    using BaseClass::BaseClass;

    std::function<ara::core::Future<uint32_t>(const uint32_t& value)> customSetter = [&](const uint32_t& dataToBeSet) {
        ara::core::Promise<uint32_t> promise;
        fieldData = dataToBeSet;
        promise.set_value(fieldData);

        return promise.get_future();
    };

    uint32_t fieldData;
};

class IFieldMixedSkeletonImpl : public IFieldMixedSkeleton
{
using BaseClass = IFieldMixedSkeleton;
public:
    using BaseClass::BaseClass;

    std::function<ara::core::Future<uint32_t>()> customGetter = [&]() {
        ara::core::Promise<uint32_t> promise;
        promise.set_value(fieldData);

        return promise.get_future();
    };

    std::function<ara::core::Future<uint32_t>(const uint32_t& value)> customSetter = [&](const uint32_t& dataToBeSet) {
        ara::core::Promise<uint32_t> promise;
        fieldData = dataToBeSet;
        promise.set_value(fieldData);

        return promise.get_future();
    };

    uint32_t fieldData;
};

using IFieldJustNotifierSkeletonImpl = IFieldJustNotifierSkeleton;

/// @defgroup CT_SkeletonWithFieldIntf_tests SkeletonWithField Templates tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonWithFieldIntf_CT
///     :id: TS_CT_SkeletonWithFieldIntf
///     :status: accepted
///     :tests: SWS_CM_00128, SWS_CM_00129
///
///         **Test Design**
///             Test that Skeletons with Fields perform validity checks when OfferService is called.
///
///         .. doxygengroup:: CT_SkeletonWithFieldIntf_Test_Cases
///             :project: VRTE
/// @endverbatim
class SkeletonWithField_CT : public ::testing::Test
{
public:
    SkeletonWithField_CT()
    {
        EXPECT_CALL(runtimeInstance, registerSkeleton).Times(AnyNumber());
        EXPECT_CALL(runtimeInstance, unregisterSkeleton).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return(APP_NAME));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
    }

    ~SkeletonWithField_CT()
    {
    }

    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;

    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();
};

/// @addtogroup CT_SkeletonWithFieldIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create Skeletons with Notifier+Getter+Setter and check for error
/// responses when calling OfferService() due to Field validity checks.**
///
/// **Test Steps**
///     1. Setup a Skeleton with Notifier, Getter and Setter 
///     2. Cover the following combinations
///        The following cases include valid variables or registered handler:
///        Case 1: notifier yes | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? no
///        Case 2: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler no  | Update called? no
///        Case 3: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler no  | Update called? yes
///        Case 4: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler yes | Update called? yes
///     3. Call OfferService() and check for error response
///
/// **Expected Result:**
///     1. A call to Skeleton OfferService() returns the expected results as follows:
///        Case 1: ara::com::ComErrc::kFieldValueIsNotValid
///        Case 2: ara::com::ComErrc::kFieldValueIsNotValid
///        Case 3: ara::com::ComErrc::kSetHandlerNotSet
///        Case 4: valid
///
/// @endverbatim
//@ID{[SWS_CM_00128]}
//@ID{[SWS_CM_00129]}
TEST_F(SkeletonWithField_CT, FieldGetSetNotifyOfferService)
{
    // Case 1: notifier yes | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? no
    {
        IFieldSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }

    // Case 2: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler no  | Update called? no
    {
        IFieldSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        skeleton.FieldFull.RegisterGetHandler(skeleton.customGetter);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }

    // Case 3: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler no  | Update called? yes
    {
        IFieldSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        skeleton.FieldFull.RegisterGetHandler(skeleton.customGetter);
        skeleton.FieldFull.Update(42U);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kSetHandlerNotSet);
    }

    // Case 4: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler yes | Update called? yes
    {
        IFieldSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(1);
        skeleton.FieldFull.Update(42U);
        skeleton.FieldFull.RegisterGetHandler(skeleton.customGetter);
        skeleton.FieldFull.RegisterSetHandler(skeleton.customSetter);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }
}

/// @addtogroup CT_SkeletonWithFieldIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create Skeletons with Getter+Setter and check for error
/// responses when calling OfferService() due to Field validity checks.**
///
/// **Test Steps**
///     1. Setup a Skeleton with Getter and Setter 
///     2. Cover the following combinations
///        The following cases include valid variables or registered handler:
///        Case 1: notifier no | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? no
///        Case 2: notifier no | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? yes
///        Case 3: notifier no | defaultGetHandler no  | customGetHandler yes | customSetHandler yes | Update called? yes
///        Case 4: notifier no | defaultGetHandler no  | customGetHandler yes | customSetHandler yes | Update called? no
///     3. Call OfferService() and check for error response
///
/// **Expected Result:**
///     1. A call to Skeleton OfferService() returns the expected results as follows:
///        Case 1: ara::com::ComErrc::kFieldValueIsNotValid
///        Case 2: ara::com::ComErrc::kSetHandlerNotSet
///        Case 3: valid
///        Case 4: valid
///
/// @endverbatim
//@ID{[SWS_CM_00128]}
//@ID{[SWS_CM_00129]}
TEST_F(SkeletonWithField_CT, FieldGetSetOfferService)
{
    // Case 1: notifier no | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? no
    {
        IFieldNoNotifierSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }

    // Case 2: notifier no | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? yes
    {
        IFieldNoNotifierSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        skeleton.FieldNoNotifier.Update(42);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kSetHandlerNotSet);
    }

    // Case 3: notifier no | defaultGetHandler no  | customGetHandler yes | customSetHandler yes | Update called? yes
    {
        IFieldNoNotifierSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(1);
        skeleton.FieldNoNotifier.RegisterSetHandler(skeleton.customSetter);
        skeleton.FieldNoNotifier.Update(42);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }

    // Case 4: notifier no | defaultGetHandler no  | customGetHandler yes | customSetHandler yes | Update called? no
    {
        IFieldNoNotifierSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(1);
        skeleton.FieldNoNotifier.RegisterSetHandler(skeleton.customSetter);
        skeleton.FieldNoNotifier.RegisterGetHandler(skeleton.customGetter);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }
}

/// @addtogroup CT_SkeletonWithFieldIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create Skeletons with Getter and check for error
/// responses when calling OfferService() due to Field validity checks.**
///
/// **Test Steps**
///     1. Setup a Skeleton with Getter 
///     2. Cover the following combinations
///        The following cases include valid variables or registered handler:
///        Case 1: notifier no | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? no
///        Case 2: notifier no | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? yes
///        Case 3: notifier no | defaultGetHandler no  | customGetHandler yes | customSetHandler no  | Update called? no
///     3. Call OfferService() and check for error response
///
/// **Expected Result:**
///     1. A call to Skeleton OfferService() returns the expected results as follows:
///        Case 1: ara::com::ComErrc::kFieldValueIsNotValid
///        Case 2: valid
///        Case 3: valid
///
/// @endverbatim
//@ID{[SWS_CM_00128]}
TEST_F(SkeletonWithField_CT, FieldGetOfferService)
{
    // Case 1: notifier no | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? no
    {
        IFieldJustGetterSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }

    // Case 2: notifier no | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? yes
    {
        IFieldJustGetterSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(1);
        skeleton.FieldJustGetter.Update(42);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }

    // Case 3: notifier no | defaultGetHandler no  | customGetHandler yes | customSetHandler no  | Update called? no
    {
        IFieldJustGetterSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(1);
        skeleton.FieldJustGetter.RegisterGetHandler(skeleton.customGetter);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }
}

/// @addtogroup CT_SkeletonWithFieldIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create Skeletons with Setter and check for error
/// responses when calling OfferService() due to Field validity checks.**
///
/// **Test Steps**
///     1. Setup a Skeleton with Setter 
///     2. Cover the following combinations
///        The following cases include valid variables or registered handler:
///        Case 1: notifier no | defaultGetHandler no | customGetHandler no  | customSetHandler no  | Update called? no
///        Case 2: notifier no | defaultGetHandler no | customGetHandler no  | customSetHandler yes | Update called? no
///     3. Call OfferService() and check for error response
///
/// **Expected Result:**
///     1. A call to Skeleton OfferService() returns the expected results as follows:
///        Case 1: ara::com::ComErrc::kSetHandlerNotSet
///        Case 2: valid
///
/// @endverbatim
//@ID{[SWS_CM_00129]}
TEST_F(SkeletonWithField_CT, FieldSetOfferService)
{
    // Case 1: notifier no | defaultGetHandler no | customGetHandler no  | customSetHandler no  | Update called? no
    {
        IFieldJustSetterSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kSetHandlerNotSet);
    }

    // Case 2: notifier no | defaultGetHandler no | customGetHandler no  | customSetHandler yes | Update called? no
    {
        IFieldJustSetterSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(1);
        skeleton.FieldJustSetter.RegisterSetHandler(skeleton.customSetter);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }
}

/// @addtogroup CT_SkeletonWithFieldIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create Skeletons with Notifier and check for error
/// responses when calling OfferService() due to Field validity checks.**
///
/// **Test Steps**
///     1. Setup a Skeleton with Notifier 
///     2. Cover the following combinations
///        The following cases include valid variables or registered handler:
///        Case 1: notifier yes | defaultGetHandler no | customGetHandler no  | customSetHandler no  | Update called? no
///        Case 2: notifier yes | defaultGetHandler no | customGetHandler no  | customSetHandler no  | Update called? yes
///     3. Call OfferService() and check for error response
///
/// **Expected Result:**
///     1. A call to Skeleton OfferService() returns the expected results as follows:
///        Case 1: ara::com::ComErrc::kFieldValueIsNotValid
///        Case 2: valid
///
/// @endverbatim
//@ID{[SWS_CM_00128]}
TEST_F(SkeletonWithField_CT, FieldNotifyOfferService)
{
    // Case 1: notifier yes | defaultGetHandler no | customGetHandler no  | customSetHandler no  | Update called? no
    {
        IFieldJustNotifierSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(0);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }

    // Case 2: notifier yes | defaultGetHandler no | customGetHandler no  | customSetHandler no  | Update called? yes
    {
        IFieldJustNotifierSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(1);
        skeleton.FieldJustNotifier.Update(100);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }
}

/// @addtogroup CT_SkeletonWithFieldIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create Skeleton with two fields. One field with all properties and one field just with a notifier.**
///
/// **Test Steps**
///     1. Setup a Skeleton with two fields. One field with just a notifier, one field with getter, setter and notifier.
///     2. Offer the service in legal and illegal conditions and check the result
///
/// **Expected Result:**
///     1. The service can not be offered as long as not all single field conditions are met, 
///        which are tested with the other field tests.
///
/// @endverbatim
TEST_F(SkeletonWithField_CT, FullFieldAndJustNotifierFieldOK)
{   
    {
        IFieldMixedSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(0);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }
    {
        IFieldMixedSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(0);
        skeleton.FieldJustNotifier.Update(100);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }
    {
        IFieldMixedSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(0);
        skeleton.FieldFull.Update(100);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kSetHandlerNotSet);
    }
    {
        IFieldMixedSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(0);
        skeleton.FieldJustNotifier.Update(100);
        skeleton.FieldFull.Update(100);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kSetHandlerNotSet);
    }
    {
        IFieldMixedSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(0);
        skeleton.FieldJustNotifier.Update(100);
        skeleton.FieldFull.RegisterSetHandler(skeleton.customSetter);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }
    {
        IFieldMixedSkeletonImpl skeleton(ara::com::InstanceIdentifier("1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(1);
        skeleton.FieldJustNotifier.Update(100);
        skeleton.FieldFull.RegisterSetHandler(skeleton.customSetter);
        skeleton.FieldFull.Update(100);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }
}

} // namespace skeleton
} // namespace ct
} // namespace testing
} // namespace com
