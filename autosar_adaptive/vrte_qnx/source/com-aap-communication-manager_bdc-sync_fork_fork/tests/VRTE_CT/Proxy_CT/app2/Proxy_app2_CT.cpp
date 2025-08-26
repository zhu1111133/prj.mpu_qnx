//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <cstdint>
#define STDOUT_MAX_LOG_LEVEL 4
// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM
#include "mockins/com/sd/GatewayClient.hpp"
#define private public
#include "ClientFlatConfig.cpp"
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
#define MQ_APP_NAME "/proxy_ct2"
using namespace com::testing::ct::proxy::proxy;
using namespace ::testing;

/// @brief Proxy Component Test
///
/// @page CT_ProxyIntf_app2
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_ProxyIntf
///     :id: TS_CT_ProxyIntf_app2
///     :status: accepted
///     :tests: SWS_CM_EXT_00622_1, SWS_CM_EXT_10452_1, SWS_CM_EXT_00623, SWS_CM_EXT_10590_1, SWS_CM_EXT_00110,
///             SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SC_COM_SERVICE_DEPLOYMENT,
///             SC_COM_ARA_COM
///     :tags: test_req_based
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of the proxy functions.
///
///     **Test Design**
///
///         Test that Proxy functions are working correctly.
///
///         FMEA_REF: 5_Failures_Mitigation
///                   Function 3: Finding an IPC service instance.
///                   Failure: Configuration Error
///                   Description: - Instance specifier does not map to instance id.
///
///     .. doxygenpage:: CT_ProxyIntf_app2_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}
class CT_ProxyIntf_App2 : public ::testing::Test
{
public:
    CT_ProxyIntf_App2()
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return(MQ_APP_NAME));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), setConnectionThreadPoolSize).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getSdSocket).WillRepeatedly(ReturnRef(sdSocket));
        EXPECT_CALL(com::sd::Runtime::GetInstance().someIpClient_, doUnregistration()).WillRepeatedly(Return());
    }

    ~CT_ProxyIntf_App2()
    {
        Mock::VerifyAndClearExpectations(&pipc::sd::Runtime::GetInstance());
    }

    pipc::network::Socket sdSocket;
};

// clang-format off
/// @page CT_ProxyIntf_app2_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Call ResolveInstanceIDs with a specifier.                                                            The result of ResolveInstanceIDs returns an error at step 1.
///                                                                                                                The result of ResolveInstanceIDs returns the correct ID (20) at step 2.
///                                                                                                                The result of ResolveInstanceIDs returns the correct IDs (20 & 21) at step 3.
///                                                                                                                The result of ResolveInstanceIDs returns the correct ID (13) at step 4.
///                                                                                                                The result of ResolveInstanceIDs returns the correct ID (15) at step 5.
///                                                                                                                The result of ResolveInstanceIDs returns the correct ID (14) at step 6.
///                                                                                                                The result of ResolveInstanceIDs returns the correct ID (13) at step 7.
///                                                                                                                The result of ResolveInstanceIDs returns the correct ID (15) at step 8.
///                                                                                                                The result of ResolveInstanceIDs returns the correct ID (14) at step 9.
/// ========= ================================================================================================== ==================================================================================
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
/// @endverbatim
/// @}
// clang-format on
//@ID{[SWS_CM_EXT_10452_1]}
namespace resolve
{
TEST_F(CT_ProxyIntf_App2, TestResolveInstanceIDs)
{
    // Call ResolveInstanceIDs with specifier mapping to Multiple IDs
    ara::core::InstanceSpecifier specifierM("Proxy_CT2/Proxy_CT2_RootSwComponent/rp_app2_IProxyCT");
    ara::com::InstanceIdentifier identifierM1("SOMEIP:20:10");
    ara::com::InstanceIdentifier identifierM2("SOMEIP:21:10");

    auto resultM = ara::com::runtime::ResolveInstanceIDs(specifierM);
    EXPECT_TRUE(resultM.HasValue());
    EXPECT_EQ(resultM.Value().size(), 2);
    auto valuesM = resultM.Value();
    EXPECT_EQ(valuesM[0], identifierM1);
    EXPECT_EQ(valuesM[1], identifierM2);

    // Call ResolveInstanceIDs with invalid specifier
    ara::core::InstanceSpecifier specifier0("Proxy_CT/Proxy_CT_RootSwComponent/rp_app1_IProxyCT");
    auto result0 = ara::com::runtime::ResolveInstanceIDs(specifier0);
    EXPECT_FALSE(result0.HasValue());
}
} // namespace resolve

