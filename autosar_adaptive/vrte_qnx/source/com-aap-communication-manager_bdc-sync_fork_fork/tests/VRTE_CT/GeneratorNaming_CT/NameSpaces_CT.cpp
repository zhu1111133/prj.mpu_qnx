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
/// @file      NameSpaces_CT.cpp
/// @brief     This component test case is to verify the correctness of the vrte-fs generated namespaces.
//==============================================================================

// Below line enables logging for this test app
//#define STDOUT_MAX_LOG_LEVEL 6 //verbose

#include "com/testing/ct/namespacecheck/verifynamespace_proxy.h"
#include "com/testing/ct/namespacecheck/verifynamespace_skeleton.h"
#include "com/testing/ct/naming/uppercamelcaseservice_proxy.h"
#include "com/testing/ct/naming/uppercamelcaseservice_skeleton.h"
#include "com/testing/ct/naming/verifynamespace_proxy.h"
#include "com/testing/ct/naming/verifynamespace_skeleton.h"

#include "gtest/gtest.h"
#include <experimental/type_traits>
#include <type_traits>

namespace com
{
namespace templates
{
namespace testing
{
using namespace com::testing::ct::naming;

/// @brief Namespaces Files Component Test
///
/// @page CT_NameSpaces
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: NameSpaces_CT
///     :id: TS_NameSpaces
///     :status: accepted
///     :tests: SWS_CM_EXT_01005_1, SWS_CM_EXT_01006_1, SWS_CM_EXT_01007_1, SWS_CM_EXT_01008, SWS_CM_EXT_01009_1,
///             SWS_CM_EXT_01015_1, SWS_CM_EXT_01018_1, SWS_CM_EXT_01031_1, SC_COM_GEN_SERVICE_IF
///     :tags: test_req_based
///
///     **Test Scope**
///
///         This component test is focusing on the namespaces of the generated files.
///
///     **Test Design**
///
///         Checking namespaces of multiple classes.
///
///     .. doxygenpage:: CT_NameSpaces_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class NameSpaces_CT : public ::testing::Test
{
public:
    void SetUp() override
    {
        // SetDeploymentType(testidentifier, ara::com::DeploymentType::SOME_IP);
    }
    ara::com::InstanceIdentifier testidentifier{"1207"};

    void TearDown() override
    {
    }
};

// clang-format off
/// @page CT_NameSpaces_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Check Namespace Classes.                                                                              Proxy and skeleton Classes exist in the correct namespace.
///                                                                                                                 ServiceInterface.shortname Class exist in the correct namespace.
///                                                                                                                 InstanceIdentifier Class exist in the correct namespace.
///                                                                                                                 Classes are different and are usable (ServiceId uniqueness - IPC check).
///
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Check the existence of the proxy & skeleton namespaces
///     2. Check that class with the ServiceInterface.shortname exists in the correct namespace
///     3. Check namespaces of a class (e.g. InstanceIdentifier) in types.h header file
///     4. Check that classes with the same name but in different namespaces are usable (IPC check)
///
/// @endverbatim
/// @}
// clang-format on

namespace classesnamespaces
{
TEST_F(NameSpaces_CT, CheckNamespaceClasses)
{
    ASSERT_TRUE(std::is_class<com::testing::ct::naming::skeleton::VerifyNameSpaceSkeleton>::value);
    ASSERT_TRUE(std::is_class<com::testing::ct::naming::proxy::VerifyNameSpaceProxy>::value);
    ASSERT_TRUE(std::is_class<com::testing::ct::naming::VerifyNameSpace>::value);

    ASSERT_TRUE(std::is_class<com::testing::ct::namespacecheck::skeleton::VerifyNameSpaceSkeleton>::value);
    ASSERT_TRUE(std::is_class<com::testing::ct::namespacecheck::proxy::VerifyNameSpaceProxy>::value);
    ASSERT_TRUE(std::is_class<com::testing::ct::namespacecheck::VerifyNameSpace>::value);

    ASSERT_TRUE(std::is_class<ara::com::InstanceIdentifier>::value);

    // Check ServiceId uniqueness IPC
    uint64_t serviceId1 = com::testing::ct::naming::VerifyNameSpace::GetServiceIdentifier();
    uint64_t serviceId2 = com::testing::ct::namespacecheck::VerifyNameSpace::GetServiceIdentifier();
    ASSERT_TRUE(serviceId1 != serviceId2);
}
} // namespace classesnamespaces

// clang-format off
/// @page CT_NameSpaces_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Check Namespace Classes.                                                                              Classes exist in that namespace (in proxy and skeleton)
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     Check the existence of the event, method & field namespaces in proxy & skeleton
///
/// @endverbatim
/// @}
// clang-format on

namespace eventfieldmethodnamespaces
{
TEST_F(NameSpaces_CT, CheckEventMethodFieldNamespaces)
{
    // Check that events, methods and fields namespaces are correct
    ASSERT_TRUE(std::is_class<com::testing::ct::naming::proxy::events::UpperCamelCaseEvent>::value);
    ASSERT_TRUE(std::is_class<com::testing::ct::naming::proxy::methods::UpperCamelCaseMethod>::value);
    ASSERT_TRUE(std::is_class<com::testing::ct::naming::proxy::fields::UpperCamelCaseField>::value);
    ASSERT_TRUE(std::is_class<com::testing::ct::naming::skeleton::events::UpperCamelCaseEvent>::value);
    ASSERT_TRUE(
        std::is_class<com::testing::ct::naming::skeleton::methods::ExecuterClassUpperCamelCaseMethod>::value);
    ASSERT_TRUE(std::is_class<com::testing::ct::naming::skeleton::fields::UpperCamelCaseField>::value);
}
} // namespace eventfieldmethodnamespaces
} // namespace testing
} // namespace templates
} // namespace com
