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
#include "com/testing/ct/proxy/ipcproxyct_proxy.cpp"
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
#define MQ_APP_NAME "/proxy_ct"
using namespace com::testing::ct::proxy::proxy;
using namespace ::testing;

/// @brief Proxy Component Test
///
/// @page CT_ProxyIntf_app1
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_ProxyIntf
///     :id: TS_CT_ProxyIntf_app1
///     :status: accepted
///     :tests: SWS_CM_EXT_00110, SWS_CM_EXT_00111, SWS_CM_EXT_00131_1, SWS_CM_EXT_00202, SWS_CM_EXT_00204,
///             SWS_CM_EXT_00220, SWS_CM_EXT_00503, SWS_CM_EXT_00504, SWS_CM_EXT_00622_1, SWS_CM_EXT_00623,
///             SWS_CM_EXT_90435_1, SWS_CM_EXT_10452_1, SWS_CM_EXT_10590_1, SWS_CM_EXT_00312, SC_COM_GEN_SERVICE_IF,
///             PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SC_COM_SERVICE_DEPLOYMENT, SC_COM_ARA_COM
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
///                   Function 4: Finding a some/ip S2S service instance.
///                   Failure: Configuration Error
///                   Description: - Instance specifier does not map to instance id.
///
///     .. doxygenpage:: CT_ProxyIntf_app1_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class CT_ProxyIntf_App1 : public ::testing::Test
{
public:
    CT_ProxyIntf_App1()
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return(MQ_APP_NAME));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getSdSocket).WillRepeatedly(ReturnRef(sdSocket));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), setConnectionThreadPoolSize).Times(AnyNumber());
        EXPECT_CALL(com::sd::Runtime::GetInstance().someIpClient_, doUnregistration()).WillRepeatedly(Return());
        EXPECT_CALL(com::sd::Runtime::GetInstance().explicitIpcClient_, doUnregistration()).WillRepeatedly(Return());
    }

    ~CT_ProxyIntf_App1()
    {
        Mock::VerifyAndClearExpectations(&pipc::sd::Runtime::GetInstance());
    }

    pipc::network::Socket sdSocket;
};

// clang-format off
/// @page CT_ProxyIntf_app1_TestCases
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
TEST_F(CT_ProxyIntf_App1, SOMEIP_TestResolveInstanceIDs)
{
    // Call ResolveInstanceIDs with specifier mapping to 1 ID
    ara::core::InstanceSpecifier specifier1("Proxy_CT/Proxy_CT_RootSwComponent/rp_app1_IProxyCT");
    ara::com::InstanceIdentifier identifier1("SOMEIP:11:10");

    auto result1 = ara::com::runtime::ResolveInstanceIDs(specifier1);
    EXPECT_TRUE(result1.HasValue());
    EXPECT_EQ(result1.Value().size(), 1);
    std::cout << "value " << result1.Value().front().ToString() << std::endl;
    EXPECT_EQ(result1.Value().front(), identifier1);

    // Call ResolveInstanceIDs with invalid specifier
    ara::core::InstanceSpecifier specifierInvalid("Proxy_CT2/Proxy_CT2_RootSwComponent/rp_app2_IProxyCT");
    auto result2 = ara::com::runtime::ResolveInstanceIDs(specifierInvalid);
    EXPECT_FALSE(result2.HasValue());
}

/// @page CT_ProxyIntf_app1_TestCases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ResolveInstanceIDs IPC**
///
/// **Test Steps**
///     1. Call ResolveInstanceIDs using specifier with 1 to 1 mapping.
///     2. Call ResolveInstanceIDs using specifier that doesn't belong to this process.
///
///     Note: It relates to the FMEA function 4: Finding a some/ip S2S service instance.
///
/// **Expected Result:**
///     1. The result of ResolveInstanceIDs returns the correct ID (1).
///     2. The result of ResolveInstanceIDs returns kInstanceIDCouldNotBeResolved.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10452_1]}
TEST_F(CT_ProxyIntf_App1, IPC_TestResolveInstanceIDs)
{
    // Call ResolveInstanceIDs with specifier mapping to 1 ID
    ara::core::InstanceSpecifier specifier1("Proxy_CT/Proxy_CT_RootSwComponent/rp_app1_IpcProxyCT");
    ara::com::InstanceIdentifier identifier1("IPC:1:1");

    auto result1 = ara::com::runtime::ResolveInstanceIDs(specifier1);
    EXPECT_TRUE(result1.HasValue());
    EXPECT_EQ(result1.Value().size(), 1);
    EXPECT_EQ(result1.Value().front(), identifier1);

    // Call ResolveInstanceIDs with invalid specifier
    ara::core::InstanceSpecifier specifierInvalid("Proxy_CT/Proxy_CT_RootSwComponent/rp_app1_IpcProxyCTCrash");
    auto result2 = ara::com::runtime::ResolveInstanceIDs(specifierInvalid);
    EXPECT_FALSE(result2.HasValue());
}
} // namespace resolve

