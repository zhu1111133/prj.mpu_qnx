//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file      Skeleton_CT_InstanceSpecifierConstruction.cpp
/// @brief     This component test case is to verify the behaviour of skeleton class.
//==============================================================================

// Mockins etc.
// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Stubs
// #include "stubs/com/binding_pipc/EventPublisherSerialized.hpp"
// #include "stubs/com/binding_pipc/MethodServerFireForget.hpp"
// #include "stubs/com/binding_pipc/MethodServerFireForgetSerialized.hpp"

// ... COM Mockins
#include "mockins/com/sd/Runtime.hpp"

// Unit(s) under Test
#include "ClientFlatConfig.cpp"
#include "com/testing/ct/skeleton/imethods_skeleton.cpp"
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
#define MQ_APP_NAME "/processnestedcomp"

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
/// @page CT_SkeletonIntfInstanceSpecifierContruction
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonIntf_ApplicationComposition_CT
///     :id: TS_CT_SkeletonIntf_ApplicationComposition
///     :status: accepted
///     :tests: SWS_CM_EXT_00101_1, SWS_CM_EXT_00111_1, SWS_CM_EXT_00130_1, SWS_CM_EXT_00152_1,
///             SWS_CM_EXT_00198_1, SWS_CM_EXT_10452_1, SWS_CM_EXT_10590_1, SWS_CM_EXT_90434_1, SWS_CM_EXT_90465_1,
///             SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SC_COM_SERVICE_DEPLOYMENT, SC_COM_ARA_COM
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
///     .. doxygenpage:: SkeletonIntfApplicationCompositionTestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class SkeletonIntf_ApplicationComposition_CT : public ::testing::Test
{
public:
    SkeletonIntf_ApplicationComposition_CT()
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

    ~SkeletonIntf_ApplicationComposition_CT()
    {
        // Clear expectations from singleton, so failing EXPECT_CALLs are mapped correctly
        Mock::VerifyAndClearExpectations(&com::sd::Runtime::GetInstance());
    }
    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();
    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;
};

// clang-format off
/// @page SkeletonIntfApplicationCompositionTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Create Skeleton with InstanceSpecifiers.                                                             Skeleton can be created with the InstanceSpecifier at step 2,3,5,6.
///                                                                                                                Skeleton cannot be created at step 1,4 due to missing configured specifier.
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Create skeleton with an InstanceSpecifier for port 1 of component 1 under a composition.
///     2. Create skeleton with an InstanceSpecifier for port 2 of component 1 under a composition.
///     3. Create skeleton with an InstanceSpecifier for the port of component 2 under a composition.
///     4. Create skeleton with an InstanceSpecifier for port 1 of component 1 under a nested composition.
///     5. Create skeleton with an InstanceSpecifier for port 2 of component 1 under a nested composition.
///     6. Create skeleton with an InstanceSpecifier for the port of component 2 under a nested composition.
///
/// @endverbatim
/// @}
// clang-format on
//@ID{[SWS_CM_EXT_00152_1, SWS_CM_EXT_10452_1, SWS_CM_EXT_10590_1]}
//@ID{[SWS_CM_EXT_00130_1, SWS_CM_EXT_00198_1]}

