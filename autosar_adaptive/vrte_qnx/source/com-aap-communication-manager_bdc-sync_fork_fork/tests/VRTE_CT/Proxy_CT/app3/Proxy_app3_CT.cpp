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
/// @file      Proxy_app3_CT.cpp
/// @brief     This component test case is to verify the behaviour of the proxy class: forwarding the parameters to pipc.
//==============================================================================

// Mockins etc.
// ... PIPC
#include "mockins/com/sd/Runtime.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM
#include "ClientFlatConfig.cpp"

// Unit(s) under Test
#define private public
#define protected public
#include "binding_pipc/EventSubscriber.hpp"
#include "com/testing/ct/proxy/ipc/testinferfaceipc_proxy.cpp"
#include "com/testing/ct/proxy/someip/testinferfacesomeip_proxy.cpp"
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
namespace proxy
{
#define MQ_APP_NAME "/proxy_ct3"

using namespace ::testing;

/// @brief Proxy Custom Parameter Component Test
///
/// @page CT_ProxyCustomParameters_app3
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProxyCustomParameters_CT
///     :id: TS_CT_ProxyCustomParameters_app3
///     :status: accepted
///     :tests: SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON, SC_COM_BINDING_PIPC, SC_COM_BINDING, SWS_CM_EXT_00700
///     :tags: test_interface, test_req_based
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of proxy forwarding.
///
///     **Test Design**
///
///         Testing parameters being forwarded to pipc.
///
///     .. doxygenpage:: CT_ProxyCustomParameters_app3_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class ProxyCustomParameters_CT : public ::testing::Test
{
public:
    void SetUp() override
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return(MQ_APP_NAME));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerUser).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterUser).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), setConnectionThreadPoolSize).Times(AnyNumber());
        EXPECT_CALL(::com::sd::Runtime::GetInstance(), checkProxyGrant)
            .WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    }

    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;
};

