#define STDOUT_MAX_LOG_LEVEL 4
// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM
#include "mockins/com/sd/GatewayClient.hpp"
#define private public
#include "Runtime.cpp"
#undef private

// Unit(s) under Test
#include "com/testing/ct/proxy/iproxyct_proxy.h"

// Other includes
#include "gmock/gmock.h"
#include "gtest/gtest.h"

// utils for API signature tests
#include "utils/type_traits_utils.hpp"

namespace com
{
namespace templates
{
namespace testing
{
#define MQ_APP_NAME "/Proxy_CT"
using namespace com::testing::ct::proxy::proxy;
using namespace ::testing;

///
/// @defgroup CT_ProxyIntf_tests Proxy Templates tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_ProxyIntf
///     :id: TS_CT_ProxyIntf
///     :status: accepted
///     :tests: SWS_CM_00131, SWS_CM_00622, SWS_CM_90435, SWS_CM_90436, SWS_CM_10452, SWS_CM_00623,
///             SWS_CM_10590,
///             SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR
///
///         **Test Design**
///             Test that Proxy functions are working correctly.
///
///         .. doxygengroup:: CT_ProxyIntf_Test_Cases
///             :project: VRTE
/// @endverbatim
class CT_ProxyIntf : public ::testing::Test
{
public:
    CT_ProxyIntf()
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return(MQ_APP_NAME));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getSdSocket).WillRepeatedly(ReturnRef(sdSocket));
        EXPECT_CALL(com::sd::Runtime::GetInstance().someIpClient_, doUnregistration()).WillRepeatedly(Return());
        EXPECT_CALL(com::sd::Runtime::GetInstance().ipcClient_, doUnregistration()).WillRepeatedly(Return());
    }
    pipc::network::Socket sdSocket;
};

/// @addtogroup CT_ProxyIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the signatures of API functions are as expected**
///
/// **Test Steps**
///     1. Check the signature of the proxy Constructor.
///     2. Check the signature of operator() for void fire and forget inputs.
///     3. Check the signature of operator() for multi fire and forget inputs.
///
/// **Expected Result:**
///     1. The proxy is constructable with a const IProxyCTProxy::HandleType &.
///     2. Function signatures are correct.
///
/// @endverbatim
//@ID{[SWS_CM_00131, SWS_CM_90435, SWS_CM_90436]}
TEST_F(CT_ProxyIntf, API_Signature)
{
    // Constructor
    EXPECT_TRUE((std::is_constructible<IProxyCTProxy, const IProxyCTProxy::HandleType&>::value));

    EXPECT_TRUE((is_same_v<decltype(IProxyCTProxy::Method1), ara::com::ProxyMethodFireForget<>>));
    EXPECT_TRUE((is_same_v<decltype(IProxyCTProxy::Method2), ara::com::ProxyMethodFireForget<uint32_t, int16_t>>));

    // Check operator()
    using OperatorVoidInput = function_traits<decltype(&decltype(IProxyCTProxy::Method1)::operator())>;
    EXPECT_EQ(OperatorVoidInput().NArgs, 0);
    EXPECT_TRUE((is_same_v<OperatorVoidInput::return_type, void>));

    using OperatorMultiInput = function_traits<decltype(&decltype(IProxyCTProxy::Method2)::operator())>;
    EXPECT_EQ(OperatorMultiInput().NArgs, 2);
    EXPECT_TRUE((is_same_v<OperatorMultiInput::return_type, void>));
    EXPECT_TRUE((is_same_v<OperatorMultiInput::arg<0>::type, uint32_t>));
    EXPECT_TRUE((is_same_v<OperatorMultiInput::arg<1>::type, int16_t>));
}

