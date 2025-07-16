//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//===============================================================================================
//
/// @file      Skeleton_CT_general.cpp
/// @brief     This component test case is to verify the behaviour of skeleton class.
//==============================================================================

// Mockins etc.
// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Mockins
#include "mockins/com/sd/Runtime.hpp"

// Unit(s) under Test
#include "ClientFlatConfig.cpp"
#include "com/testing/ct/skeleton/imethods_skeleton.cpp"
#include "com/testing/ct/skeleton/ipcsimpleservice_skeleton.cpp"
#include "com/testing/ct/skeleton/isimpleservice_skeleton.cpp"

// Other includes
#include "gtest/gtest.h"
#include <cstdint>
#include <tuple>
#include <vector>

// utils for API signature tests
#include "utils/type_traits_utils.hpp"

namespace com
{
namespace testing
{
namespace ct
{
namespace skeleton
{
#define MQ_APP_NAME "/app1"

using namespace com::testing::ct::skeleton::skeleton;
using namespace ::testing;

class SkeletonImpl : public IMethodsSkeleton
{
    using BaseClass = IMethodsSkeleton;

public:
    using BaseClass::BaseClass;

    void Method1(void) override
    {
    }

    void Method2(const uint32_t, const int16_t) override
    {
    }

    virtual void E2EErrorHandler(ara::com::e2e::E2EErrorCode,
                                 ara::com::e2e::DataID,
                                 ara::com::e2e::MessageCounter) override
    {
    }
};

class SkeletonImplIpcSimpleService : public IpcSimpleServiceSkeleton
{
    using BaseClass = IpcSimpleServiceSkeleton;

public:
    using BaseClass::BaseClass;

    void simpleMethod(uint32_t) override
    {
    }
};

class SkeletonImplSimpleService : public ISimpleServiceSkeleton
{
    using BaseClass = ISimpleServiceSkeleton;

public:
    using BaseClass::BaseClass;

    void TestMethod(uint32_t) override
    {
    }
};

/// @brief Skeleton Component Test
///
/// @page CT_SkeletonIntf
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonIntf_CT
///     :id: TS_CT_SkeletonIntf
///     :status: accepted
///     :tests: SWS_CM_EXT_00101_1, SWS_CM_EXT_00111_1, SWS_CM_EXT_00130_1, SWS_CM_EXT_00152_1, SWS_CM_EXT_00198_1,
///             SWS_CM_EXT_10452_1, SWS_CM_EXT_10590_1, SWS_CM_EXT_90434_1, SWS_CM_EXT_90465_1, SWS_CM_EXT_00500,
///             SWS_CM_EXT_00501, SWS_CM_EXT_10467_2, SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR,
///             SC_COM_SERVICE_DEPLOYMENT, SC_COM_ARA_COM, SC_COM_BINDING
///     :tags: test_req_based
///
///     **Test Scope**
///         Test that Skeletons can be constructed with InstanceIDs and InstanceSpecifiers.
///         This component test is focusing on the behaviour of the skeleton constructors.
///
///     **Test Design**
///
///         Test that Skeletons can be constructed with InstanceIDs and InstanceSpecifiers.
///
///     .. doxygenpage:: SkeletonIntfTestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class SkeletonIntf_CT : public ::testing::Test
{
public:
    SkeletonIntf_CT()
    {
        EXPECT_CALL(runtimeInstance, registerSkeleton).Times(AnyNumber());
        EXPECT_CALL(runtimeInstance, unregisterSkeleton).Times(AnyNumber());
        EXPECT_CALL(runtimeInstance, offerService).Times(AnyNumber());
        EXPECT_CALL(runtimeInstance, stopOfferService).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return(MQ_APP_NAME));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), setConnectionThreadPoolSize).Times(AnyNumber());

    }

