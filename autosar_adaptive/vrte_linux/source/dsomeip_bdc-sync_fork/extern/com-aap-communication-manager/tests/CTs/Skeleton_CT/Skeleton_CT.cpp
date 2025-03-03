// Mockins etc.
// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Stubs
#include "stubs/ara/runtime.h"
#include "stubs/com/binding_pipc/EventPublisherSerialized.hpp"
#include "stubs/com/binding_pipc/MethodServerFireForget.hpp"
#include "stubs/com/binding_pipc/MethodServerFireForgetSerialized.hpp"

// ... COM Mockins
#include "mockins/com/sd/Runtime.hpp"

// Unit(s) under Test
#include "com/testing/ct/skeleton/imethods_skeleton.cpp"
#include "com/testing/ct/skeleton/isimpleservice_skeleton.cpp"

// Other includes
#include "gtest/gtest.h"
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
#define MQ_APP_NAME "/Skeleton_CT"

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

    void TestMethod(void) override
    {
    }
};

/// @defgroup CT_SkeletonIntf_tests Skeleton Templates tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonIntf_CT
///     :id: TS_CT_SkeletonIntf
///     :status: accepted
///     :tests: SWS_CM_00101, SWS_CM_00111, SWS_CM_00130, SWS_CM_00152,
///             SWS_CM_00198, SWS_CM_10452, SWS_CM_10590, SWS_CM_90434, SWS_CM_90465,
///             SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR
///
///         **Test Design**
///             Test that Skeletons can be constructed with InstanceIDs and InstanceSpecifiers.
///
///         .. doxygengroup:: CT_SkeletonIntf_Test_Cases
///             :project: VRTE
/// @endverbatim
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
    }

    ~SkeletonIntf_CT()
    {
        // Clear expectations from singleton, so failing EXPECT_CALLs are mapped correctly
        Mock::VerifyAndClearExpectations(&com::sd::Runtime::GetInstance());
    }
    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();
};

/// @addtogroup CT_SkeletonIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that OfferService for Skeleton exists.**
///
/// **Test Steps**
///     1. Trait that OfferService exists
///
/// **Expected Result:**
///     1. true
///
/// @endverbatim
//@ID{[SWS_CM_00101]}
TEST_F(SkeletonIntf_CT, OfferService)
{
    using OfferServiceTrait = function_traits<decltype(&ISimpleServiceSkeleton::OfferService)>;
    EXPECT_TRUE((is_same_v<OfferServiceTrait::return_type, ara::core::Result<void>>));
}

/// @addtogroup CT_SkeletonIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that StopOfferService for Skeleton exists.**
///
/// **Test Steps**
///     1. Trait that StopOfferService exists
///
/// **Expected Result:**
///     1. true
///
/// @endverbatim
//@ID{[SWS_CM_00111]}
TEST_F(SkeletonIntf_CT, StopOfferService)
{
    using StopOfferServiceTrait = function_traits<decltype(&ISimpleServiceSkeleton::StopOfferService)>;
    EXPECT_TRUE((is_same_v<StopOfferServiceTrait::return_type, void>));
}

/// @addtogroup CT_SkeletonIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create Skeletons with InstanceIDs and all possible Method Call Processing Modes**
///
/// **Expected Result:**
///     1. The Skeleton Constructor throws an error if the Service has E2E protected methods and
///        MethodCallProcessingMode is kEvent
///     2. The Skeleton Constructor does not throw any exception if the parameters fit to the configuration.
///     3. The Skeleton Constructor throws an exception if an illegal configuration is detected.
///
/// @endverbatim
//@ID{[SWS_CM_00130, SWS_CM_00198]}
TEST_F(SkeletonIntf_CT, SkeletonConstructionInstanceIdProcessingMode)
{
    // InstanceIdentifier 20 is the Service Instance with E2E protected method
    EXPECT_THROW(SkeletonImpl skeleton(ara::com::InstanceIdentifier("20")), ara::com::ComException)
        << "Because default Processing Mode is kEvent.";
    EXPECT_THROW(SkeletonImpl skeleton(ara::com::InstanceIdentifier("20"), ara::com::MethodCallProcessingMode::kEvent),
                 ara::com::ComException);

    // InstanceIdentifier 21 is the Service Instance without E2E protected methods
    EXPECT_NO_THROW(
        SkeletonImpl skeleton(ara::com::InstanceIdentifier("21"), ara::com::MethodCallProcessingMode::kEvent));
    EXPECT_NO_THROW(
        SkeletonImpl skeletonl(ara::com::InstanceIdentifier("20"), ara::com::MethodCallProcessingMode::kPoll));
    EXPECT_NO_THROW(SkeletonImpl skeleton(ara::com::InstanceIdentifier("20"),
                                          ara::com::MethodCallProcessingMode::kEventSingleThread));

    // Invalid MethodCallProcessingMode
    EXPECT_THROW(SkeletonImpl skeleton(ara::com::InstanceIdentifier("20"),
                                       static_cast<ara::com::MethodCallProcessingMode>(3)),
                 ara::com::ComException)
        << "Because 3 is not a valid enumeration value.";
}

