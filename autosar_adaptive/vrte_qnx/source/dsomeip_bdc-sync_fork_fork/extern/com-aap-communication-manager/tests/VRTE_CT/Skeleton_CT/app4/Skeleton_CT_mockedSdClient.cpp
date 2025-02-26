//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins etc.
// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Mockins
#include "mockins/com/sd/GatewayClient.hpp"

#define private public
#include "Runtime.cpp"
#undef private

// Unit(s) under Test
#include "com/testing/ct/skeleton/ipcsimpleservice_skeleton.cpp"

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
#define MQ_APP_NAME "/app4"

using namespace com::testing::ct::skeleton::skeleton;
using namespace ::testing;

class SkeletonImplIpcSimpleService : public IpcSimpleServiceSkeleton
{
    using BaseClass = IpcSimpleServiceSkeleton;

public:
    using BaseClass::BaseClass;

    void simpleMethod(uint32_t) override
    {
    }
};

/// @brief Skeleton Component Test With Mocked Sd Client
///
/// @page CT_SkeletonMockedSdClient
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonWithMockedSdClient_CT
///     :id: TS_CT_SkeletonMockedSdClient
///     :status: accepted
///     :tests: SWS_CM_EXT_00204, SC_COM_ARA_COM, SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Test the resolution of instance identifiers when creating skeletons.
///
///     **Test Design**
///
///         Mock the runtime's sd clients and check that the correct one is used depending on the deployment.
///
///     .. doxygenpage:: CT_SkeletonMockedSdClient_Test_Cases
///        :project: VRTE
///
/// @endverbatim
/// @}

class SkeletonWithMockedSdClient_CT : public ::testing::Test
{
public:
    SkeletonWithMockedSdClient_CT()
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return(MQ_APP_NAME));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getSdSocket).WillRepeatedly(ReturnRef(sdSocket));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), setConnectionThreadPoolSize).Times(AnyNumber());
        com::sd::Runtime& comSdRuntime = com::sd::Runtime::GetInstance();
        EXPECT_CALL(comSdRuntime.someIpClient_, unregisterSkeleton(_, _)).WillRepeatedly(Return());
        EXPECT_CALL(comSdRuntime.implicitIpcClient_, unregisterSkeleton(_, _)).WillRepeatedly(Return());
        EXPECT_CALL(comSdRuntime.explicitIpcClient_, unregisterSkeleton(_, _)).WillRepeatedly(Return());
        EXPECT_CALL(comSdRuntime.someIpClient_, doUnregistration()).WillRepeatedly(Return());
        EXPECT_CALL(comSdRuntime.implicitIpcClient_, doUnregistration()).WillRepeatedly(Return());
        EXPECT_CALL(comSdRuntime.explicitIpcClient_, doUnregistration()).WillRepeatedly(Return());
    }

    ~SkeletonWithMockedSdClient_CT()
    {
        // Clear expectations from singleton, so failing EXPECT_CALLs are mapped correctly
        Mock::VerifyAndClearExpectations(&pipc::sd::Runtime::GetInstance());
    }

    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;
    /** @brief The mocked(-in) sdSocket. */
    pipc::network::Socket sdSocket;
};

/// @page CT_SkeletonMockedSdClient_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Resolution of Instance Identifier**
///
/// **Test Steps**
///     1. Create a skeleton with an implicit instance identifier.
///
/// **Expected Result:**
///     1. The registerSkeleton of the implicit sd client gets called with the correct instance and service id.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_00204]}
/// @}
namespace construction
{
TEST_F(SkeletonWithMockedSdClient_CT, ImplicitIpc_SkeletonConstructionInstanceId)
{
    // Set up the input.
    ara::com::InstanceIdentifier instanceId("implicit:3");

    EXPECT_CALL(com::sd::Runtime::GetInstance().implicitIpcClient_, registerSkeleton(_, _))
        .WillOnce([](auto versionedServiceId, auto versionedInstanceId) {
            EXPECT_EQ(versionedInstanceId.instanceId, 3);
            uint64_t serviceId = ::com::utils::HashFnv1a64("com.testing.ct.skeleton.IpcSimpleService");
            EXPECT_EQ(versionedServiceId.serviceId, serviceId);
            return ara::core::Result<void>::FromValue();
        });

    SkeletonImplIpcSimpleService skeleton(instanceId);
}
} // namespace construction

} // namespace skeleton
} // namespace ct
} // namespace testing
} // namespace com