    ~SkeletonIntf_CT()
    {
        // Clear expectations from singleton, so failing EXPECT_CALLs are mapped correctly
        Mock::VerifyAndClearExpectations(&com::sd::Runtime::GetInstance());
    }
    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();
    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;
};

// clang-format off
/// @page SkeletonIntfTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Check that OfferService for Skeleton exists.                                                         Trait that OfferService exists and it is true.
///
///     2     Check that StopOfferService for Skeleton exists.                                                     Trait that StopOfferService exists and it is true.
/// ========= ================================================================================================== ==================================================================================
///
/// @endverbatim
/// @}
// clang-format on
//@ID{[SWS_CM_EXT_00101_1]}
namespace offer
{
TEST_F(SkeletonIntf_CT, OfferService)
{
    using OfferServiceTrait = function_traits<decltype(&ISimpleServiceSkeleton::OfferService)>;
    EXPECT_TRUE((is_same_v<OfferServiceTrait::return_type, ara::core::Result<void>>));

    using OfferServiceTrait2 = function_traits<decltype(&IpcSimpleServiceSkeleton::OfferService)>;
    EXPECT_TRUE((is_same_v<OfferServiceTrait2::return_type, ara::core::Result<void>>));
}

TEST_F(SkeletonIntf_CT, StopOfferService)
{
    using StopOfferServiceTrait = function_traits<decltype(&ISimpleServiceSkeleton::StopOfferService)>;
    EXPECT_TRUE((is_same_v<StopOfferServiceTrait::return_type, void>));

    using StopOfferServiceTrait2 = function_traits<decltype(&IpcSimpleServiceSkeleton::StopOfferService)>;
    EXPECT_TRUE((is_same_v<StopOfferServiceTrait2::return_type, void>));
}
} // namespace offer

// clang-format off
/// @page SkeletonIntfTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Create Skeletons with InstanceIDs and all possible Method Call Processing Modes.                     The Skeleton Constructor throws an error if the Service has E2E protected methods and
///                                                                                                                MethodCallProcessingMode is kEvent
///                                                                                                                The Skeleton Constructor does not throw any exception if the parameters fit to the configuration.
///                                                                                                                The Skeleton Constructor throws an exception if an illegal configuration is detected.
///
///     2     Create Skeleton with InstanceSpecifiers.                                                             ResolveInstanceIDs() returns an error at step 1.
///                                                                                                                Skeleton can be created with the InstanceSpecifier at step 2.
///                                                                                                                The std::runtime_error is thrown at step 3.
///                                                                                                                ResolveInstanceIDs return Instance IDs for an InstanceSpecifier successfully at step 4.
///                                                                                                                The std::runtime_error is thrown at step 5.
///                                                                                                                Skeleton can be created with the InstanceSpecifier at step 6,7,8,9,10,11.
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Call ResolveInstanceIDs before the SpecifierMapping is initialized
///     2. Create skeleton with an InstanceSpecifier mapping to one instance ID.
///     3. Create skeleton with an InstanceSpecifier mapping two instance IDs.
///     4. Call ResolveInstanceIDs an InstanceSpecifier mapping two instance IDs.
///     5. Create skeleton with an unknown InstanceSpecifier.
///     6. Create skeleton with an InstanceSpecifier for port 1 of component 1 under a composition.
///     7. Create skeleton with an InstanceSpecifier for port 2 of component 1 under a composition.
///     8. Create skeleton with an InstanceSpecifier for the port of component 2 under a composition.
///     9. Create skeleton with an InstanceSpecifier for port 1 of component 1 under a nested composition.
///     10. Create skeleton with an InstanceSpecifier for port 2 of component 1 under a nested composition.
///     11. Create skeleton with an InstanceSpecifier for the port of component 2 under a nested composition.
///
/// @endverbatim
/// @}
// clang-format on
//@ID{[SWS_CM_EXT_00152_1, SWS_CM_EXT_10452_1, SWS_CM_EXT_10590_1]}
//@ID{[SWS_CM_EXT_00130_1, SWS_CM_EXT_00198_1, SWS_CM_EXT_10467_2]}

namespace construction
{
TEST_F(SkeletonIntf_CT, SkeletonConstructionInstanceIdProcessingMode)
{
    // InstanceIdentifier 20 is the Service Instance with E2E protected method
    EXPECT_THROW(SkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:20")), ara::com::ComException)
        << "Because default Processing Mode is kEvent.";
    EXPECT_THROW(SkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:20"),
                                       ara::com::MethodCallProcessingMode::kEvent),
                 ara::com::ComException);

    // InstanceIdentifier 21 is the Service Instance without E2E protected methods
    EXPECT_NO_THROW(
        SkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:21"), ara::com::MethodCallProcessingMode::kEvent));
    EXPECT_NO_THROW(
        SkeletonImpl skeletonl(ara::com::InstanceIdentifier("SOMEIP:20"), ara::com::MethodCallProcessingMode::kPoll));
    EXPECT_NO_THROW(SkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:20"),
                                          ara::com::MethodCallProcessingMode::kEventSingleThread));

    // Invalid MethodCallProcessingMode
    EXPECT_THROW(SkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:20"),
                                       static_cast<ara::com::MethodCallProcessingMode>(3)),
                 ara::com::ComException)
        << "Because 3 is not a valid enumeration value.";