/// @addtogroup CT_ProxyIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call FindService with instance specifier**
///
/// **Test Steps**
///     1. Call FindService with a valid instance specifier as an argument.
///     2. Call FindService with an invalid instance specifier as an argument.
///
/// **Expected Result:**
///     1. Expect that runtime::findservice is called with that specifier.
///     1. Expect that Proxy::Findservice will return a com domain error code.
///
/// @endverbatim
//@ID{[SWS_CM_00622, SWS_CM_10452, SWS_CM_10590]}
TEST_F(CT_ProxyIntf, TestFindServiceWithInstanceSpecifier)
{
    // Set up the input.
    ara::core::InstanceSpecifier validSpecifier("Proxy_CT/Proxy_CT_RootSwComponent/app1/rp_app1_IProxyCT");
    ara::core::InstanceSpecifier invalidSpecifier("Proxy_CT/Proxy_CT_RootSwComponent/app3/rp_app1_IProxyCT");

    // Set up the expected output.
    com::config::VersionedServiceId expectedVersionedServiceID{10U, 1U};
    ara::core::Vector<config::RequiredVersionedInstanceId> expectedVersionedInstanceIDContainer{
        {11U, com::config::NO_MINOR_VERSION, false}};

    // Compare the results when the FindService Method is called with valid specifier.
    EXPECT_CALL(com::sd::Runtime::GetInstance().someIpClient_,
                findService(expectedVersionedServiceID, expectedVersionedInstanceIDContainer))
        .Times(1)
        .WillOnce(Return(Result<ServiceHandleContainer>::FromValue()));

    // Call Proxy::FindService with a valid specifier.
    auto serviceHandlesResultValid = IProxyCTProxy::FindService(validSpecifier);

    // Call Proxy::FindService with an invalid specifier
    auto serviceHandlesResultInvalid = IProxyCTProxy::FindService(invalidSpecifier);
    EXPECT_EQ(serviceHandlesResultInvalid.Error(), ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
}

/// @addtogroup CT_ProxyIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call StartFindService with instance specifier**
///
/// **Test Steps**
///     1. Call StartFindService with a valid instance specifier as an argument.
///     2. Call StartFindService with an invalid instance specifier as an argument.
///
/// **Expected Result:**
///     1. Expect that runtime::startFindService is called with that specifier.
///     1. Expect that Proxy::StartFindservice will return a com domain error code.
///
/// @endverbatim
//@ID{[SWS_CM_00623, SWS_CM_10452]}
TEST_F(CT_ProxyIntf, TestStartFindServiceWithInstanceSpecifier)
{
    // Set up the input.
    ara::core::InstanceSpecifier validSpecifier("Proxy_CT/Proxy_CT_RootSwComponent/app1/rp_app1_IProxyCT");
    ara::core::InstanceSpecifier invalidSpecifier("Proxy_CT/Proxy_CT_RootSwComponent/app3/rp_app1_IProxyCT");
    ara::com::FindServiceHandler<IProxyCTProxy::HandleType> handler;

    // Set up the expected output.
    com::config::VersionedServiceId expectedVersionedServiceID{10U, 1U};
    ara::core::Vector<config::RequiredVersionedInstanceId> expectedVersionedInstanceIDContainer{
        {11U, com::config::NO_MINOR_VERSION, false}};

    // Compare the results when the StartFindService Method is called
    EXPECT_CALL(com::sd::Runtime::GetInstance().someIpClient_,
                startFindService(_, expectedVersionedServiceID, expectedVersionedInstanceIDContainer))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::com::FindServiceHandle>::FromValue()));

    // Call Proxy::StartFindService with a valid specifier.
    auto serviceHandlesResultValid = IProxyCTProxy::StartFindService(handler, validSpecifier);

    // Call Proxy::StartFindService with an invalid specifier
    auto serviceHandlesResultInvalid = IProxyCTProxy::StartFindService(handler, invalidSpecifier);
    EXPECT_EQ(serviceHandlesResultInvalid.Error(), ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
}

