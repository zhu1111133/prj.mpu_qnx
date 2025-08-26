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
/// @file      SkeletonCustomParameters_CT.cpp
/// @brief     This component test case is to verify the behaviour of the proxy class: forwarding the parameters to pipc.
//==============================================================================

// Mockins etc.
// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Mockins
#include "mockins/com/sd/Runtime.hpp"

// ... COM
#include "ClientFlatConfig.cpp"

#include <cstdint>

// Unit(s) under Test
#define private public
#define protected public
#include "binding_pipc/EventPublisherSerialized.hpp"
#include "binding_pipc/MethodServerSerialized.hpp"
#include "binding_pipc/MethodServerFireForgetSerialized.hpp"
#include "com/testing/ct/skeleton/someip/testinferfacesomeip_skeleton.cpp"
#include "com/testing/ct/skeleton/ipc/testinferfaceipc_skeleton.cpp"
#undef private
#undef protected

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace testing
{
namespace ct
{
namespace skeleton
{
#define MQ_APP_NAME "/app2"

using namespace ::testing;
using namespace com::testing::ct::skeleton;

class IpcSkeletonImpl : public ipc::skeleton::TestInferfaceIpcSkeleton
{
    using BaseClass = ipc::skeleton::TestInferfaceIpcSkeleton;
    
public:
    using BaseClass::BaseClass;

    ara::core::Future<ipc::OutputdefaultMethod> defaultMethod(const uint8_t Arg1) override
    {
        ara::core::Promise<ipc::OutputdefaultMethod> promise;
        ipc::OutputdefaultMethod result;
        result.Arg2 = Arg1;
        promise.set_value(result);
        return promise.get_future(); 
    }

    ara::core::Future<ipc::OutputcustomMethod> customMethod(const uint8_t Arg1) override
    {
        ara::core::Promise<ipc::OutputcustomMethod> promise;
        ipc::OutputcustomMethod result;
        result.Arg2 = Arg1;
        promise.set_value(result);
        return promise.get_future(); 
    }

    ara::core::Future<ipc::OutputcustomMethodBig> customMethodBig(const uint8_t Arg1) override
    {
        ara::core::Promise<ipc::OutputcustomMethodBig> promise;
        ipc::OutputcustomMethodBig result;
        result.Arg2 = Arg1;
        promise.set_value(result);
        return promise.get_future(); 
    }

    void defaultFFMethod(const uint8_t Arg1) override
    {
        static_cast<void>(Arg1);
    }

    void customFFMethod(const uint8_t Arg1) override
    {
        static_cast<void>(Arg1);
    }

    void customFFMethodBig(const uint8_t Arg1) override
    {
        static_cast<void>(Arg1);
    }

};

class SomeipSkeletonImpl : public someip::skeleton::TestInferfaceSomeipSkeleton
{
    using BaseClass = someip::skeleton::TestInferfaceSomeipSkeleton;
    
public:
    using BaseClass::BaseClass;

    ara::core::Future<someip::OutputdefaultMethod> defaultMethod(const uint8_t Arg1) override
    {
        ara::core::Promise<someip::OutputdefaultMethod> promise;
        someip::OutputdefaultMethod result;
        result.Arg2 = Arg1;
        promise.set_value(result);
        return promise.get_future(); 
    }

    ara::core::Future<someip::OutputcustomMethod> customMethod(const uint8_t Arg1) override
    {
        ara::core::Promise<someip::OutputcustomMethod> promise;
        someip::OutputcustomMethod result;
        result.Arg2 = Arg1;
        promise.set_value(result);
        return promise.get_future(); 
    }

    ara::core::Future<someip::OutputcustomMethodBig> customMethodBig(const uint8_t Arg1) override
    {
        ara::core::Promise<someip::OutputcustomMethodBig> promise;
        someip::OutputcustomMethodBig result;
        result.Arg2 = Arg1;
        promise.set_value(result);
        return promise.get_future(); 
    }

    void defaultFFMethod(const uint8_t Arg1) override
    {
        static_cast<void>(Arg1);
    }

    void customFFMethod(const uint8_t Arg1) override
    {
        static_cast<void>(Arg1);
    }

    void customFFMethodBig(const uint8_t Arg1) override
    {
        static_cast<void>(Arg1);
    }

};

/// @brief Skeleton Custom Parameter Component Test
///
/// @page CT_SkeletonCustomParameters
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonCustomParameters_CT
///     :id: TS_CT_SkeletonCustomParameters
///     :status: accepted
///     :tests: SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON, SC_COM_BINDING_PIPC, SC_COM_ARA_COM, SC_COM_BINDING
///     :tags: test_interface
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of proxy forwarding.
///
///     **Test Design**
///
///         Testing parameters being forwarded to pipc.
///
///     .. doxygenpage:: CT_SkeletonCustomParameters_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class SkeletonCustomParameters_CT : public ::testing::Test
{
public:
    SkeletonCustomParameters_CT()
    {
        EXPECT_CALL(runtimeInstance, registerSkeleton).Times(AnyNumber());
        EXPECT_CALL(runtimeInstance, unregisterSkeleton).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return(MQ_APP_NAME));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), setConnectionThreadPoolSize).Times(AnyNumber());
    }

    ~SkeletonCustomParameters_CT()
    {
        // Clear expectations from singleton, so failing EXPECT_CALLs are mapped correctly
        Mock::VerifyAndClearExpectations(&com::sd::Runtime::GetInstance());
    }

    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;

    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();
};

