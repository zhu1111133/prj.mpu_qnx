/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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

///
/// @defgroup CT_ServiceClasses_Test Service Classes tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ServiceClasses_CT
///     :id: TS_CT_ServiceClases
///     :status: accepted
///     :tests: SWS_CM_00002, SWS_CM_00003, SWS_CM_00004, SWS_CM_00005, SWS_CM_00006, SC_COM_GEN_SERVICE_IF
///
///         **Test Design**
///             Testing the Service Classes generation is as defined.
///
///         .. doxygengroup:: CT_ServiceClasses_Test_Cases
///             :project: VRTE
/// @endverbatim

class ServiceClasses_CT : public ::testing::Test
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

// TODO: Description is wrong

/// @addtogroup CT_ServiceClasses_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check skeleton code has been generated as per requirements.**
///
/// **Test Steps**
///     1. Check generated Skeleton classes
///
/// **Expected Result:**
///     1. Skeleton Service naming format are as SWS_CM_00002 & namespaces as in SWS_CM_01006 & SWS_CM_01009
///     2. Skeleton Event class existence, naming format and namespace are as SWS_CM_00003 & SWS_CM_01015
///     3. Skeleton Field  class existence, naming format and namespace are as SWS_CM_00007 & SWS_CM_01031
///
/// @endverbatim
//@ID{[SWS_CM_00002]}
//@ID{[SWS_CM_00003]}
//@ID{[SWS_CM_00007]}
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

/// @addtogroup CT_ServiceClasses_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check proxy code has been generated as per requirements.**
///
/// **Test Steps**
///     1. Check generated Proxy classes
///
/// **Expected Result:**
///     1. Proxy Service naming format are as SWS_CM_00004 & namespaces as in SWS_CM_01007
///     2. Proxy Event class existence, naming format and namespace are as SWS_CM_00005 & SWS_CM_01009
///     3. Proxy Method class existence, naming format and namespace are as SWS_CM_00006 & SWS_CM_01015
///     4. Proxy Field  class existence, naming format and namespace are as SWS_CM_00008 & SWS_CM_01031
///
/// @endverbatim
//@ID{[SWS_CM_00004]}
//@ID{[SWS_CM_00005]}
//@ID{[SWS_CM_00006]}
//@ID{[SWS_CM_00008]}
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

} // namespace testing
} // namespace templates
} // namespace com