/// @addtogroup CT_SkeletonIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create Skeleton with InstanceSpecifiers**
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
/// **Expected Result:**
///     1. ResolveInstanceIDs() returns an error at step 1.
///     2. Skeleton can be created with the InstanceSpecifier at step 2.
///     3. The std::runtime_error is thrown at step 3.
///     4. ResolveInstanceIDs return Instance IDs for an InstanceSpecifier successfully at step 4.
///     5. The std::runtime_error is thrown at step 5.
///     6. Skeleton can be created with the InstanceSpecifier at step 6,7,8,9,10,11.
///
/// @endverbatim
//@ID{[SWS_CM_00152, SWS_CM_10452, SWS_CM_10590]}
TEST_F(SkeletonIntf_CT, SkeletonConstructionInstanceSpecifier)
{
    ara::core::InstanceSpecifier instanceSpecIMethods("Skeleton_CT/Skeleton_CT_RootSwComponent/app1/pp_app1_IMethods");
    ara::core::InstanceSpecifier instanceSpecISimpleService(
        "Skeleton_CT/Skeleton_CT_RootSwComponent/app1/pp_app1_ISimpleService");
    ara::com::InstanceIdentifier expectedInstanceIdentifierISimpleService("20");

    // ResolveInstanceIDs() returns an error before the SpecifierMapping is initialized
    ara::core::Result<ara::com::InstanceIdentifierContainer> result = ara::com::runtime::ResolveInstanceIDs(
        instanceSpecIMethods);
    ASSERT_FALSE(result.HasValue());
    auto error = result.Error();
    EXPECT_EQ(error, ara::com::ComErrc::kInstanceIDCouldNotBeResolved);

    // Check that a Skeleton is created with the correct instance identifier.
    EXPECT_CALL(com::sd::Runtime::GetInstance(), registerSkeleton(expectedInstanceIdentifierISimpleService, _)).Times(1);
    EXPECT_NO_THROW(
        SkeletonImplSimpleService l_skeleton(instanceSpecISimpleService, ara::com::MethodCallProcessingMode::kPoll));

    // The std::runtime_error is expected because two instance IDs are mapped to the instanceSpecIMethods. This is not supported.
    EXPECT_THROW(SkeletonImpl l_skeleton(instanceSpecIMethods, ara::com::MethodCallProcessingMode::kEvent),
                 std::runtime_error);

    result = ara::com::runtime::ResolveInstanceIDs(instanceSpecIMethods);
    ASSERT_TRUE(result.HasValue());
    auto values = result.Value();
    ASSERT_EQ(values.size(), 2);
    EXPECT_TRUE(values[0] == InstanceIdentifier("20") && values[1] == InstanceIdentifier("21"));

    // When the skeleton is created with an unknown InstanceSpecifier, the std::runtime_error is thrown.
    EXPECT_THROW(SkeletonImpl l_skeleton(ara::core::InstanceSpecifier("foo"),
                                         ara::com::MethodCallProcessingMode::kEvent),
                 std::runtime_error);

    ara::com::InstanceIdentifier identifierComp1_1("23");
    ara::com::InstanceIdentifier identifierComp1_2("25");
    ara::com::InstanceIdentifier identifierComp2("24");

    // Check an InstanceSpecifier for port 1 of component 1 under a composition(to confirm the fix for DEFECT 27484)
    ara::core::InstanceSpecifier specifierComp1_1(
        "Skeleton_CT3/Skeleton_CT_RootSwComponent/comp/sw_comp_1/app3/pp_app3_IMethods");
    EXPECT_CALL(com::sd::Runtime::GetInstance(), registerSkeleton(identifierComp1_1, _)).Times(1);
    EXPECT_NO_THROW(SkeletonImpl l_skeleton(specifierComp1_1, ara::com::MethodCallProcessingMode::kPoll));

    // Check an InstanceSpecifier for port 2 of component 1 under a composition(to confirm the fix for DEFECT 27484)
    ara::core::InstanceSpecifier specifierComp1_2(
        "Skeleton_CT3/Skeleton_CT_RootSwComponent/comp/sw_comp_1/app3/pp_app3_ISimpleService");
    EXPECT_CALL(com::sd::Runtime::GetInstance(), registerSkeleton(identifierComp1_2, _)).Times(1);
    EXPECT_NO_THROW(
        SkeletonImplSimpleService l_skeleton(specifierComp1_2, ara::com::MethodCallProcessingMode::kPoll));

    // Check an InstanceSpecifier for the port of component 2 under a composition(to confirm the fix for DEFECT 27484)
    ara::core::InstanceSpecifier specifierComp2(
        "Skeleton_CT3/Skeleton_CT_RootSwComponent/comp/sw_comp_2/app4/pp_app4_IMethods");
    EXPECT_CALL(com::sd::Runtime::GetInstance(), registerSkeleton(identifierComp2, _)).Times(1);
    EXPECT_NO_THROW(SkeletonImpl l_skeleton(specifierComp2, ara::com::MethodCallProcessingMode::kPoll));

    // Check an InstanceSpecifier for port 1 of component 1 under a nested composition(to confirm the fix for DEFECT 27484)
    ara::core::InstanceSpecifier specifierNestedComp1_1(
        "Skeleton_CT3/Skeleton_CT_RootSwComponent/comp/sw_comp_3/comp2/sw_comp_1/app3/pp_app3_IMethods");
    EXPECT_CALL(com::sd::Runtime::GetInstance(), registerSkeleton(identifierComp1_1, _)).Times(1);
    EXPECT_NO_THROW(SkeletonImpl l_skeleton(specifierNestedComp1_1, ara::com::MethodCallProcessingMode::kPoll));

    // Check an InstanceSpecifier for port 2 of component 1 under a nested composition(to confirm the fix for DEFECT 27484)
    ara::core::InstanceSpecifier specifierNestedComp1_2(
        "Skeleton_CT3/Skeleton_CT_RootSwComponent/comp/sw_comp_3/comp2/sw_comp_1/app3/pp_app3_ISimpleService");
    EXPECT_CALL(com::sd::Runtime::GetInstance(), registerSkeleton(identifierComp1_2, _)).Times(1);
    EXPECT_NO_THROW(
        SkeletonImplSimpleService l_skeleton(specifierNestedComp1_2, ara::com::MethodCallProcessingMode::kPoll));

    // Check an InstanceSpecifier for the port of component 2 under nested a composition(to confirm the fix for DEFECT 27484)
    ara::core::InstanceSpecifier specifierNestedComp2(
        "Skeleton_CT3/Skeleton_CT_RootSwComponent/comp/sw_comp_3/comp2/sw_comp_2/app4/pp_app4_IMethods");
    EXPECT_CALL(com::sd::Runtime::GetInstance(), registerSkeleton(identifierComp2, _)).Times(1);
    EXPECT_NO_THROW(SkeletonImpl l_skeleton(specifierNestedComp2, ara::com::MethodCallProcessingMode::kPoll));
}