// clang-format off
/// @page CT_SkeletonCustomParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Test maxslotsperpublisher annotation of members for IPC Service Instances.                         The sample count is the same as configured.  
///
///     2     Test maxslots annotation of members for IPC Service Instances.                                     The sample slots number is the same as configured.
///
///     3     Test maxslotsperpublisher annotation of members for SOMEIP Service Instances.                      The sample count is the same as configured.  
///
///     4     Test maxslots annotation of members for SOMEIP Service Instances.                                  The sample slots number is the same as configured.
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. IPC: Create a skeleton which has methods and fields configured with maxslots and a proxy that has events and fields configured with maxslotspersubscriber.
///     2. IPC: Verify the sample slots count for each EventSubscriber/MethodClient associated with the method/event/field, setter/getter/notifier.
///     3. Repeat step 1. and 2. for SOMEIP Instances.
///
/// @endverbatim
/// @}
// clang-format on

namespace maxslots
{
TEST_F(SkeletonCustomParameters_CT, IPC_MaxSlotsPerPublisher)
{
    const auto maxSlotsDefault = pipc::PIPC_MAX_CONCURRENT_PUBLISHER_MSGS;
    IpcSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("IPC:10:10"));

    // Default Event
    {
        auto defaultEvent = reinterpret_cast<com::binding_pipc::EventPublisherSerialized<1U, uint8_t>*>(
            testSkeleton.defaultEvent.pImpl.get());

        EXPECT_EQ(defaultEvent->publisher_.getAppLayer().getCreditor().loanSlots_, maxSlotsDefault);
    }

    // Custom Event
    {
        auto customEvent = reinterpret_cast<com::binding_pipc::EventPublisherSerialized<1U, uint8_t>*>(
            testSkeleton.customEvent.pImpl.get());

        EXPECT_EQ(customEvent->publisher_.getAppLayer().getCreditor().loanSlots_, 15);
    }

    // Custom Big Event
    {
        auto customEventBig = reinterpret_cast<com::binding_pipc::EventPublisherSerialized<1U, uint8_t>*>(
            testSkeleton.customEventBig.pImpl.get());

        EXPECT_EQ(customEventBig->publisher_.getAppLayer().getCreditor().loanSlots_, maxSlotsDefault);
    }