    // InstanceIdentifier 20 is the Service Instance with E2E protected method
    EXPECT_THROW(SkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:20")), ara::com::ComException)
        << "Because default Processing Mode is kEvent.";
    EXPECT_THROW(SkeletonImpl skeleton(ara::com::InstanceIdentifier("SOMEIP:20"),
                                       ara::com::MethodCallProcessingMode::kEvent),
                 ara::com::ComException);
}

TEST_F(SkeletonIntf_CT, IPC_SkeletonConstructionInstanceId_ProcessingMode)
{
    EXPECT_NO_THROW(SkeletonImplIpcSimpleService skeleton(ara::com::InstanceIdentifier("IPC:1"),
                                                          ara::com::MethodCallProcessingMode::kEvent));
    EXPECT_NO_THROW(SkeletonImplIpcSimpleService skeletonl(ara::com::InstanceIdentifier("IPC:1"),
                                                           ara::com::MethodCallProcessingMode::kPoll));
    EXPECT_NO_THROW(SkeletonImplIpcSimpleService skeleton(ara::com::InstanceIdentifier("IPC:1"),
                                                          ara::com::MethodCallProcessingMode::kEventSingleThread));
    EXPECT_THROW(SkeletonImplIpcSimpleService skeleton(ara::com::InstanceIdentifier("IPC:2"),
                                                       ara::com::MethodCallProcessingMode::kEvent),
                 std::runtime_error);
    // This should never happen.
    EXPECT_THROW(SkeletonImplIpcSimpleService skeleton(ara::com::InstanceIdentifier("SOMEIP:1"),
                                                       ara::com::MethodCallProcessingMode::kEvent),
                 std::runtime_error);
}

TEST_F(SkeletonIntf_CT, SOMEIP_SkeletonConstructionInstanceSpecifier)
{
    ara::core::InstanceSpecifier instanceSpecIMethods("app1/Skeleton_CT_RootSwComponent/pp_app1_IMethods");
    ara::core::InstanceSpecifier instanceSpecISimpleService("app1/Skeleton_CT_RootSwComponent/pp_app1_ISimpleService");
    ara::com::InstanceIdentifier expectedInstanceIdentifierISimpleService("SOMEIP:20:65533");

    // ResolveInstanceIDs() returns Ok
    ara::core::Result<ara::com::InstanceIdentifierContainer> result1 = ara::com::runtime::ResolveInstanceIDs(
        instanceSpecIMethods);
    ASSERT_TRUE(result1.HasValue());
    std::cout << result1.Value().front().ToString() << std::endl;

    ara::core::Result<ara::com::InstanceIdentifierContainer> result2 = ara::com::runtime::ResolveInstanceIDs(
        instanceSpecISimpleService);
    ASSERT_TRUE(result2.HasValue());
    std::cout << result2.Value().front().ToString() << std::endl;

    auto registerSkeletonLamda = [&](const com::config::ProvidedInstance& instance) {
        EXPECT_EQ(static_cast<com::config::VariantIndex>(instance.index()), com::config::VariantIndex::kSomeip);
        auto providedInstance = *(instance.get<const com::config::someip::ProvidedServiceInstance*>());
        EXPECT_EQ(providedInstance->instanceId(), expectedInstanceIdentifierISimpleService.getInstanceId());
        return Result<void>::FromValue();
    };

    // Check that a Skeleton is created with the correct instance identifier.
    EXPECT_CALL(com::sd::Runtime::GetInstance(), registerSkeleton(_)).WillOnce(registerSkeletonLamda);
    EXPECT_NO_THROW(
        SkeletonImplSimpleService l_skeleton(instanceSpecISimpleService, ara::com::MethodCallProcessingMode::kPoll));

    // A Runtime Error is expected because two instance IDs are mapped to the instanceSpecIMethods. This is not supported.
    EXPECT_THROW(SkeletonImpl l_skeleton(instanceSpecIMethods, ara::com::MethodCallProcessingMode::kEvent),
                 std::runtime_error);

    ara::core::Result<ara::com::InstanceIdentifierContainer> result = ara::com::runtime::ResolveInstanceIDs(
        instanceSpecIMethods);
    EXPECT_TRUE(result.HasValue());
    auto values = result.Value();
    EXPECT_TRUE(values[0] == InstanceIdentifier("SOMEIP:20:1") && values[1] == InstanceIdentifier("SOMEIP:21:1"));

    EXPECT_THROW(SkeletonImpl l_skeleton(ara::core::InstanceSpecifier("foo"),
                                         ara::com::MethodCallProcessingMode::kEvent),
                 std::runtime_error);
}

TEST_F(SkeletonIntf_CT, IPC_SkeletonConstructionInstanceSpecifier)
{
    ara::core::InstanceSpecifier instanceSpecIpcSimpleService(
        "app1/Skeleton_CT_RootSwComponent/pp_app1_IpcSimpleService");
    ara::com::InstanceIdentifier expectedInstanceIdentifierIpcSimpleService("IPC:1:1");

    // ResolveInstanceIDs() returns Ok
    ara::core::Result<ara::com::InstanceIdentifierContainer> result = ara::com::runtime::ResolveInstanceIDs(
        instanceSpecIpcSimpleService);
    ASSERT_TRUE(result.HasValue());
    std::cout << result.Value().front().ToString() << std::endl;

    auto registerSkeletonLamda = [&](const com::config::ProvidedInstance& instance) {
        EXPECT_EQ(static_cast<com::config::VariantIndex>(instance.index()), com::config::VariantIndex::kIpc);
        auto providedInstance = *(instance.get<const com::config::ipc::ProvidedServiceInstance*>());
        EXPECT_EQ(providedInstance->instanceId(), expectedInstanceIdentifierIpcSimpleService.getInstanceId());
        return Result<void>::FromValue();
    };

    // Check that a Skeleton is created with the correct instance identifier.
    EXPECT_CALL(com::sd::Runtime::GetInstance(), registerSkeleton(_)).WillOnce(registerSkeletonLamda);
    EXPECT_NO_THROW(SkeletonImplIpcSimpleService l_skeleton(instanceSpecIpcSimpleService,
                                                            ara::com::MethodCallProcessingMode::kPoll));
}
} // namespace construction

// clang-format off
/// @page SkeletonIntfTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Check the API signature of a generated Fire and Forget method.                                       The method's name corresponds to the service manifest's short name "Method1" of the ClientServerOperation and has a void return type
///                                                                                                                The method's name corresponds to the service manifest's short name "Method2" of the ClientServerOperation and has a void return type and two argument inputs
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     Check the signature of the Skeleton's F&F method "Method1" and "Method2"
///
/// @endverbatim
/// @}
// clang-format on
// @ID{[SWS_CM_EXT_90434_1]}
namespace methodfireandforget
{
TEST_F(SkeletonIntf_CT, MethodApiFireAndForget)
{
    // check that the generated class is abstract
    EXPECT_TRUE(std::is_abstract<IMethodsSkeleton>::value);

    // Check fire and forget void input function signature
    using Method1Traits = function_traits<decltype(&IMethodsSkeleton::Method1)>;
    EXPECT_EQ(Method1Traits().NArgs, 0);
    EXPECT_TRUE((is_same_v<Method1Traits::return_type, void>));

    // Check fire and forget with multiple inputs function signature
    // NOTE: the function signature does not match the one described in SWS_CM_EXT_90434_1.
    // See https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/42062
    // NOTE 2: Seems that decltype is removing the const qualifiers, so that is why we are verifying against uint32_t
    // and int16_t.
    using Method2Traits = function_traits<decltype(&IMethodsSkeleton::Method2)>;
    EXPECT_EQ(Method2Traits().NArgs, 2);
    EXPECT_TRUE((is_same_v<Method2Traits::return_type, void>));
    EXPECT_TRUE((is_same_v<Method2Traits::arg<0>::type, uint32_t>));
    EXPECT_TRUE((is_same_v<Method2Traits::arg<1>::type, int16_t>));
}
} // namespace methodfireandforget

// clang-format off
/// @page SkeletonIntfTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Test that the generated provided instance has default values.                                       Exactly 1 provided instance exists with 0 as instance id.
///                                                                                                               The instance is not null.
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Get the service interface configuration from the generated file.
///
/// @endverbatim
/// @}
// clang-format on
namespace implicit_config
{
TEST_F(SkeletonIntf_CT, ImplicitServiceElements)
{
    // Provided instance with 1 deployment and default instance id 0
    auto& providedInstance = com::testing::ct::skeleton::skeleton::GetISimpleServiceProvidedImplicitServiceInstances();
    auto providedInstancesSize = sizeof(providedInstance) / sizeof(::com::config::implicit::ProvidedServiceInstance);
    ASSERT_EQ(providedInstancesSize, 1);
    EXPECT_EQ(providedInstance.instanceId(), 0);
    EXPECT_EQ(providedInstance.deployment(), &com::testing::ct::skeleton::GetISimpleServiceServiceIntfCfg());
}
} // namespace implicit_config
} // namespace skeleton
} // namespace ct
} // namespace testing
} // namespace com
