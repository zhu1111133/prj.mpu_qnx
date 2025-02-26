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
/// @file      ServiceClasses_CT.cpp
/// @brief     This component test case is to verify the correctness of the vrte-fs generated service classes files.
//==============================================================================

#include "ServiceClasses_CT.hpp"

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "com/testing/ct/naming/uppercamelcaseservice_proxy.h"
#include "com/testing/ct/naming/uppercamelcaseservice_skeleton.h"

// Created badly in the hadl. Should be corrected in the Middleware
#include "com/testing/ct/naming/lowercamelcaseservice_proxy.h"
#include "com/testing/ct/naming/lowercamelcaseservice_skeleton.h"

#include "gtest/gtest.h"
#include <type_traits>

namespace com
{
namespace templates
{
namespace testing
{
using namespace com::testing::ct::naming;

/// @brief Service Classes Files Component Test
///
/// @page CT_ServiceClasses
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ServiceClasses_CT
///     :id: TS_CT_ServiceClases
///     :status: accepted
///     :tests: SWS_CM_EXT_00002_1, SWS_CM_EXT_00003_1, SWS_CM_EXT_00004_1, SWS_CM_EXT_00005_1, SWS_CM_EXT_00006_1,
///             SWS_CM_EXT_00007_1, SWS_CM_EXT_00008_1, SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON
///     :tags: test_req_based
///
///     **Test Scope**
///
///         This component test is focusing on the generated service classes files.
///
///     **Test Design**
///
///         Testing the Service Classes generation is as defined.
///
///     .. doxygenpage:: CT_ServiceClasses_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class ServiceClasses_CT : public ::testing::Test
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
/// @page CT_ServiceClasses_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Check skeleton code has been generated as per requirements.                                          Skeleton Service naming format are as SWS_CM_00002 & namespaces as in SWS_CM_01006 & SWS_CM_01009.
///                                                                                                                Skeleton Event class existence, naming format and namespace are as SWS_CM_00003 & SWS_CM_01015.
///                                                                                                                Skeleton Field  class existence, naming format and namespace are as SWS_CM_00007 & SWS_CM_01031.
///
///     2     Check proxy code has been generated as per requirements                                              Proxy Service naming format are as SWS_CM_00004 & namespaces as in SWS_CM_01007
///                                                                                                                Proxy Event class existence, naming format and namespace are as SWS_CM_00005 & SWS_CM_01009
///                                                                                                                Proxy Method class existence, naming format and namespace are as SWS_CM_00006 & SWS_CM_01015
///                                                                                                                Proxy Field  class existence, naming format and namespace are as SWS_CM_00008 & SWS_CM_01031
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Check generated Proxy and Skeleton classes
///
/// @endverbatim
/// @}
// clang-format on
namespace classes
{
TEST_F(ServiceClasses_CT, CheckSkeletons)
{
    // UpperCamelCase Class

    // Are they classes?
    ASSERT_TRUE(std::is_class<skeleton::UpperCamelCaseServiceSkeleton>::value);
    // Check that skeleton class names defined as UpperCamelCase exist.
    ASSERT_TRUE(service_classes_helper::TypeExists<skeleton::UpperCamelCaseServiceSkeleton>::value);

    // Check that the events and fields type aliases are in UpperCamelCase
    ASSERT_TRUE(service_classes_helper::TypeExists<skeleton::events::UpperCamelCaseEvent>::value);
    ASSERT_TRUE(service_classes_helper::TypeExists<skeleton::fields::UpperCamelCaseField>::value);
    ASSERT_TRUE(service_classes_helper::TypeExists<skeleton::events::LowerCamelCaseEvent>::value);
    ASSERT_TRUE(service_classes_helper::TypeExists<skeleton::fields::LowerCamelCaseField>::value);

    // Check that the events and fields names are as passed in the config files (Unchanged upper or lower case)
    ASSERT_TRUE(service_classes_helper::ClassHasUpperCamelCaseEvent<skeleton::UpperCamelCaseServiceSkeleton>::value);
    ASSERT_TRUE(service_classes_helper::ClassHasUpperCamelCaseField<skeleton::UpperCamelCaseServiceSkeleton>::value);
    ASSERT_TRUE(service_classes_helper::ClassHaslowerCamelCaseEvent<skeleton::UpperCamelCaseServiceSkeleton>::value);
    ASSERT_TRUE(service_classes_helper::ClassHaslowerCamelCaseField<skeleton::UpperCamelCaseServiceSkeleton>::value);

    // lowerCamelCase Class

    // Are they classes?
    ASSERT_TRUE(std::is_class<skeleton::LowerCamelCaseServiceSkeleton>::value);
    // Check that skeleton class names defined as UpperCamelCase exist.
    ASSERT_TRUE(service_classes_helper::TypeExists<skeleton::LowerCamelCaseServiceSkeleton>::value);

    // Check that the events and fields names are as passed in the config files (Unchanged upper or lower case)
    ASSERT_TRUE(service_classes_helper::ClassHasUpperCamelCaseEvent<skeleton::LowerCamelCaseServiceSkeleton>::value);
    ASSERT_TRUE(service_classes_helper::ClassHasUpperCamelCaseField<skeleton::LowerCamelCaseServiceSkeleton>::value);
    ASSERT_TRUE(service_classes_helper::ClassHaslowerCamelCaseEvent<skeleton::LowerCamelCaseServiceSkeleton>::value);
    ASSERT_TRUE(service_classes_helper::ClassHaslowerCamelCaseField<skeleton::LowerCamelCaseServiceSkeleton>::value);
}

TEST_F(ServiceClasses_CT, CheckProxies)
{
    // UpperCamelCase Class
    // Are they classes?
    ASSERT_TRUE(std::is_class<proxy::UpperCamelCaseServiceProxy>::value);
    // Check that proxy class names defined as UpperCamelCase exist.
    ASSERT_TRUE(service_classes_helper::TypeExists<proxy::UpperCamelCaseServiceProxy>::value);

    // Check that the methods, events and fields type aliases are in UpperCamelCase
    ASSERT_TRUE(service_classes_helper::TypeExists<proxy::methods::LowerCamelCaseMethod>::value);
    ASSERT_TRUE(service_classes_helper::TypeExists<proxy::methods::UpperCamelCaseMethod>::value);
    ASSERT_TRUE(service_classes_helper::TypeExists<proxy::events::UpperCamelCaseEvent>::value);
    ASSERT_TRUE(service_classes_helper::TypeExists<proxy::events::LowerCamelCaseEvent>::value);
    ASSERT_TRUE(service_classes_helper::TypeExists<proxy::fields::LowerCamelCaseField>::value);
    ASSERT_TRUE(service_classes_helper::TypeExists<proxy::fields::UpperCamelCaseField>::value);

    // Check that the methods, events and fields names are as passed in the config files (Unchanged upper or lower case)
    ASSERT_TRUE(service_classes_helper::ClassHasUpperCamelCaseEvent<proxy::UpperCamelCaseServiceProxy>::value);
    ASSERT_TRUE(service_classes_helper::ClassHasUpperCamelCaseField<proxy::UpperCamelCaseServiceProxy>::value);
    ASSERT_TRUE(service_classes_helper::ClassHaslowerCamelCaseEvent<proxy::UpperCamelCaseServiceProxy>::value);
    ASSERT_TRUE(service_classes_helper::ClassHaslowerCamelCaseField<proxy::UpperCamelCaseServiceProxy>::value);
    ASSERT_TRUE(service_classes_helper::ClassHaslowerCamelCaseMethod<proxy::UpperCamelCaseServiceProxy>::value);
    ASSERT_TRUE(service_classes_helper::ClassHasUpperCamelCaseMethod<proxy::UpperCamelCaseServiceProxy>::value);

    // lowerCamelCase Class
    // Are they classes?
    ASSERT_TRUE(std::is_class<proxy::LowerCamelCaseServiceProxy>::value);
    // Check that proxy class names defined as UpperCamelCase exist.
    ASSERT_TRUE(service_classes_helper::TypeExists<proxy::LowerCamelCaseServiceProxy>::value);

    // Check that the methods, events and fields names are as passed in the config files (Unchanged upper or lower case)
    ASSERT_TRUE(service_classes_helper::ClassHaslowerCamelCaseMethod2<proxy::LowerCamelCaseServiceProxy>::value);
    ASSERT_TRUE(service_classes_helper::ClassHasUpperCamelCaseMethod2<proxy::LowerCamelCaseServiceProxy>::value);
    ASSERT_TRUE(service_classes_helper::ClassHasUpperCamelCaseEvent<proxy::LowerCamelCaseServiceProxy>::value);
    ASSERT_TRUE(service_classes_helper::ClassHaslowerCamelCaseEvent<proxy::LowerCamelCaseServiceProxy>::value);
    ASSERT_TRUE(service_classes_helper::ClassHasUpperCamelCaseField<proxy::LowerCamelCaseServiceProxy>::value);
    ASSERT_TRUE(service_classes_helper::ClassHaslowerCamelCaseField<proxy::LowerCamelCaseServiceProxy>::value);
}
} // namespace classes
} // namespace testing
} // namespace templates
} // namespace com