    // Default Field Notifier
    {
        auto defaultField = reinterpret_cast<com::binding::FieldPublisher<uint8_t>*>(
            testSkeleton.defaultField.pImpl.get());
        auto defaultFieldNotifier = reinterpret_cast<com::binding_pipc::EventPublisherSerialized<1U, uint8_t>*>(
            defaultField->notifier_.get());

        EXPECT_EQ(defaultFieldNotifier->publisher_.getAppLayer().getCreditor().loanSlots_, maxSlotsDefault);
    }

    // Custom Field Notifier
    {
        auto customField = reinterpret_cast<com::binding::FieldPublisher<uint8_t>*>(
            testSkeleton.customField.pImpl.get());
        auto customFieldNotifier = reinterpret_cast<com::binding_pipc::EventPublisherSerialized<1U, uint8_t>*>(
            customField->notifier_.get());

        EXPECT_EQ(customFieldNotifier->publisher_.getAppLayer().getCreditor().loanSlots_, 18);
    }

    // Custom Big Field Notifier
    {
        auto customFieldBig = reinterpret_cast<com::binding::FieldPublisher<uint8_t>*>(
            testSkeleton.customFieldBig.pImpl.get());
        auto customFieldNotifierBig = reinterpret_cast<com::binding_pipc::EventPublisherSerialized<1U, uint8_t>*>(
            customFieldBig->notifier_.get());

        EXPECT_EQ(customFieldNotifierBig->publisher_.getAppLayer().getCreditor().loanSlots_, maxSlotsDefault);
    }
}

