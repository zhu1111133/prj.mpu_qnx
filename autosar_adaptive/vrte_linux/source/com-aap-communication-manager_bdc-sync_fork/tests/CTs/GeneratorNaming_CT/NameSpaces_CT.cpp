//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================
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

///
/// @defgroup CT_NameSpace_Test Namespace tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: NameSpaces_CT
///     :id: TS_NameSpaces
///     :status: accepted
///     :tests: SWS_CM_01005, SWS_CM_01006, SWS_CM_01007, SWS_CM_01008, SWS_CM_01009, SWS_CM_01015, SWS_CM_01018,
///             SWS_CM_01031
///
///         **Test Design**
///             checking namespaces of multiple classes.
///
///         .. doxygengroup:: CT_NameSpaces_Test_Cases
///             :project: VRTE
/// @endverbatim
class NameSpaces_CT : public ::testing::Test
{
public:
    void SetUp() override
    {
        SetDeploymentType(testidentifier, ara::com::DeploymentType::SOME_IP);
    }
    ara::com::InstanceIdentifier testidentifier{"1207"};

    void TearDown() override
    {
    }
};

/// @addtogroup CT_NameSpaces_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check Namespace Classes**
///
/// **Test Steps**
///
///     1. Check the existence of the proxy & skeleton namespaces
///     2. Check that class with the ServiceInterface.shortname exists in the correct namespace
///     3. Check namespaces of a class (e.g. InstanceIdentifier) in types.h header file
///     4. Check that classes with the same name but in different namespaces are usable (IPC check)
///
/// **Expected Result:**
///
///     1. proxy and skeleton Classes exist in the correct namespace
///     2. ServiceInterface.shortname Class exist in the correct namespace
///     3. InstanceIdentifier Class exist in the correct namespace
///     4. Classes are different and are usable (ServiceId uniqueness - IPC check)
///
/// @endverbatim
//@ID{[SWS_CM_01005]}
//@ID{[SWS_CM_01006]}
//@ID{[SWS_CM_01007]}
//@ID{[SWS_CM_01008]}
//@ID{[SWS_CM_01018]}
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

/// @addtogroup CT_NameSpaces_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check Namespace Classes**
///
/// **Test Steps**
///
///     1. Check the existence of the event, method & field namespaces in proxy & skeleton
///
/// **Expected Result:**
///
///     1. Classes exist in that namespace (in proxy and skeleton)
///
/// @endverbatim
//@ID{[SWS_CM_01009]}
//@ID{[SWS_CM_01015]}
//@ID{[SWS_CM_01031]}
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
} // namespace testing
} // namespace templates
} // namespace com