/// @addtogroup CT_SkeletonIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the API signature of a generated Fire and Forget method**
///
/// Check the signature of the Skeleton's F&F method "Method1" and "Method2".
///
/// **Expected Result:**
///     1. The method's name corresponds to the service manifest's short name "Method1" of the ClientServerOperation
///     and has a void return type
///     2. The method's name corresponds to the service manifest's short name "Method2" of the ClientServerOperation
///     and has a void return type and two argument inputs
///
/// @endverbatim
// @ID{[SWS_CM_90434]}
TEST_F(SkeletonIntf_CT, MethodApiFireAndForget)
{
    // check that the generated class is abstract
    EXPECT_TRUE(std::is_abstract<IMethodsSkeleton>::value);

    // Check fire and forget void input function signature
    using Method1Traits = function_traits<decltype(&IMethodsSkeleton::Method1)>;
    EXPECT_EQ(Method1Traits().NArgs, 0);
    EXPECT_TRUE((is_same_v<Method1Traits::return_type, void>));

    // Check fire and forget with multiple inputs function signature
    // NOTE: the function signature does not match the one described in SWS_CM_90434.
    // See https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/42062
    // NOTE 2: Seems that decltype is removing the const qualifiers, so that is why we are verifying against uint32_t
    // and int16_t.
    using Method2Traits = function_traits<decltype(&IMethodsSkeleton::Method2)>;
    EXPECT_EQ(Method2Traits().NArgs, 2);
    EXPECT_TRUE((is_same_v<Method2Traits::return_type, void>));
    EXPECT_TRUE((is_same_v<Method2Traits::arg<0>::type, uint32_t>));
    EXPECT_TRUE((is_same_v<Method2Traits::arg<1>::type, int16_t>));
}
} // namespace skeleton
} // namespace ct
} // namespace testing
} // namespace com