namespace construction
{
TEST_F(SkeletonIntf_ApplicationComposition_CT, SOMEIP_SkeletonConstructionInstanceSpecifier)
{
    ara::com::InstanceIdentifier identifierComp1_1("SOMEIP:23:1");
    ara::com::InstanceIdentifier identifierComp1_2("SOMEIP:25:65533");
    ara::com::InstanceIdentifier identifierComp2("SOMEIP:24:1");

    // Check an InstanceSpecifier for port 1 of component 1 under a invalid composition
    ara::core::InstanceSpecifier specifierComp1_1(
        "execNestedComp/Skeleton_CT_RootSwComponent/sw_comp_1/pp_app3_IMethods");
    EXPECT_THROW(SkeletonImpl l_skeleton(specifierComp1_1, ara::com::MethodCallProcessingMode::kPoll),
                 std::runtime_error);

    // Check that an Instance container for a skeleton cannot contain more than one InstanceSpecifier.
    EXPECT_THROW(SkeletonImpl l_skeleton(InstanceIdentifierContainer{identifierComp1_1, identifierComp1_2},
                                         ara::com::MethodCallProcessingMode::kPoll),
                 std::runtime_error);

    // Check an InstanceSpecifier for port 2 of component 1 under a composition(to confirm the fix for DEFECT 27484)
    ara::core::InstanceSpecifier specifierComp1_2(
        "execNestedComp/Skeleton_CT_RootSwComponent/sw_comp_1/pp_app3_ISimpleService");
    EXPECT_CALL(com::sd::Runtime::GetInstance(), registerSkeleton(_))
        .WillOnce([&](const com::config::ProvidedInstance& instance) {
            EXPECT_EQ(static_cast<com::config::VariantIndex>(instance.index()), com::config::VariantIndex::kSomeip);
            auto providedInstance = *(instance.get<const com::config::someip::ProvidedServiceInstance*>());
            EXPECT_EQ(providedInstance->instanceId(), identifierComp1_2.getInstanceId());
            // EXPECT_EQ(providedInstance->serviceId(), identifierComp1_2.getServiceId());
            return Result<void>::FromValue();
        });
    EXPECT_NO_THROW(SkeletonImplSimpleService l_skeleton(specifierComp1_2, ara::com::MethodCallProcessingMode::kPoll));

    // Check an InstanceSpecifier for port 1 of component 1 under a nested composition(to confirm the fix for DEFECT 27484)
    ara::core::InstanceSpecifier specifierNestedComp1_1(
        "execNestedComp/Skeleton_CT_RootSwComponent/sw_comp_3/sw_comp_1/pp_app3_IMethods");
    EXPECT_CALL(com::sd::Runtime::GetInstance(), registerSkeleton(_))
        .WillOnce([&](const com::config::ProvidedInstance& instance) {
            EXPECT_EQ(static_cast<com::config::VariantIndex>(instance.index()), com::config::VariantIndex::kSomeip);
            auto providedInstance = *(instance.get<const com::config::someip::ProvidedServiceInstance*>());
            EXPECT_EQ(providedInstance->instanceId(), identifierComp1_1.getInstanceId());
            return Result<void>::FromValue();
        });
    EXPECT_NO_THROW(SkeletonImpl l_skeleton(specifierNestedComp1_1, ara::com::MethodCallProcessingMode::kPoll));

    // Check an InstanceSpecifier for port 2 of component 1 under a nested invalid composition
    ara::core::InstanceSpecifier specifierNestedComp1_2(
        "execNestedComp/Skeleton_CT_RootSwComponent/sw_comp_3/sw_comp_1/pp_app3_ISimpleService");
    EXPECT_THROW(SkeletonImplSimpleService l_skeleton(specifierNestedComp1_2, ara::com::MethodCallProcessingMode::kPoll),
                 std::runtime_error);

    // Check an InstanceSpecifier for the port of component 2 under a composition(to confirm the fix for DEFECT 27484)
    ara::core::InstanceSpecifier specifierComp2(
        "execNestedComp/Skeleton_CT_RootSwComponent/sw_comp_2/pp_app4_IMethods");
    EXPECT_CALL(com::sd::Runtime::GetInstance(), registerSkeleton(_))
        .WillOnce([&](const com::config::ProvidedInstance& instance) {
            EXPECT_EQ(static_cast<com::config::VariantIndex>(instance.index()), com::config::VariantIndex::kSomeip);
            auto providedInstance = *(instance.get<const com::config::someip::ProvidedServiceInstance*>());
            EXPECT_EQ(providedInstance->instanceId(), identifierComp2.getInstanceId());
            return Result<void>::FromValue();
        });
    EXPECT_NO_THROW(SkeletonImpl l_skeleton(specifierComp2, ara::com::MethodCallProcessingMode::kPoll));

    // Check an InstanceSpecifier for the port of component 2 under nested a composition(to confirm the fix for DEFECT 27484)
    ara::core::InstanceSpecifier specifierNestedComp2(
        "execNestedComp/Skeleton_CT_RootSwComponent/sw_comp_3/sw_comp_2/pp_app4_IMethods");
    EXPECT_CALL(com::sd::Runtime::GetInstance(), registerSkeleton(_))
        .WillOnce([&](const com::config::ProvidedInstance& instance) {
            EXPECT_EQ(static_cast<com::config::VariantIndex>(instance.index()), com::config::VariantIndex::kSomeip);
            auto providedInstance = *(instance.get<const com::config::someip::ProvidedServiceInstance*>());
            EXPECT_EQ(providedInstance->instanceId(), identifierComp2.getInstanceId());
            return Result<void>::FromValue();
        });
    EXPECT_NO_THROW(SkeletonImpl l_skeleton(specifierNestedComp2, ara::com::MethodCallProcessingMode::kPoll));
}
} // namespace construction
} // namespace skeleton
} // namespace ct
} // namespace testing
} // namespace com
