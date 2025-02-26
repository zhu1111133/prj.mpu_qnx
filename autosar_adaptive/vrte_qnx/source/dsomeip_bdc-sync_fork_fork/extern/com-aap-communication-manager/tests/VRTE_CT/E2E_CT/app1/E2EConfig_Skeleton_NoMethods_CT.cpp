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
/// @file      E2EConfig_Skeleton_NoMethods_CT.cpp
/// @brief     This component test case is to check the E2E Skeleton config for methods.
//==============================================================================

// ... PIPC
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Mockins
#include "mockins/com/sd/Runtime.hpp"

#include "gtest/gtest.h"

#define private public
#define protected public
#include "ClientFlatConfig.cpp"
#include "Profile04_Protector.hpp"
#include "Profile04m_Checker.hpp"
#include "Profile04m_Protector.hpp"
#include "Profile05_Protector.hpp"
#include "Profile06_Protector.hpp"
#include "Profile07_Protector.hpp"
#include "Profile11_Protector.hpp"
#include "ProfileDisabled_Checker.hpp"
#include "ProfileDisabled_Protector.hpp"
#include "com/testing/ct/e2e/testconfignomethodsinterface_skeleton.cpp"
#undef protected
#undef private

using namespace com::testing::ct::e2e;
using namespace ::testing;

/// @brief E2E Skeleton NoMethod Component Test
///
/// @page CT_E2EConfigSkeletonNoMethods
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2EConfigSkeletonNoMethods_CT
///     :id: TS_CT_E2EConfigSkeletonNoMethods
///     :status: accepted
///     :tests: SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Test that the E2E config is parsed correctly from the arxml files
///
///
///     **Test Design**
///
///         Testing that ::com::config::HasE2EMethods returns the same value as the configuration in arxmls
///
///     .. doxygenpage:: CT_E2EConfigSkeletonNoMethods_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}
class E2EConfigSkeletonNoMethods_CT : public ::testing::Test
{
public:
    void SetUp() override
    {
        EXPECT_CALL(runtimeInstance, registerSkeleton).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
        EXPECT_CALL(runtimeInstance, unregisterSkeleton).WillRepeatedly(Return());

        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("e2e_process"));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerProvider).WillRepeatedly(Return(pipc::ReturnCode::kOk));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterProvider).WillRepeatedly(Return());
    };

    const ara::com::InstanceIdentifier testConfigNoMethods_Instance{"SOMEIP:3"};
    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();
    pipc::transport::MsgDispatcher dispatcher;
};

// clang-format off
/// @page CT_E2EConfigSkeletonNoMethods_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== =============================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== =============================================================================================
///     1     Check ::com::config::HasE2EMethods(``providedInstance_``) return value.                                The profiles have the same values as they were configured. It does not throw an Exception.
/// ========= ================================================================================================== =============================================================================================
///
/// **Test Steps**
///     1. Construct a Skeleton with no E2E method.
///
/// @endverbatim
/// @}
// clang-format on
namespace has_e2e_methods
{
TEST_F(E2EConfigSkeletonNoMethods_CT, TestE2EConfig_hasE2EMethods)
{
    ASSERT_NO_THROW(skeleton::TestConfigNoMethodsInterfaceSkeleton(testConfigNoMethods_Instance,
                                                                   ara::com::MethodCallProcessingMode::kEvent));
}
} // namespace has_e2e_methods
