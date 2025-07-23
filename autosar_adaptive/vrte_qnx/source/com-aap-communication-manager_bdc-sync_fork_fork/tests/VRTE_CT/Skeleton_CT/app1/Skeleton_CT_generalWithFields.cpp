//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file      SkeletonWithField_CT.cpp
/// @brief     This component test case is to verify the behaviour of the skeleton class: fields.
//==============================================================================

// Mockins etc.
// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Stubs for offering Setter and Getter
#include "stubs/com/binding_pipc/EventPublisherSerialized.hpp"
#include "stubs/com/binding_pipc/MethodServerSerialized.hpp"

// ... COM Mockins
#include "mockins/com/sd/Runtime.hpp"

// Unit(s) under Test
#include "com/testing/ct/skeleton/ifield_skeleton.cpp"
#include "com/testing/ct/skeleton/ifieldjustgetter_skeleton.cpp"
#include "com/testing/ct/skeleton/ifieldjustnotifier_skeleton.cpp"
#include "com/testing/ct/skeleton/ifieldjustsetter_skeleton.cpp"
#include "com/testing/ct/skeleton/ifieldmixed_skeleton.cpp"
#include "com/testing/ct/skeleton/ifieldnonotifier_skeleton.cpp"
#include "com/testing/ct/skeleton/ipcfield_skeleton.cpp"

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
#define APP_NAME "/app1"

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

class IpcFieldSkeletonImpl : public IpcFieldSkeleton
{
    using BaseClass = IpcFieldSkeleton;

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

/// @brief Skeleton With Field Component Test
///
/// @page CT_SkeletonWithField
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonWithField_CT
///     :id: TS_CT_SkeletonWithFieldIntf
///     :status: accepted
///     :tests: SWS_CM_EXT_00128_1, SWS_CM_EXT_00129_1, SWS_CM_EXT_00216, SWS_CM_EXT_00221, SWS_CM_EXT_00500,
///             SWS_CM_EXT_00501, SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON, SC_COM_ARA_COM, SC_COM_BINDING
///     :tags: test_interface, test_req_based
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of skeleton with fields.
///
///     **Test Design**
///
///         Test that Skeletons with Fields perform validity checks when OfferService is called.
///
///     .. doxygenpage:: SkeletonWithFieldTestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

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
        Mock::VerifyAndClearExpectations(&com::sd::Runtime::GetInstance());
    }

    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;

    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();
};

// clang-format off
/// @page SkeletonWithFieldTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Create Skeletons with Notifier+Getter+Setter and check for error                                     A call to Skeleton OfferService() returns the expected results as follows:
///           responses when calling OfferService() due to Field validity checks.                                  Case 1: ara::com::ComErrc::kFieldValueIsNotValid
///                                                                                                                Case 2: ara::com::ComErrc::kFieldValueIsNotValid
///                                                                                                                Case 3: ara::com::ComErrc::kSetHandlerNotSet
///                                                                                                                Case 4: valid                                                              
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///    1. Setup a Skeleton with Notifier, Getter and Setter
///    2. Cover the following combinations
///       The following cases include valid variables or registered handler:
///       Case 1: notifier yes | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? no
///       Case 2: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler no  | Update called? no
///       Case 3: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler no  | Update called? yes
///       Case 4: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler yes | Update called? yes
///    3. Call OfferService() and check for error response              
///
/// @endverbatim
/// @}
// clang-format on
//@ID{[SWS_CM_EXT_00216, SWS_CM_EXT_00221]}
namespace getsetnotify
{
TEST_F(SkeletonWithField_CT, SOMEIP_FieldGetSetNotifyOfferService)
{
    // Case 1: notifier yes | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? no
    {
        IFieldSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }

    // Case 2: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler no  | Update called? no
    {
        IFieldSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        skeleton.FieldFull.RegisterGetHandler(skeleton.customGetter);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }

    // Case 3: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler no  | Update called? yes
    {
        IFieldSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        skeleton.FieldFull.RegisterGetHandler(skeleton.customGetter);
        skeleton.FieldFull.Update(42U);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kSetHandlerNotSet);
    }

    // Case 4: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler yes | Update called? yes
    {
        IFieldSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(1);
        skeleton.FieldFull.Update(42U);
        skeleton.FieldFull.RegisterGetHandler(skeleton.customGetter);
        skeleton.FieldFull.RegisterSetHandler(skeleton.customSetter);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }
}