// clang-format off
/// @page CT_ProxyCustomParameters_app3_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Test maxslotsperSubscriber annotation of members.                                                    The sample count is the same as configured.  
///
///     2     Test maxslots annotation of members.                                                                 The sample slots number is the same as configured.
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Create a proxy which has methods and fields configured with maxslots and a proxy that has events and fields configured with maxslotspersubscriber.
///     2. Verify the sample slots count for each EventSubscriber/MethodClient associated with the method/event/field, setter/getter/notifier.
///
/// @endverbatim
/// @}
// clang-format on
namespace maxslots
{
TEST_F(ProxyCustomParameters_CT, IPC_MaxSlotsPerSubscriber)
{
    const auto maxSlotsDefault = pipc::PIPC_MAX_CONCURRENT_PUBLISHER_MSGS;
    ServiceHandle handle{DeploymentType::IPC, 1U, 10U, 0U};
    ipc::proxy::TestInferfaceIpcProxy testProxy(handle);

    // Default Event
    {
        auto defaultEvent = reinterpret_cast<com::binding_pipc::EventSubscriber<uint8_t>*>(
            testProxy.defaultEvent.pImpl.get());

        EXPECT_EQ(defaultEvent->subscriber_.getAppLayer().getDebitor().sampleSlots_, maxSlotsDefault);
    }

    // Custom Event
    {
        auto customEvent = reinterpret_cast<com::binding_pipc::EventSubscriber<uint8_t>*>(
            testProxy.customEvent.pImpl.get());

        // sampleSlots should be equal with the maxslotsperpublisher value of the customEvent
        EXPECT_EQ(customEvent->subscriber_.getAppLayer().getDebitor().sampleSlots_, 15);
    }

    // Custom Big Event
    {
        auto customEventBig = reinterpret_cast<com::binding_pipc::EventSubscriber<uint8_t>*>(
            testProxy.customEventBig.pImpl.get());

        EXPECT_EQ(customEventBig->subscriber_.getAppLayer().getDebitor().sampleSlots_, maxSlotsDefault);
    }

    // Default Field Notifier
    {
        auto defaultField = reinterpret_cast<com::binding::FieldSubscriber<uint8_t>*>(
            testProxy.defaultField.pImpl.get());
        auto defaultFieldNotifier = reinterpret_cast<com::binding_pipc::EventSubscriber<uint8_t>*>(
            defaultField->notifier.get());

        EXPECT_EQ(defaultFieldNotifier->subscriber_.getAppLayer().getDebitor().sampleSlots_, maxSlotsDefault);
    }

    // Custom Field Notifier
    {
        auto customField = reinterpret_cast<com::binding::FieldSubscriber<uint8_t>*>(testProxy.customField.pImpl.get());
        auto customFieldNotifier = reinterpret_cast<com::binding_pipc::EventSubscriber<uint8_t>*>(
            customField->notifier.get());

        // sampleSlots should be equal with the maxslotsperpublisher value of the customField
        EXPECT_EQ(customFieldNotifier->subscriber_.getAppLayer().getDebitor().sampleSlots_, 18);
    }

    // Custom Big Field Notifier
    {
        auto customFieldBig = reinterpret_cast<com::binding::FieldSubscriber<uint8_t>*>(
            testProxy.customFieldBig.pImpl.get());
        auto customFieldNotifierBig = reinterpret_cast<com::binding_pipc::EventSubscriber<uint8_t>*>(
            customFieldBig->notifier.get());

        EXPECT_EQ(customFieldNotifierBig->subscriber_.getAppLayer().getDebitor().sampleSlots_, maxSlotsDefault);
    }
}

TEST_F(ProxyCustomParameters_CT, IPC_MaxSlots)
{
    const auto maxSlots = pipc::PIPC_MAX_CONCURRENT_CLIENT_REQUESTS;
    ServiceHandle handle{DeploymentType::IPC, 1U, 10U, 0U};
    ipc::proxy::TestInferfaceIpcProxy testProxy(handle);

    // Default Field Setter/Getter
    {
        auto defaultField = reinterpret_cast<com::binding::FieldSubscriber<uint8_t>*>(
            testProxy.defaultField.pImpl.get());
        auto defaultFieldSetter = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t, uint8_t>*>(
            defaultField->setter.get());
        auto defaultFieldGetter = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t>*>(
            defaultField->getter.get());

        EXPECT_EQ(defaultFieldSetter->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
        EXPECT_EQ(defaultFieldGetter->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
    }

    // Custom Field Setter/Getter
    {
        auto customField = reinterpret_cast<com::binding::FieldSubscriber<uint8_t>*>(testProxy.customField.pImpl.get());
        auto customFieldSetter = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t, uint8_t>*>(
            customField->setter.get());
        auto customFieldGetter = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t>*>(
            customField->getter.get());

        EXPECT_EQ(customFieldSetter->methodClientImpl_.samplePool_.sampleSlots_, 14);
        EXPECT_EQ(customFieldGetter->methodClientImpl_.samplePool_.sampleSlots_, 14);
    }

    // Custom Big Field Setter/Getter
    {
        auto customFieldBig = reinterpret_cast<com::binding::FieldSubscriber<uint8_t>*>(
            testProxy.customFieldBig.pImpl.get());
        auto customFieldBigSetter = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t, uint8_t>*>(
            customFieldBig->setter.get());
        auto customFieldBigGetter = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t>*>(
            customFieldBig->getter.get());

        EXPECT_EQ(customFieldBigSetter->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
        EXPECT_EQ(customFieldBigGetter->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
    }

    // Default Method
    {
        auto defaultMethod = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t, int16_t>*>(
            testProxy.defaultMethod.pImpl.get());

        EXPECT_EQ(defaultMethod->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
    }

    // Default FireAndForget Method
    {
        auto defaultFFMethod = reinterpret_cast<com::binding_pipc::MethodClientFireForgetSerialized<uint8_t>*>(
            testProxy.defaultFFMethod.pImpl.get());

        EXPECT_EQ(defaultFFMethod->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
    }

    // Custom Method
    {
        auto customMethod = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t, int16_t>*>(
            testProxy.customMethod.pImpl.get());

        EXPECT_EQ(customMethod->methodClientImpl_.samplePool_.sampleSlots_, 16);
    }

    // Custom FireAndForget Method
    {
        auto customFFMethod = reinterpret_cast<com::binding_pipc::MethodClientFireForgetSerialized<uint8_t>*>(
            testProxy.customFFMethod.pImpl.get());

        EXPECT_EQ(customFFMethod->methodClientImpl_.samplePool_.sampleSlots_, 17);
    }

    // Custom Big Method
    {
        auto customBigMethod = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t, int16_t>*>(
            testProxy.customMethodBig.pImpl.get());

        EXPECT_EQ(customBigMethod->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
    }

    // Custom Big FireAndForget Method
    {
        auto customBigFFMethod = reinterpret_cast<com::binding_pipc::MethodClientFireForgetSerialized<uint8_t>*>(
            testProxy.customFFMethodBig.pImpl.get());

        EXPECT_EQ(customBigFFMethod->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
    }
}
TEST_F(ProxyCustomParameters_CT, SOMEIP_MaxSlotsPerSubscriber)
{
    const auto maxSlotsDefault = pipc::PIPC_MAX_CONCURRENT_PUBLISHER_MSGS;
    ServiceHandle handle{DeploymentType::SOME_IP, 20U, 22U, 0U};
    someip::proxy::TestInferfaceSomeipProxy testProxy(handle);

    // Default Event
    {
        auto defaultEvent = reinterpret_cast<com::binding_pipc::EventSubscriber<uint8_t>*>(
            testProxy.defaultEvent.pImpl.get());

        EXPECT_EQ(defaultEvent->subscriber_.getAppLayer().getDebitor().sampleSlots_, maxSlotsDefault);
    }

    // Custom Event
    {
        auto customEvent = reinterpret_cast<com::binding_pipc::EventSubscriber<uint8_t>*>(
            testProxy.customEvent.pImpl.get());

        // sampleSlots should be equal with the maxslotsperpublisher value of the customEvent
        EXPECT_EQ(customEvent->subscriber_.getAppLayer().getDebitor().sampleSlots_, 11);
    }

    // Custom Big Event
    {
        auto customEventBig = reinterpret_cast<com::binding_pipc::EventSubscriber<uint8_t>*>(
            testProxy.customEventBig.pImpl.get());

        EXPECT_EQ(customEventBig->subscriber_.getAppLayer().getDebitor().sampleSlots_, maxSlotsDefault);
    }

    // Default Field Notifier
    {
        auto defaultField = reinterpret_cast<com::binding::FieldSubscriber<uint8_t>*>(
            testProxy.defaultField.pImpl.get());
        auto defaultFieldNotifier = reinterpret_cast<com::binding_pipc::EventSubscriber<uint8_t>*>(
            defaultField->notifier.get());

        EXPECT_EQ(defaultFieldNotifier->subscriber_.getAppLayer().getDebitor().sampleSlots_, maxSlotsDefault);
    }

    // Custom Field Notifier
    {
        auto customField = reinterpret_cast<com::binding::FieldSubscriber<uint8_t>*>(testProxy.customField.pImpl.get());
        auto customFieldNotifier = reinterpret_cast<com::binding_pipc::EventSubscriber<uint8_t>*>(
            customField->notifier.get());

        // sampleSlots should be equal with the maxslotsperpublisher value of the customField
        EXPECT_EQ(customFieldNotifier->subscriber_.getAppLayer().getDebitor().sampleSlots_, 14);
    }

    // Custom Big Field Notifier
    {
        auto customFieldBig = reinterpret_cast<com::binding::FieldSubscriber<uint8_t>*>(
            testProxy.customFieldBig.pImpl.get());
        auto customFieldNotifierBig = reinterpret_cast<com::binding_pipc::EventSubscriber<uint8_t>*>(
            customFieldBig->notifier.get());

        EXPECT_EQ(customFieldNotifierBig->subscriber_.getAppLayer().getDebitor().sampleSlots_, maxSlotsDefault);
    }
}

TEST_F(ProxyCustomParameters_CT, SOMEIP_MaxSlots)
{
    const auto maxSlots = pipc::PIPC_MAX_CONCURRENT_CLIENT_REQUESTS;
    ServiceHandle handle{DeploymentType::SOME_IP, 20U, 22U, 0U};
    someip::proxy::TestInferfaceSomeipProxy testProxy(handle);

    // Default Field Setter/Getter
    {
        auto defaultField = reinterpret_cast<com::binding::FieldSubscriber<uint8_t>*>(
            testProxy.defaultField.pImpl.get());
        auto defaultFieldSetter = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t, uint8_t>*>(
            defaultField->setter.get());
        auto defaultFieldGetter = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t>*>(
            defaultField->getter.get());

        EXPECT_EQ(defaultFieldSetter->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
        EXPECT_EQ(defaultFieldGetter->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
    }

    // Custom Field Setter/Getter
    {
        auto customField = reinterpret_cast<com::binding::FieldSubscriber<uint8_t>*>(testProxy.customField.pImpl.get());
        auto customFieldSetter = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t, uint8_t>*>(
            customField->setter.get());
        auto customFieldGetter = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t>*>(
            customField->getter.get());

        EXPECT_EQ(customFieldSetter->methodClientImpl_.samplePool_.sampleSlots_, 15);
        EXPECT_EQ(customFieldGetter->methodClientImpl_.samplePool_.sampleSlots_, 15);
    }

    // Custom Big Field Setter/Getter
    {
        auto customFieldBig = reinterpret_cast<com::binding::FieldSubscriber<uint8_t>*>(
            testProxy.customFieldBig.pImpl.get());
        auto customFieldBigSetter = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t, uint8_t>*>(
            customFieldBig->setter.get());
        auto customFieldBigGetter = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t>*>(
            customFieldBig->getter.get());

        EXPECT_EQ(customFieldBigSetter->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
        EXPECT_EQ(customFieldBigGetter->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
    }

    // Default Method
    {
        auto defaultMethod = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t, int16_t>*>(
            testProxy.defaultMethod.pImpl.get());

        EXPECT_EQ(defaultMethod->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
    }

    // Default FireAndForget Method
    {
        auto defaultFFMethod = reinterpret_cast<com::binding_pipc::MethodClientFireForgetSerialized<uint8_t>*>(
            testProxy.defaultFFMethod.pImpl.get());

        EXPECT_EQ(defaultFFMethod->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
    }

    // Custom Method
    {
        auto customMethod = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t, int16_t>*>(
            testProxy.customMethod.pImpl.get());

        EXPECT_EQ(customMethod->methodClientImpl_.samplePool_.sampleSlots_, 14);
    }

    // Custom FireAndForget Method
    {
        auto customFFMethod = reinterpret_cast<com::binding_pipc::MethodClientFireForgetSerialized<uint8_t>*>(
            testProxy.customFFMethod.pImpl.get());

        EXPECT_EQ(customFFMethod->methodClientImpl_.samplePool_.sampleSlots_, 15);
    }

    // Custom Big Method
    {
        auto customBigMethod = reinterpret_cast<com::binding_pipc::MethodClientSerialized<uint8_t, int16_t>*>(
            testProxy.customMethodBig.pImpl.get());

        EXPECT_EQ(customBigMethod->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
    }

    // Custom Big FireAndForget Method
    {
        auto customBigFFMethod = reinterpret_cast<com::binding_pipc::MethodClientFireForgetSerialized<uint8_t>*>(
            testProxy.customFFMethodBig.pImpl.get());

        EXPECT_EQ(customBigFFMethod->methodClientImpl_.samplePool_.sampleSlots_, maxSlots);
    }
}
} // namespace maxslots
} // namespace proxy
} // namespace ct
} // namespace testing
} // namespace com
