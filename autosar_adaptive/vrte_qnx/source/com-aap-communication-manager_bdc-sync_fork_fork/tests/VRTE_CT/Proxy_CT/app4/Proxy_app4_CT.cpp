//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// © 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file      Proxy_app4_CT.cpp
/// @brief     This component test case is to verify the behaviour of the proxy class: forwarding the parameters to pipc.
//==============================================================================

// Mockins etc.
// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM
#include "ClientFlatConfig.cpp"

// Unit(s) under Test
#define private public
#define protected public
// #include "binding_pipc/EventSubscriber.hpp"
#include "com/testing/ct/proxy/iproxyct_proxy.h"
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
#define MQ_APP_NAME "/proxy_ct4"

using namespace ::testing;

/// @brief Proxy Custom Parameter Component Test
///
/// @page CT_ProxyCustomParameters_app4
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProxyCustomParameters_CT
///     :id: TS_CT_ProxyCustomParameters_app4
///     :status: accepted
///     :tests: SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON, SC_COM_ARA_COM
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
///     .. doxygenpage:: CT_ProxyCustomParameters_app4_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class Proxy_ApplicationComposition_CT : public ::testing::Test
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
    }

    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;
};

// clang-format off
/// @page CT_ProxyCustomParameters_app4_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Call ResolveInstanceIDs with a specifier.                                                            The result of ResolveInstanceIDs returns the correct ID (13) at step 1.
///                                                                                                                The result of ResolveInstanceIDs returns an error at step 2.
///                                                                                                                The result of ResolveInstanceIDs returns the correct ID (14) at step 3.
///                                                                                                                The result of ResolveInstanceIDs returns an error at step 4.
///                                                                                                                The result of ResolveInstanceIDs returns the correct ID (15) at step 5.
///                                                                                                                The result of ResolveInstanceIDs returns the correct ID (14) at step 6.
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Call ResolveInstanceIDs with a specifier for port 1 of component 1 under a composition.
///     2. Call ResolveInstanceIDs with a specifier for port 2 of component 1 under a composition.
///     3. Call ResolveInstanceIDs with a specifier for the port of component 2 under a composition.
///     4. Call ResolveInstanceIDs with a specifier for port 1 of component 1 under a nested composition.
///     5. Call ResolveInstanceIDs with a specifier for port 2 of component 1 under a nested composition.
///     6. Call ResolveInstanceIDs with a specifier for the port of component 2 under a nested composition.
///
/// @endverbatim
/// @}
// clang-format on
namespace resolve
{
TEST_F(Proxy_ApplicationComposition_CT, TestResolveInstanceIDs)
{
    ara::com::InstanceIdentifier identifierComp1_1("SOMEIP:13:10");
    ara::com::InstanceIdentifier identifierComp1_2("SOMEIP:15:10");
    ara::com::InstanceIdentifier identifierComp2("SOMEIP:14:10");

    // Call ResolveInstanceIDs with a specifier for port 1 of component 1 under a composition(to confirm the fix for
    // DEFECT 27484)
    ara::core::InstanceSpecifier specifierComp1_1("Proxy_CT4/Proxy_CT_RootSwComponent/sw_comp_1/rp_app4_1_IProxyCT");
    auto resultComp1_1 = ara::com::runtime::ResolveInstanceIDs(specifierComp1_1);
    ASSERT_TRUE(resultComp1_1.HasValue());
    ASSERT_EQ(resultComp1_1.Value().size(), 1);
    auto valuesComp1_1 = resultComp1_1.Value();
    EXPECT_EQ(valuesComp1_1[0], identifierComp1_1);

    // Call ResolveInstanceIDs with a specifier for port 2 of component 1 under a composition(to confirm the fix for
    // DEFECT 27484)
    ara::core::InstanceSpecifier specifierComp1_2("Proxy_CT4/Proxy_CT_RootSwComponent/sw_comp_1/rp_app4_2_IProxyCT");
    auto resultComp1_2 = ara::com::runtime::ResolveInstanceIDs(specifierComp1_2);
    ASSERT_TRUE(resultComp1_2.CheckError(ara::com::ComErrc::kInstanceIDCouldNotBeResolved));

    // Call ResolveInstanceIDs with a specifier for the port of component 2 under a composition(to confirm the fix for
    // DEFECT 27484)
    ara::core::InstanceSpecifier specifierComp2("Proxy_CT4/Proxy_CT_RootSwComponent/sw_comp_2/rp_app5_IProxyCT");
    auto resultComp2 = ara::com::runtime::ResolveInstanceIDs(specifierComp2);
    ASSERT_TRUE(resultComp2.HasValue());
    ASSERT_EQ(resultComp2.Value().size(), 1);
    auto valuesComp2 = resultComp2.Value();
    EXPECT_EQ(valuesComp2[0], identifierComp2);

    // Call ResolveInstanceIDs with a specifier for port 1 of component 1 under a nested composition(to confirm the fix
    // for DEFECT 27484)
    ara::core::InstanceSpecifier specifierNestedComp1_1(
        "Proxy_CT4/Proxy_CT_RootSwComponent/sw_comp_3/sw_comp_1/rp_app4_1_IProxyCT");
    auto resultNestedComp1_1 = ara::com::runtime::ResolveInstanceIDs(specifierNestedComp1_1);
    ASSERT_TRUE(resultNestedComp1_1.CheckError(ara::com::ComErrc::kInstanceIDCouldNotBeResolved));

    // Call ResolveInstanceIDs with a specifier for port 2 of component 1 under a nested composition(to confirm the fix
    // for DEFECT 27484)
    ara::core::InstanceSpecifier specifierNestedComp1_2(
        "Proxy_CT4/Proxy_CT_RootSwComponent/sw_comp_3/sw_comp_1/rp_app4_2_IProxyCT");
    auto resultNestedComp1_2 = ara::com::runtime::ResolveInstanceIDs(specifierNestedComp1_2);
    ASSERT_TRUE(resultNestedComp1_2.HasValue());
    ASSERT_EQ(resultNestedComp1_2.Value().size(), 1);
    auto valuesNestedComp1_2 = resultNestedComp1_2.Value();
    EXPECT_EQ(valuesNestedComp1_2[0], identifierComp1_2);

    // Call ResolveInstanceIDs with a specifier for the port of component 2 under a nested composition(to confirm the
    // fix for DEFECT 27484)
    ara::core::InstanceSpecifier specifierNestedComp2(
        "Proxy_CT4/Proxy_CT_RootSwComponent/sw_comp_3/sw_comp_2/rp_app5_IProxyCT");
    auto resultNestedComp2 = ara::com::runtime::ResolveInstanceIDs(specifierNestedComp2);
    ASSERT_TRUE(resultNestedComp2.HasValue());
    ASSERT_EQ(resultNestedComp2.Value().size(), 1);
    auto valuesNestedComp2 = resultNestedComp2.Value();
    EXPECT_EQ(valuesNestedComp2[0], identifierComp2);
}
} // namespace resolve
} // namespace proxy
} // namespace ct
} // namespace testing
} // namespace com