TEST_F(SkeletonWithField_CT, IPC_FieldGetSetNotifyOfferService)
{
    // Case 1: notifier yes | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? no
    {
        IpcFieldSkeletonImpl skeleton(ara::com::InstanceIdentifier("IPC:42"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }

    // Case 2: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler no  | Update called? no
    {
        IpcFieldSkeletonImpl skeleton(ara::com::InstanceIdentifier("IPC:42"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        skeleton.FieldFull.RegisterGetHandler(skeleton.customGetter);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }

    // Case 3: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler no  | Update called? yes
    {
        IpcFieldSkeletonImpl skeleton(ara::com::InstanceIdentifier("IPC:42"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        skeleton.FieldFull.RegisterGetHandler(skeleton.customGetter);
        skeleton.FieldFull.Update(42U);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kSetHandlerNotSet);
    }

    // Case 4: notifier yes | defaultGetHandler no  | customGetHandler yes | customSetHandler yes | Update called? yes
    {
        IpcFieldSkeletonImpl skeleton(ara::com::InstanceIdentifier("IPC:42"));
        EXPECT_CALL(runtimeInstance, offerService).Times(1);
        skeleton.FieldFull.Update(42U);
        skeleton.FieldFull.RegisterGetHandler(skeleton.customGetter);
        skeleton.FieldFull.RegisterSetHandler(skeleton.customSetter);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }
}
} // namespace getsetnotify

// clang-format off
/// @page SkeletonWithFieldTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Create Skeletons with Getter+Setter and check for error responses when calling                       A call to Skeleton OfferService() returns the expected results as follows:
///           OfferService() due to Field validity checks                                                          Case 1: ara::com::ComErrc::kFieldValueIsNotValid
///                                                                                                                Case 2: valid
///                                                                                                                Case 3: valid                                                             
/// ========= ================================================================================================== ==================================================================================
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
/// @endverbatim
/// @}
// clang-format on
namespace getsetoffer
{
TEST_F(SkeletonWithField_CT, SOMEIP_FieldGetSetOfferService)
{
    // Case 1: notifier no | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? no
    {
        IFieldNoNotifierSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }

    // Case 2: notifier no | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? yes
    {
        IFieldNoNotifierSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        skeleton.FieldNoNotifier.Update(42);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kSetHandlerNotSet);
    }

    // Case 3: notifier no | defaultGetHandler no  | customGetHandler yes | customSetHandler yes | Update called? yes
    {
        IFieldNoNotifierSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(1);
        skeleton.FieldNoNotifier.RegisterSetHandler(skeleton.customSetter);
        skeleton.FieldNoNotifier.Update(42);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }

    // Case 4: notifier no | defaultGetHandler no  | customGetHandler yes | customSetHandler yes | Update called? no
    {
        IFieldNoNotifierSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(1);
        skeleton.FieldNoNotifier.RegisterSetHandler(skeleton.customSetter);
        skeleton.FieldNoNotifier.RegisterGetHandler(skeleton.customGetter);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }
}
} // namespace getsetoffer

// clang-format off
/// @page SkeletonWithFieldTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Create Skeletons with Getter and check for error responses when calling                              A call to Skeleton OfferService() returns the expected results as follows:
///           OfferService() due to Field validity checks                                                          Case 1: ara::com::ComErrc::kFieldValueIsNotValid
///                                                                                                                Case 2: valid
///                                                                                                                Case 3: valid                                                             
/// ========= ================================================================================================== ==================================================================================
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
/// @endverbatim
/// @}
// clang-format on
namespace getoffer
{
TEST_F(SkeletonWithField_CT, FieldGetOfferService)
{
    // Case 1: notifier no | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? no
    {
        IFieldJustGetterSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }

    // Case 2: notifier no | defaultGetHandler yes | customGetHandler no  | customSetHandler no  | Update called? yes
    {
        IFieldJustGetterSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(1);
        skeleton.FieldJustGetter.Update(42);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }

    // Case 3: notifier no | defaultGetHandler no  | customGetHandler yes | customSetHandler no  | Update called? no
    {
        IFieldJustGetterSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(1);
        skeleton.FieldJustGetter.RegisterGetHandler(skeleton.customGetter);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }
}
} // namespace getoffer

// clang-format off
/// @page SkeletonWithFieldTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Create Skeletons with Setter and check for error responses when calling                              A call to Skeleton OfferService() returns the expected results as follows:
///           OfferService() due to Field validity checks                                                          Case 1: ara::com::ComErrc::kSetHandlerNotSet
///                                                                                                                Case 2: valid                                                            
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Setup a Skeleton with Setter
///     2. Cover the following combinations
///        The following cases include valid variables or registered handler:
///        Case 1: notifier no | defaultGetHandler no | customGetHandler no  | customSetHandler no  | Update called? no
///        Case 2: notifier no | defaultGetHandler no | customGetHandler no  | customSetHandler yes | Update called? no
///     3. Call OfferService() and check for error response
///
/// @endverbatim
/// @}
// clang-format on

namespace setoffer
{
TEST_F(SkeletonWithField_CT, FieldSetOfferService)
{
    // Case 1: notifier no | defaultGetHandler no | customGetHandler no  | customSetHandler no  | Update called? no
    {
        IFieldJustSetterSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(0);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kSetHandlerNotSet);
    }

    // Case 2: notifier no | defaultGetHandler no | customGetHandler no  | customSetHandler yes | Update called? no
    {
        IFieldJustSetterSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(runtimeInstance, offerService).Times(1);
        skeleton.FieldJustSetter.RegisterSetHandler(skeleton.customSetter);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }
}
} // namespace setoffer

// clang-format off
/// @page SkeletonWithFieldTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Create Skeletons with Notifier and check for error responses when calling                            A call to Skeleton OfferService() returns the expected results as follows:
///           OfferService() due to Field validity checks                                                          Case 1: ara::com::ComErrc::kFieldValueIsNotValid
///                                                                                                                Case 2: valid                                                            
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Setup a Skeleton with Notifier
///     2. Cover the following combinations
///        The following cases include valid variables or registered handler:
///        Case 1: notifier yes | defaultGetHandler no | customGetHandler no  | customSetHandler no  | Update called? no
///        Case 2: notifier yes | defaultGetHandler no | customGetHandler no  | customSetHandler no  | Update called? yes
///     3. Call OfferService() and check for error response
///
/// @endverbatim
/// @}
// clang-format on

namespace notifieroffer
{
TEST_F(SkeletonWithField_CT, FieldNotifyOfferService)
{
    // Case 1: notifier yes | defaultGetHandler no | customGetHandler no  | customSetHandler no  | Update called? no
    {
        IFieldJustNotifierSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(0);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }

    // Case 2: notifier yes | defaultGetHandler no | customGetHandler no  | customSetHandler no  | Update called? yes
    {
        IFieldJustNotifierSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(1);
        skeleton.FieldJustNotifier.Update(100);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }
}
} // namespace notifieroffer

// clang-format off
/// @page SkeletonWithFieldTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Create Skeleton with two fields. One field with all properties and one field just with a notifier.   The service can not be offered as long as not all single field conditions are met, which are tested with the other field tests.                                                           
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Setup a Skeleton with two fields. One field with just a notifier, one field with getter, setter and notifier.
///     2. Offer the service in legal and illegal conditions and check the result
///
/// @endverbatim
/// @}
// clang-format on
namespace notifier
{
TEST_F(SkeletonWithField_CT, FullFieldAndJustNotifierFieldOK)
{
    {
        IFieldMixedSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(0);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }
    {
        IFieldMixedSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(0);
        skeleton.FieldJustNotifier.Update(100);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }
    {
        IFieldMixedSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(0);
        skeleton.FieldFull.Update(100);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kSetHandlerNotSet);
    }
    {
        IFieldMixedSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(0);
        skeleton.FieldJustNotifier.Update(100);
        skeleton.FieldFull.Update(100);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kSetHandlerNotSet);
    }
    {
        IFieldMixedSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(0);
        skeleton.FieldJustNotifier.Update(100);
        skeleton.FieldFull.RegisterSetHandler(skeleton.customSetter);
        auto result = skeleton.OfferService();
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kFieldValueIsNotValid);
    }
    {
        IFieldMixedSkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:1"));
        EXPECT_CALL(com::sd::Runtime::GetInstance(), offerService).Times(1);
        skeleton.FieldJustNotifier.Update(100);
        skeleton.FieldFull.RegisterSetHandler(skeleton.customSetter);
        skeleton.FieldFull.Update(100);
        auto result = skeleton.OfferService();
        EXPECT_TRUE(result.HasValue());
    }
}
} // namespace notifier
} // namespace skeleton
} // namespace ct
} // namespace testing
} // namespace com