// clang-format off
/// @page CT_ProxyIntf_app1_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Check that the signatures of API functions are as expected.                                          The proxy is constructable with a const IProxyCTProxy::HandleType &.
///                                                                                                                Function signatures are correct.
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Check the signature of the proxy Constructor.
///     2. Check the signature of operator() for void fire and forget inputs.
///     3. Check the signature of operator() for multi fire and forget inputs.
///
/// @endverbatim
/// @}
// clang-format on
//@ID{[SWS_CM_EXT_00131_1, SWS_CM_EXT_90435_1, SWS_CM_EXT_00312]}
namespace apisignature
{
TEST_F(CT_ProxyIntf_App1, API_Signature)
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
} // namespace apisignature

// clang-format off
/// @page CT_ProxyIntf_app1_TestCases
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
///
///     3     Call FindService with instance identifier.                                                           Expect that runtime::findservice is called with that identifier.
///                                                                                                                Expect that Proxy::Findservice will return a handle / com domain error code.
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Call StartFindService/FindService with a valid instance specifier as an argument.
///     2. Call StartFindService/FindService with an invalid instance specifier as an argument.
///     3. Call FindService with an instance identifier as an argument.
///
/// @endverbatim
/// @}
/// @ID{[SWS_CM_EXT_00110, SWS_CM_EXT_00111, SWS_CM_EXT_00202, SWS_CM_EXT_00204, SWS_CM_EXT_00220, SWS_CM_EXT_00503, SWS_CM_EXT_00504, SWS_CM_EXT_00622_1, SWS_CM_EXT_00623, SWS_CM_EXT_10452_1, SWS_CM_EXT_10590_1, SWS_CM_EXT_00312]}
// clang-format on
namespace services
{
TEST_F(CT_ProxyIntf_App1, SOMEIP_TestFindServiceWithInstanceSpecifier)
{
    // Set up the input.
    ara::core::InstanceSpecifier validSpecifier("Proxy_CT/Proxy_CT_RootSwComponent/rp_app1_IProxyCT");
    ara::core::InstanceSpecifier invalidSpecifier("Proxy_CT2/Proxy_CT2_RootSwComponent/rp_app2_IProxyCT");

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

TEST_F(CT_ProxyIntf_App1, IPC_TestFindServiceWithInstanceSpecifier)
{
    // Set up the input.
    ara::core::InstanceSpecifier validSpecifier("Proxy_CT/Proxy_CT_RootSwComponent/rp_app1_IpcProxyCT");
    ara::core::InstanceSpecifier invalidSpecifier("Proxy_CT2/Proxy_CT2_RootSwComponent/rp_app2_IpcProxyCT");

    // Set up the expected output.
    com::config::VersionedServiceId expectedVersionedServiceID{1U, 1U};
    ara::core::Vector<config::RequiredVersionedInstanceId> expectedVersionedInstanceIDContainer{
        {1U, com::config::NO_MINOR_VERSION, false}};

    // Compare the results when the FindService Method is called with valid specifier.
    EXPECT_CALL(com::sd::Runtime::GetInstance().explicitIpcClient_,
                findService(expectedVersionedServiceID, expectedVersionedInstanceIDContainer))
        .Times(1)
        .WillOnce(Return(Result<ServiceHandleContainer>::FromValue()));

    // Call Proxy::FindService with a valid specifier.
    auto serviceHandlesResultValid = IpcProxyCTProxy::FindService(validSpecifier);

    // Call Proxy::FindService with an invalid specifier
    auto serviceHandlesResultInvalid = IpcProxyCTProxy::FindService(invalidSpecifier);
    EXPECT_EQ(serviceHandlesResultInvalid.Error(), ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
}

TEST_F(CT_ProxyIntf_App1, SOMEIP_TestStartFindServiceWithInstanceSpecifierAndStop)
{
    // Set up the input.
    ara::core::InstanceSpecifier validSpecifier("Proxy_CT/Proxy_CT_RootSwComponent/rp_app1_IProxyCT");
    ara::core::InstanceSpecifier invalidSpecifier("Proxy_CT2/Proxy_CT2_RootSwComponent/rp_app2_IProxyCT");
    ara::com::FindServiceHandler<IProxyCTProxy::HandleType> handler;

    // Set up the expected output.
    com::config::VersionedServiceId expectedVersionedServiceID{10U, 1U};
    ara::core::Vector<config::RequiredVersionedInstanceId> expectedVersionedInstanceIDContainer{
        {11U, com::config::NO_MINOR_VERSION, false}};

    // Compare the results when the StartFindService Method is called
    EXPECT_CALL(com::sd::Runtime::GetInstance().someIpClient_,
                startFindService(_, expectedVersionedServiceID, expectedVersionedInstanceIDContainer))
        .Times(1)
        .WillOnce(Return(ara::core::Result<com::sd::FindServiceId>::FromValue()));

    // Call Proxy::StartFindService with a valid specifier.
    auto serviceHandlesResultValid = IProxyCTProxy::StartFindService(handler, validSpecifier);

    // Call Proxy::StartFindService with an invalid specifier
    auto serviceHandlesResultInvalid = IProxyCTProxy::StartFindService(handler, invalidSpecifier);
    EXPECT_EQ(serviceHandlesResultInvalid.Error(), ara::com::ComErrc::kInstanceIDCouldNotBeResolved);

    EXPECT_CALL(com::sd::Runtime::GetInstance().someIpClient_, stopFindService(_)).Times(1);
    IProxyCTProxy::StopFindService(serviceHandlesResultValid.Value());
}

TEST_F(CT_ProxyIntf_App1, IPC_TestStartFindServiceWithInstanceSpecifierAndStop)
{
    // Set up the input.
    ara::core::InstanceSpecifier validSpecifier("Proxy_CT/Proxy_CT_RootSwComponent/rp_app1_IpcProxyCT");
    ara::core::InstanceSpecifier invalidSpecifier("Proxy_CT2/Proxy_CT2_RootSwComponent/rp_app2_IProxyCT");
    ara::com::FindServiceHandler<IpcProxyCTProxy::HandleType> handler;
    ara::com::InstanceIdentifier validInstanceId("ipc:1:1");

    // Set up the expected output.
    com::config::VersionedServiceId expectedVersionedServiceID{1U, 1U};
    ara::core::Vector<config::RequiredVersionedInstanceId> expectedVersionedInstanceIDContainer{
        {1U, com::config::NO_MINOR_VERSION, false}};

    // Compare the results when the StartFindService Method is called
    EXPECT_CALL(com::sd::Runtime::GetInstance().explicitIpcClient_,
                startFindService(_, expectedVersionedServiceID, expectedVersionedInstanceIDContainer))
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<com::sd::FindServiceId>::FromValue()));

    // Call Proxy::StartFindService with a valid specifier.
    auto serviceHandlesResultValidCore = IpcProxyCTProxy::StartFindService(handler, validSpecifier);
    auto serviceHandlesResultValidCom  = IpcProxyCTProxy::StartFindService(handler, validInstanceId);

    // Call Proxy::StartFindService with an invalid specifier
    auto serviceHandlesResultInvalidCore = IpcProxyCTProxy::StartFindService(handler, invalidSpecifier);
    EXPECT_EQ(serviceHandlesResultInvalidCore.Error(), ara::com::ComErrc::kInstanceIDCouldNotBeResolved);

    EXPECT_CALL(com::sd::Runtime::GetInstance().explicitIpcClient_, stopFindService(_)).Times(1);
    IpcProxyCTProxy::StopFindService(serviceHandlesResultValidCore.Value());
    EXPECT_CALL(com::sd::Runtime::GetInstance().explicitIpcClient_, stopFindService(_)).Times(1);
    IpcProxyCTProxy::StopFindService(serviceHandlesResultValidCom.Value());
}

TEST_F(CT_ProxyIntf_App1, IPC_TestFindServiceWithInstanceIdentifier)
{
    // Set up the input.
    ara::com::InstanceIdentifier instanceId("ipc:1:1");

    // Set up the expected output.
    com::config::VersionedServiceId expectedVersionedServiceID{1U, 1U};
    ara::core::Vector<config::RequiredVersionedInstanceId> expectedVersionedInstanceIDContainer{
        {1U, com::config::NO_MINOR_VERSION, false}};

    // Set up 3 expect calls on ipc client.
    EXPECT_CALL(com::sd::Runtime::GetInstance().explicitIpcClient_,
                findService(expectedVersionedServiceID, expectedVersionedInstanceIDContainer))
        .WillOnce(Return(Result<ServiceHandleContainer>::FromValue()))
        .WillOnce(Return(Result<ServiceHandleContainer>::FromError(ComErrc::kInstanceIDCouldNotBeResolved)))
        .WillOnce(Return(Result<ServiceHandleContainer>::FromError(ComErrc::kNetworkBindingFailure)));

    // Call Proxy::FindService and expect result.
    auto serviceHandlesResultValid = IpcProxyCTProxy::FindService(instanceId);
    EXPECT_TRUE(serviceHandlesResultValid.HasValue());

    // Call Proxy::FindService and expect an error.
    serviceHandlesResultValid = IpcProxyCTProxy::FindService(instanceId);
    EXPECT_TRUE(serviceHandlesResultValid.CheckError(ComErrc::kInstanceIDCouldNotBeResolved));

    // Call Proxy::FindService and expect an error.
    serviceHandlesResultValid = IpcProxyCTProxy::FindService(instanceId);
    EXPECT_TRUE(serviceHandlesResultValid.CheckError(ComErrc::kNetworkBindingFailure));
}

TEST_F(CT_ProxyIntf_App1, Implicit_TestFindServiceWithInstanceIdentifier)
{
    // Set up the input.
    ara::com::InstanceIdentifier instanceId("implicit:3");

    // Set up the expected output.
    uint64_t serviceId = ::com::utils::HashFnv1a64("com.testing.ct.proxy.IpcProxyCT");
    com::config::VersionedServiceId expectedVersionedServiceID{serviceId, 1U};
    ara::core::Vector<config::RequiredVersionedInstanceId> expectedVersionedInstanceIDContainer{{3U, 0U, false}};

    // Set up expect call on implicit ipc client based on the instance identifier type.
    EXPECT_CALL(com::sd::Runtime::GetInstance().implicitIpcClient_,
                findService(expectedVersionedServiceID, expectedVersionedInstanceIDContainer))
        .WillOnce(Return(Result<ServiceHandleContainer>::FromValue()));

    // Call Proxy::FindService and expect result.
    auto serviceHandlesResultValid = IpcProxyCTProxy::FindService(instanceId);
    EXPECT_TRUE(serviceHandlesResultValid.HasValue());
}
} // namespace services

// clang-format off
/// @page CT_ProxyIntf_app1_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Test that the generated required instance has default values.                                        Exactly 1 required instance exists with 0 as instance id.
///                                                                                                                The instance is not null.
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
TEST_F(CT_ProxyIntf_App1, ImplicitServiceElements)
{
    // Required instance with 1 deployment and default instance id 0
    auto& requiredInstance     = com::testing::ct::proxy::proxy::GetIpcProxyCTRequiredImplicitServiceInstances();
    auto requiredInstancesSize = sizeof(requiredInstance) / sizeof(::com::config::implicit::RequiredServiceInstance);
    ASSERT_EQ(requiredInstancesSize, 1);
    EXPECT_EQ(requiredInstance.instanceId(), 0);
    EXPECT_EQ(requiredInstance.deployment(), &com::testing::ct::proxy::GetIpcProxyCTServiceIntfCfg());
}
} // namespace implicit_config
} // namespace testing
} // namespace templates
} // namespace com