TEST_F(SkeletonCustomParameters_CT, IPC_MaxSlots)
{
    const auto maxSlotsDefault = pipc::PIPC_MAX_CONCURRENT_CLIENT_REQUESTS;
    IpcSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("IPC:10:10"));

    // Default Field Setter/Getter
    {
        auto defaultField = reinterpret_cast<com::binding::FieldPublisher<uint8_t>*>(
            testSkeleton.defaultField.pImpl.get());
        auto defaultFieldSetter = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t, uint8_t>*>(
            defaultField->setter_.get());
        auto defaultFieldGetter = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t>*>(
            defaultField->getter_.get());

        EXPECT_EQ(defaultFieldSetter->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
        EXPECT_EQ(defaultFieldGetter->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
    }

    // Custom Field Setter/Getter
    {
        auto customField = reinterpret_cast<com::binding::FieldPublisher<uint8_t>*>(
            testSkeleton.customField.pImpl.get());
        auto customFieldSetter = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t, uint8_t>*>(
            customField->setter_.get());
        auto customFieldGetter = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t>*>(
            customField->getter_.get());

        EXPECT_EQ(customFieldSetter->pipcServer_.getAppLayer().sampleSlots_, 14);
        EXPECT_EQ(customFieldGetter->pipcServer_.getAppLayer().sampleSlots_, 14);
    }

    // Custom Big Field Setter/Getter
    {
        auto customFieldBig = reinterpret_cast<com::binding::FieldPublisher<uint8_t>*>(
            testSkeleton.customFieldBig.pImpl.get());
        auto customFieldBigSetter = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t, uint8_t>*>(
            customFieldBig->setter_.get());
        auto customFieldBigGetter = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t>*>(
            customFieldBig->getter_.get());

        EXPECT_EQ(customFieldBigSetter->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
        EXPECT_EQ(customFieldBigGetter->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
    }

    // Default Method
    {
        auto defaultMethod = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint32_t>*>(
            testSkeleton.executerInstancedefaultMethod.pImpl.get());

        EXPECT_EQ(defaultMethod->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
    }

    // Default FireAndForget Method
    {
        auto defaultFFMethod = reinterpret_cast<
            com::binding_pipc::MethodServerFireForgetSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t>*>(
            testSkeleton.executerInstancedefaultFFMethod.pImpl.get());

        EXPECT_EQ(defaultFFMethod->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
    }

    // Custom Method
    {
        auto customMethod = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t, int16_t>*>(
            testSkeleton.executerInstancecustomMethod.pImpl.get());

        EXPECT_EQ(customMethod->pipcServer_.getAppLayer().sampleSlots_, 16);
    }

    // Custom FireAndForget Method
    {
        auto customFFMethod = reinterpret_cast<
            com::binding_pipc::MethodServerFireForgetSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t>*>(
            testSkeleton.executerInstancecustomFFMethod.pImpl.get());

        EXPECT_EQ(customFFMethod->pipcServer_.getAppLayer().sampleSlots_, 17);
    }

    // Custom Big Method
    {
        auto customMethodBig = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t, int16_t>*>(
            testSkeleton.executerInstancecustomMethodBig.pImpl.get());

        EXPECT_EQ(customMethodBig->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
    }

    // Custom Big FireAndForget Method
    {
        auto customFFMethodBig = reinterpret_cast<
            com::binding_pipc::MethodServerFireForgetSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t>*>(
            testSkeleton.executerInstancecustomFFMethodBig.pImpl.get());

        EXPECT_EQ(customFFMethodBig->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
    }
}
TEST_F(SkeletonCustomParameters_CT, SOMEIP_MaxSlotsPerPublisher)
{
    const auto maxSlotsDefault = pipc::PIPC_MAX_CONCURRENT_PUBLISHER_MSGS;
    SomeipSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("SOMEIP:25:22"));

    // Default Event
    {
        auto defaultEvent = reinterpret_cast<com::binding_pipc::EventPublisherSerialized<1U, uint8_t>*>(
            testSkeleton.defaultEvent.pImpl.get());

        EXPECT_EQ(defaultEvent->publisher_.getAppLayer().getCreditor().loanSlots_, maxSlotsDefault);
    }

    // Custom Event
    {
        auto customEvent = reinterpret_cast<com::binding_pipc::EventPublisherSerialized<1U,uint8_t>*>(
            testSkeleton.customEvent.pImpl.get());

        EXPECT_EQ(customEvent->publisher_.getAppLayer().getCreditor().loanSlots_, 11);
    }

    // Custom Big Event
    {
        auto customEventBig = reinterpret_cast<com::binding_pipc::EventPublisherSerialized<1U,uint8_t>*>(
            testSkeleton.customEventBig.pImpl.get());

        EXPECT_EQ(customEventBig->publisher_.getAppLayer().getCreditor().loanSlots_, maxSlotsDefault);
    }

    // Default Field Notifier
    {
        auto defaultField = reinterpret_cast<com::binding::FieldPublisher<uint8_t>*>(
            testSkeleton.defaultField.pImpl.get());
        auto defaultFieldNotifier = reinterpret_cast<com::binding_pipc::EventPublisherSerialized<1U,uint8_t>*>(
            defaultField->notifier_.get());

        EXPECT_EQ(defaultFieldNotifier->publisher_.getAppLayer().getCreditor().loanSlots_, maxSlotsDefault);
    }

    // Custom Field Notifier
    {
        auto customField = reinterpret_cast<com::binding::FieldPublisher<uint8_t>*>(
            testSkeleton.customField.pImpl.get());
        auto customFieldNotifier = reinterpret_cast<com::binding_pipc::EventPublisherSerialized<1U,uint8_t>*>(
            customField->notifier_.get());

        EXPECT_EQ(customFieldNotifier->publisher_.getAppLayer().getCreditor().loanSlots_, 14);
    }

    // Custom Big Field Notifier
    {
        auto customFieldBig = reinterpret_cast<com::binding::FieldPublisher<uint8_t>*>(
            testSkeleton.customFieldBig.pImpl.get());
        auto customFieldNotifierBig = reinterpret_cast<com::binding_pipc::EventPublisherSerialized<1U,uint8_t>*>(
            customFieldBig->notifier_.get());

        EXPECT_EQ(customFieldNotifierBig->publisher_.getAppLayer().getCreditor().loanSlots_, maxSlotsDefault);
    }
}

TEST_F(SkeletonCustomParameters_CT, SOMEIP_MaxSlots)
{
    const auto maxSlotsDefault = pipc::PIPC_MAX_CONCURRENT_CLIENT_REQUESTS;
    SomeipSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("SOMEIP:25:22"));

    // Default Field Setter/Getter
    {
        auto defaultField = reinterpret_cast<com::binding::FieldPublisher<uint8_t>*>(
            testSkeleton.defaultField.pImpl.get());
        auto defaultFieldSetter = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t, uint8_t>*>(
            defaultField->setter_.get());
        auto defaultFieldGetter = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t>*>(
            defaultField->getter_.get());

        EXPECT_EQ(defaultFieldSetter->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
        EXPECT_EQ(defaultFieldGetter->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
    }

    // Custom Field Setter/Getter
    {
        auto customField = reinterpret_cast<com::binding::FieldPublisher<uint8_t>*>(
            testSkeleton.customField.pImpl.get());
        auto customFieldSetter = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t, uint8_t>*>(
            customField->setter_.get());
        auto customFieldGetter = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t>*>(
            customField->getter_.get());

        EXPECT_EQ(customFieldSetter->pipcServer_.getAppLayer().sampleSlots_, 15);
        EXPECT_EQ(customFieldGetter->pipcServer_.getAppLayer().sampleSlots_, 15);
    }

    // Custom Big Field Setter/Getter
    {
        auto customFieldBig = reinterpret_cast<com::binding::FieldPublisher<uint8_t>*>(
            testSkeleton.customFieldBig.pImpl.get());
        auto customFieldBigSetter = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t, uint8_t>*>(
            customFieldBig->setter_.get());
        auto customFieldBigGetter = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t>*>(
            customFieldBig->getter_.get());

        EXPECT_EQ(customFieldBigSetter->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
        EXPECT_EQ(customFieldBigGetter->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
    }

    // Default Method
    {
        auto defaultMethod = reinterpret_cast<
            com::binding_pipc::MethodServerFireForgetSerialized<binding::MethodQueue<testSkeleton.Methods>, uint32_t>*>(
            testSkeleton.executerInstancedefaultMethod.pImpl.get());

        EXPECT_EQ(defaultMethod->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
    }

    // Default FireAndForget Method
    {
        auto defaultFFMethod = reinterpret_cast<
            com::binding_pipc::MethodServerFireForgetSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t>*>(
            testSkeleton.executerInstancedefaultFFMethod.pImpl.get());

        EXPECT_EQ(defaultFFMethod->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
    }

    // Custom Method
    {
        auto customMethod = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t, int16_t>*>(
            testSkeleton.executerInstancecustomMethod.pImpl.get());

        EXPECT_EQ(customMethod->pipcServer_.getAppLayer().sampleSlots_, 14);
    }

    // Custom FireAndForget Method
    {
        auto customFFMethod = reinterpret_cast<
            com::binding_pipc::MethodServerFireForgetSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t>*>(
            testSkeleton.executerInstancecustomFFMethod.pImpl.get());

        EXPECT_EQ(customFFMethod->pipcServer_.getAppLayer().sampleSlots_, 15);
    }

    // Custom Big Method
    {
        auto customMethodBig = reinterpret_cast<
            com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t, int16_t>*>(
            testSkeleton.executerInstancecustomMethodBig.pImpl.get());

        EXPECT_EQ(customMethodBig->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
    }

    // Custom Big FireAndForget Method
    {
        auto customFFMethodBig = reinterpret_cast<
            com::binding_pipc::MethodServerFireForgetSerialized<binding::MethodQueue<testSkeleton.Methods>, uint8_t>*>(
            testSkeleton.executerInstancecustomFFMethodBig.pImpl.get());

        EXPECT_EQ(customFFMethodBig->pipcServer_.getAppLayer().sampleSlots_, maxSlotsDefault);
    }
}
} // namespace maxslots
} // namespace skeleton
} // namespace ct
} // namespace testing
} // namespace com