// clang-format off
/// @page CT_ProxyIntf_app2_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Call FindService with instance specifier.                                                            Expect that runtime::findservice is called with that specifier.
///                                                                                                                Expect that Proxy::Findservice will return a com domain error code.
///
///     2     Call StartFindService with instance specifier.                                                       Expect that runtime::startFindservice is called with that specifier.
///                                                                                                                Expect that Proxy::startFindservice will return a com domain error code.
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Call StartFindService/findService with a valid instance specifier as an argument.
///     2. Call StartFindService/findService with an invalid instance specifier as an argument.
///
///     Note: It relates to the FMEA function 3: Finding an IPC service instance.
/// @endverbatim
/// @}
// clang-format on
//@ID{[SWS_CM_EXT_00622_1, SWS_CM_EXT_00623, SWS_CM_EXT_10452_1, SWS_CM_EXT_10590_1, SWS_CM_EXT_00110]}
namespace services
{
TEST_F(CT_ProxyIntf_App2, TestFindServiceWithInstanceSpecifier)
{
    // Set up the input.
    ara::core::InstanceSpecifier validSpecifier("Proxy_CT2/Proxy_CT2_RootSwComponent/rp_app2_IProxyCT");
    ara::core::InstanceSpecifier invalidSpecifier("Proxy_CT/Proxy_CT_RootSwComponent/rp_app1_IProxyCT");

    // Set up the expected output.
    com::config::VersionedServiceId expectedVersionedServiceID{10U, 1U};
    com::sd::RequiredVersionedInstanceIdContainer expectedVersionedInstanceIDContainerM1{
        {20U, com::config::NO_MINOR_VERSION, true}};
    com::sd::RequiredVersionedInstanceIdContainer expectedVersionedInstanceIDContainerM2{
        {21U, com::config::NO_MINOR_VERSION, true}};

    com::ServiceHandle handlerM1Result(DeploymentType::SOME_IP, 20U, 10U, com::config::NO_MINOR_VERSION);
    com::ServiceHandle handlerM2Result(DeploymentType::SOME_IP, 21U, 10U, com::config::NO_MINOR_VERSION);
    EXPECT_CALL(com::sd::Runtime::GetInstance().someIpClient_,
                findService(expectedVersionedServiceID, expectedVersionedInstanceIDContainerM1))
        .WillOnce(Return(Result<ServiceHandleContainer>::FromValue({{handlerM1Result}})));
    EXPECT_CALL(com::sd::Runtime::GetInstance().someIpClient_,
                findService(expectedVersionedServiceID, expectedVersionedInstanceIDContainerM2))
        .WillOnce(Return(Result<ServiceHandleContainer>::FromValue({{handlerM2Result}})));

    // Call Proxy::FindService with a valid specifier.
    auto serviceHandlesResultValid = IProxyCTProxy::FindService(validSpecifier);
    EXPECT_TRUE(serviceHandlesResultValid.HasValue());
    EXPECT_EQ(serviceHandlesResultValid.Value().size(), 2);

    // Call Proxy::FindService with an invalid specifier
    auto serviceHandlesResultInvalid = IProxyCTProxy::FindService(invalidSpecifier);
    EXPECT_EQ(serviceHandlesResultInvalid.Error(), ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
}

TEST_F(CT_ProxyIntf_App2, TestStartFindServiceWithInstanceSpecifier)
{
    // Set up the input.
    ara::core::InstanceSpecifier validSpecifier("Proxy_CT2/Proxy_CT2_RootSwComponent/rp_app2_IProxyCT");
    ara::core::InstanceSpecifier invalidSpecifier("Proxy_CT/Proxy_CT_RootSwComponent/rp_app1_IProxyCT");
    ara::com::FindServiceHandler<IProxyCTProxy::HandleType> handler;

    // Set up the expected output.
    com::config::VersionedServiceId expectedVersionedServiceID{10U, 1U};
    com::sd::RequiredVersionedInstanceIdContainer
        expectedVersionedInstanceIDContainer{{20U, com::config::NO_MINOR_VERSION, true},
                                             {21U, com::config::NO_MINOR_VERSION, true}};

    // Compare the results when the StartFindService Method is called
    EXPECT_CALL(com::sd::Runtime::GetInstance().someIpClient_, startFindService(_, _, _))
        .WillOnce([&](auto, auto versionedServiceID, auto versionedInstanceIDContainer) {
            EXPECT_EQ(versionedServiceID, expectedVersionedServiceID);
            EXPECT_EQ(versionedInstanceIDContainer, expectedVersionedInstanceIDContainer);
            return Result<com::sd::FindServiceId>::FromValue();
        });

    // Call Proxy::StartFindService with a valid specifier.
    auto serviceHandlesResultValid = IProxyCTProxy::StartFindService(handler, validSpecifier);

    // Call Proxy::StartFindService with an invalid specifier
    auto serviceHandlesResultInvalid = IProxyCTProxy::StartFindService(handler, invalidSpecifier);
    EXPECT_EQ(serviceHandlesResultInvalid.Error(), ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
}
} // namespace services
} // namespace testing
} // namespace templates
} // namespace com