/// @addtogroup CT_ProxyIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call ResolveInstanceIDs with a specifier**
///
/// **Test Steps**
///     1. Call ResolveInstanceIDs with a specifier with 0 mappings.
///     2. Call ResolveInstanceIDs with a specifier with 1 to 1 mapping.
///     3. Call ResolveInstanceIDs with a specifier with multiple mappings.
///     4. Call ResolveInstanceIDs with a specifier for port 1 of component 1 under a composition.
///     5. Call ResolveInstanceIDs with a specifier for port 2 of component 1 under a composition.
///     6. Call ResolveInstanceIDs with a specifier for the port of component 2 under a composition.
///     7. Call ResolveInstanceIDs with a specifier for port 1 of component 1 under a nested composition.
///     8. Call ResolveInstanceIDs with a specifier for port 2 of component 1 under a nested composition.
///     9. Call ResolveInstanceIDs with a specifier for the port of component 2 under a nested composition.
///
/// **Expected Result:**
///     1. The result of ResolveInstanceIDs returns an error at step 1.
///     2. The result of ResolveInstanceIDs returns the correct ID (20) at step 2.
///     3. The result of ResolveInstanceIDs returns the correct IDs (20 & 21) at step 3.
///     4. The result of ResolveInstanceIDs returns the correct ID (13) at step 4.
///     5. The result of ResolveInstanceIDs returns the correct ID (15) at step 5.
///     6. The result of ResolveInstanceIDs returns the correct ID (14) at step 6.
///     7. The result of ResolveInstanceIDs returns the correct ID (13) at step 7.
///     8. The result of ResolveInstanceIDs returns the correct ID (15) at step 8.
///     9. The result of ResolveInstanceIDs returns the correct ID (14) at step 9.
///
/// @endverbatim
//@ID{[SWS_CM_10452]}
TEST_F(CT_ProxyIntf, TestResolveInstanceIDs)
{
    // Call ResolveInstanceIDs with an invalid specifier
    ara::core::InstanceSpecifier specifier0("Proxy_CT/Proxy_CT_RootSwComponent/app3/rp_app1_IProxyCT");
    auto result0 = ara::com::runtime::ResolveInstanceIDs(specifier0);
    ASSERT_FALSE(result0.HasValue());
    auto error = result0.Error();
    EXPECT_EQ(error, ara::com::ComErrc::kInstanceIDCouldNotBeResolved);

    // Call ResolveInstanceIDs with a specifier mapping to 1 ID
    ara::core::InstanceSpecifier specifier1("Proxy_CT/Proxy_CT_RootSwComponent/app1/rp_app1_IProxyCT");
    ara::com::InstanceIdentifier identifier1("11");

    auto result1 = ara::com::runtime::ResolveInstanceIDs(specifier1);
    ASSERT_TRUE(result1.HasValue());
    ASSERT_EQ(result1.Value().size(), 1);
    EXPECT_EQ(result1.Value().front(), identifier1);

    // Call ResolveInstanceIDs with a specifier mapping to Multiple IDs
    ara::core::InstanceSpecifier specifierM("Proxy_CT2/Proxy_CT2_RootSwComponent/app2/rp_app2_IProxyCT");
    ara::com::InstanceIdentifier identifierM1("20");
    ara::com::InstanceIdentifier identifierM2("21");

    auto resultM = ara::com::runtime::ResolveInstanceIDs(specifierM);
    ASSERT_TRUE(resultM.HasValue());
    ASSERT_EQ(resultM.Value().size(), 2);
    auto valuesM = resultM.Value();
    EXPECT_EQ(valuesM[0], identifierM1);
    EXPECT_EQ(valuesM[1], identifierM2);

    ara::com::InstanceIdentifier identifierComp1_1("13");
    ara::com::InstanceIdentifier identifierComp1_2("15");
    ara::com::InstanceIdentifier identifierComp2("14");

    // Call ResolveInstanceIDs with a specifier for port 1 of component 1 under a composition(to confirm the fix for
    // DEFECT 27484)
    ara::core::InstanceSpecifier specifierComp1_1(
        "Proxy_CT3/Proxy_CT_RootSwComponent/comp/sw_comp_1/app3/rp_app3_1_IProxyCT");
    auto resultComp1_1 = ara::com::runtime::ResolveInstanceIDs(specifierComp1_1);
    ASSERT_TRUE(resultComp1_1.HasValue());
    ASSERT_EQ(resultComp1_1.Value().size(), 1);
    auto valuesComp1_1 = resultComp1_1.Value();
    EXPECT_EQ(valuesComp1_1[0], identifierComp1_1);

    // Call ResolveInstanceIDs with a specifier for port 2 of component 1 under a composition(to confirm the fix for
    // DEFECT 27484)
    ara::core::InstanceSpecifier specifierComp1_2(
        "Proxy_CT3/Proxy_CT_RootSwComponent/comp/sw_comp_1/app3/rp_app3_2_IProxyCT");
    auto resultComp1_2 = ara::com::runtime::ResolveInstanceIDs(specifierComp1_2);
    ASSERT_TRUE(resultComp1_2.HasValue());
    ASSERT_EQ(resultComp1_2.Value().size(), 1);
    auto valuesComp1_2 = resultComp1_2.Value();
    EXPECT_EQ(valuesComp1_2[0], identifierComp1_2);

    // Call ResolveInstanceIDs with a specifier for the port of component 2 under a composition(to confirm the fix for
    // DEFECT 27484)
    ara::core::InstanceSpecifier specifierComp2(
        "Proxy_CT3/Proxy_CT_RootSwComponent/comp/sw_comp_2/app4/rp_app4_IProxyCT");
    auto resultComp2 = ara::com::runtime::ResolveInstanceIDs(specifierComp2);
    ASSERT_TRUE(resultComp2.HasValue());
    ASSERT_EQ(resultComp2.Value().size(), 1);
    auto valuesComp2 = resultComp2.Value();
    EXPECT_EQ(valuesComp2[0], identifierComp2);

    // Call ResolveInstanceIDs with a specifier for port 1 of component 1 under a nested composition(to confirm the fix
    // for DEFECT 27484)
    ara::core::InstanceSpecifier specifierNestedComp1_1(
        "Proxy_CT3/Proxy_CT_RootSwComponent/comp/sw_comp_3/comp2/sw_comp_1/app3/rp_app3_1_IProxyCT");
    auto resultNestedComp1_1 = ara::com::runtime::ResolveInstanceIDs(specifierNestedComp1_1);
    ASSERT_TRUE(resultNestedComp1_1.HasValue());
    ASSERT_EQ(resultNestedComp1_1.Value().size(), 1);
    auto valuesNestedComp1_1 = resultNestedComp1_1.Value();
    EXPECT_EQ(valuesNestedComp1_1[0], identifierComp1_1);

    // Call ResolveInstanceIDs with a specifier for port 2 of component 1 under a nested composition(to confirm the fix
    // for DEFECT 27484)
    ara::core::InstanceSpecifier specifierNestedComp1_2(
        "Proxy_CT3/Proxy_CT_RootSwComponent/comp/sw_comp_3/comp2/sw_comp_1/app3/rp_app3_2_IProxyCT");
    auto resultNestedComp1_2 = ara::com::runtime::ResolveInstanceIDs(specifierNestedComp1_2);
    ASSERT_TRUE(resultNestedComp1_2.HasValue());
    ASSERT_EQ(resultNestedComp1_2.Value().size(), 1);
    auto valuesNestedComp1_2 = resultNestedComp1_2.Value();
    EXPECT_EQ(valuesNestedComp1_2[0], identifierComp1_2);

    // Call ResolveInstanceIDs with a specifier for the port of component 2 under a nested composition(to confirm the
    // fix for DEFECT 27484)
    ara::core::InstanceSpecifier specifierNestedComp2(
        "Proxy_CT3/Proxy_CT_RootSwComponent/comp/sw_comp_3/comp2/sw_comp_2/app4/rp_app4_IProxyCT");
    auto resultNestedComp2 = ara::com::runtime::ResolveInstanceIDs(specifierNestedComp2);
    ASSERT_TRUE(resultNestedComp2.HasValue());
    ASSERT_EQ(resultNestedComp2.Value().size(), 1);
    auto valuesNestedComp2 = resultNestedComp2.Value();
    EXPECT_EQ(valuesNestedComp2[0], identifierComp2);
}

} // namespace testing
} // namespace templates
} // namespace com
