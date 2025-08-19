//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Common stubs
#include "ara/core/string_view.h"
#include "ara/log/logger.h"
#include "stubs/std/regex.h"
// Unit Under Test
#define protected public
#define regex stub_regex
#include "InstanceIdentifier.cpp"
#undef protected
#undef regex

// Other includes
#include "gtest/gtest.h"
#include <set>
#include <string>

using namespace ::testing;
using namespace ara::com;

namespace test
{
namespace ara_com_ut
{
class InstanceIdentifier_UT : public Test
{
public:
    InstanceIdentifier_UT()
    {
        std::Mock_Regex_ptr = std::make_unique<std::Mock_regex>();
        EXPECT_CALL(*std::Mock_Regex_ptr, construct(_, _)).Times(AnyNumber());
    }
};

/// @defgroup InstanceIdentifier_UT_Test ara_com UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: InstanceIdentifier_UT
///     :id: TS_UT_InstanceIdentifier
///     :status: accepted
///     :tests: SWS_CM_EXT_00302_1, SWS_CM_EXT_00401, SWS_CM_EXT_00402
///     :tags: test_interface, test_equi_class, test_boundary, test_req_based
///
///     **Test Scope**
///
///         Testing of ara com InstanceIdentifier.
///
///     **Test Design**
///
///         Create InstanceIdentifiers and check the behaviour of the API functions. The test cases shall cover the
///         following scenarios:
///             - API behaves as mentioned in class Detailed design.
///             - Constructor shall throw an exception if the input string is malformed (eg: value out of bounds).
///             - Copy assignment operators works as expected.
///             - Comparison operators works as expected.
///
///         .. doxygengroup:: InstanceIdentifier_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier copy assignability**
///
/// **Test Steps**
///  1. Create InstanceIdentifier with valid ids and deploymentType.
///  2. Create new InstanceIdentifier by copying the previously created one.
///  3. Check that copy assignability works correctly.
///
/// **Expected Result**
///  InstanceIdentifier copy assignability works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, CopyAssignable)
{
    // numeric
    {
        InstanceIdentifier instance0{55, 11, DeploymentType::SOME_IP};
        InstanceIdentifier instance1 = instance0;
        ASSERT_EQ(instance0.instanceId_, instance1.instanceId_);
        ASSERT_EQ(instance0.serviceId_, instance1.serviceId_);
        ASSERT_EQ(instance0.deploymentType_, instance1.deploymentType_);
        ASSERT_NE(&instance0, &instance1);
    }
    // string
    {
        InstanceIdentifier instance0{"someip:55:11"};
        InstanceIdentifier instance1 = instance0;
        ASSERT_EQ(instance0.getInstanceId(), instance1.getInstanceId());
        ASSERT_EQ(instance0.getServiceId(), instance1.getServiceId());
        ASSERT_EQ(instance0.getDeploymentType(), instance1.getDeploymentType());
        ASSERT_NE(&instance0, &instance1);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier operators == and != for identifiers with implicit deployment**
///
/// **Test Steps**
///  1. Create InstanceIdentifiers with valid ids and without deployment types.
///  2. Check the comparison of two InstanceIdentifiers.
///
/// **Expected Result**
///  Operator == and != works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Comparison_Implicit_Implicit)
{
    // Both ids are equal
    {
        InstanceIdentifier instance0{"1337"};
        InstanceIdentifier instance1{"1337"};
        ASSERT_EQ(instance0, instance1);
    }

    // Both ids are not equal
    {
        InstanceIdentifier instance0{"1337"};
        InstanceIdentifier instance1{"228"};
        ASSERT_NE(instance0, instance1);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier operator != for identifiers with Implicit and Ipc deployment**
///
/// **Test Steps**
///  1. Create InstanceIdentifiers with valid id´s and the deployment types Implicit and Ipc.
///  2. Check the comparison of two InstanceIdentifiers.
///
/// **Expected Result**
///  Operator != works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Comparison_Implicit_Ipc)
{
    // Both ids are equal
    {
        InstanceIdentifier instance0{"228"};
        InstanceIdentifier instance1{228, 123, DeploymentType::IPC};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }

    // Both ids are not equal
    {
        InstanceIdentifier instance0{"227"};
        InstanceIdentifier instance1{"IPC:228"};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier operator != for identifiers with Implicit and SomeIp deployment**
///
/// **Test Steps**
///  1. Create InstanceIdentifiers with valid ids and the deployment types Implicit and SomeIp.
///  2. Check the comparison of two InstanceIdentifiers.
///
/// **Expected Result**
///  Operator != works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Comparison_Implicit_SomeIp)
{
    // Both ids are equal
    {
        InstanceIdentifier instance0{"42"};
        InstanceIdentifier instance1{42, 42, DeploymentType::SOME_IP};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }

    // Both ids are not equal
    {
        InstanceIdentifier instance0{"implicit:43"};
        InstanceIdentifier instance1{43, 11, DeploymentType::SOME_IP};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier operators == and != for identifiers with Ipc deployment**
///
/// **Test Steps**
///  1. Create InstanceIdentifiers with valid ids and the deployment type Ipc.
///  2. Check the comparison of two InstanceIdentifiers.
///
/// **Expected Result**
///  Operator == and != works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Comparison_Ipc_Ipc)
{
    // Both ids are equal
    {
        InstanceIdentifier instance0{42, 10, DeploymentType::IPC};
        InstanceIdentifier instance1{42, 10, DeploymentType::IPC};
        ASSERT_EQ(instance0, instance1);
        ASSERT_EQ(instance1, instance0);
    }

    // Both ids are not equal by instance id
    {
        InstanceIdentifier instance0{42, 10, DeploymentType::IPC};
        InstanceIdentifier instance1{43, 10, DeploymentType::IPC};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }

    // Both ids are not equal by service id
    {
        InstanceIdentifier instance0{42, 10, DeploymentType::IPC};
        InstanceIdentifier instance1{42, 11, DeploymentType::IPC};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier operator != for identifiers with Ipc and SomeIp deployment**
///
/// **Test Steps**
///  1. Create InstanceIdentifiers with valid id´s and the deployment types Ipc and SomeIp.
///  2. Check the comparison of two InstanceIdentifiers.
///
/// **Expected Result**
///  Operator != works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Comparison_SomeIp_Ipc)
{
    // Both ids are equal
    {
        InstanceIdentifier instance0{42, 10, DeploymentType::SOME_IP};
        InstanceIdentifier instance1{42, 10, DeploymentType::IPC};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }

    // Both ids are not equal
    {
        InstanceIdentifier instance0{42, 10, DeploymentType::SOME_IP};
        InstanceIdentifier instance1{43, 10, DeploymentType::IPC};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier operators == and != for identifiers with SomeIp deployment**
///
/// **Test Steps**
///  1. Create InstanceIdentifiers with valid id´s and the deployment type SomeIp.
///  2. Check the comparison of two InstanceIdentifiers.
///
/// **Expected Result**
///  Operator == and != works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Comparison_SomeIp_SomeIp)
{
    // Both ids are equal
    {
        InstanceIdentifier instance0{42, 10, DeploymentType::SOME_IP};
        InstanceIdentifier instance1{42, 10, DeploymentType::SOME_IP};
        ASSERT_EQ(instance0, instance1);
        ASSERT_EQ(instance1, instance0);
    }

    // Both ids are not equal
    {
        InstanceIdentifier instance0{42, 10, DeploymentType::SOME_IP};
        InstanceIdentifier instance1{43, 10, DeploymentType::SOME_IP};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier operators == and != for identifiers with any / all instance id**
///
/// **Test Steps**
///  1. Create InstanceIdentifiers with valid instance id any and all.
///  2. Check the comparison of two InstanceIdentifiers.
///
/// **Expected Result**
///  Operator == and != works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Comparison_All_Any)
{
    // Both ids are equal
    {
        InstanceIdentifier instance0{"someip:any:100"};
        InstanceIdentifier instance1{"someip:all:100"};
        ASSERT_EQ(instance0, instance1);
        ASSERT_EQ(instance1, instance0);
    }

    // Both ids are not equal
    {
        InstanceIdentifier instance0{"someip:any:100"};
        InstanceIdentifier instance1{"someip:all:101"};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier Create function with id and deployment type**
///
/// **Test Steps**
///  1. Generate InstanceIdentifiers using the Create function.
///  2. Check id and deployment type.
///
/// **Expected Result**
///  Correct id and deployment type of the instance identifier.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, InstanceIdentifierCreate)
{
    {
        auto result = InstanceIdentifier::Create("someip:25:10");

        ASSERT_TRUE(result.HasValue());
        auto instance = result.Value();
        ASSERT_EQ(instance.instanceId_, 25);
        ASSERT_EQ(instance.serviceId_, 10);
        ASSERT_EQ(instance.deploymentType_, DeploymentType::SOME_IP);
    }

    {
        auto result = InstanceIdentifier::Create("ipc:30:20");

        ASSERT_TRUE(result.HasValue());
        InstanceIdentifier instance = result.Value();
        ASSERT_EQ(instance.instanceId_, 30);
        ASSERT_EQ(instance.serviceId_, 20);
        ASSERT_EQ(instance.deploymentType_, DeploymentType::IPC);
    }

    {
        // Special case for ANY instanceID representation.
        auto result = InstanceIdentifier::Create("someip:any:15");

        ASSERT_TRUE(result.HasValue());
        InstanceIdentifier instance = result.Value();
        ASSERT_EQ(instance.instanceId_, 0xFFFFFFFFU);
        ASSERT_EQ(instance.serviceId_, 15);
        ASSERT_EQ(instance.deploymentType_, DeploymentType::SOME_IP);
    }

    {
        auto result = InstanceIdentifier::Create("");

        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kInvalidInstanceIdentifierString);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier with invalid id**
///
/// **Test Steps**
///  1. Create InstanceIdentifiers with invalid strings.
///  2. Check if InvalidInstanceIdentifierString exception is thrown.
///
/// **Expected Result**
///  Exceptions are thrown with the correct information.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, IdStringIsNotSetAsExpected)
{
    try
    {
        InstanceIdentifier instance("");
    }
    catch (const ara::com::ComException& e)
    {
        EXPECT_STREQ(e.what(),
                     ara::com::ComErrorDomain().Message(
                         static_cast<ara::core::ErrorDomain::CodeType>(ComErrc::kInvalidInstanceIdentifierString)));
        EXPECT_STREQ(e.what(), "Given InstanceIdentifier string is corrupted or non-compliant.");
        EXPECT_EQ(e.Error(), ComErrc::kInvalidInstanceIdentifierString);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier's String after creation**
///
/// **Test Steps**
///  1. Create InstanceIdentifier with various ids and deployment types.
///  2. Check if id string is created correctly.
///
/// **Expected Result**
///  Correct instance ID string is constructed.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, IdStringIsSetAsExpected)
{
    {
        InstanceIdentifier instance("iPC:13370:228");
        EXPECT_STREQ(instance.ToString().data(), "iPC:13370:228");
    }
    {
        InstanceIdentifier instance{13370, 228, DeploymentType::IPC};
        EXPECT_STREQ(instance.ToString().data(), "IPC:13370:228");
    }
    {
        InstanceIdentifier instance("SomeIP:12345:42");
        EXPECT_STREQ(instance.ToString().data(), "SomeIP:12345:42");
    }
    {
        InstanceIdentifier instance{12345, 42, DeploymentType::SOME_IP};
        EXPECT_STREQ(instance.ToString().data(), "SOMEIP:12345:42");
    }
    {
        InstanceIdentifier instance("229");
        EXPECT_STREQ(instance.ToString().data(), "229");
    }
    {
        InstanceIdentifier instance("implICIT:229");
        EXPECT_STREQ(instance.ToString().data(), "implICIT:229");
    }
    {
        InstanceIdentifier instance("SomeIP:1:65535");
        EXPECT_EQ(instance.getInstanceId(), 1);
        EXPECT_EQ(instance.getServiceId(), 65535);
    }
    {
        InstanceIdentifier instance{229, 45, DeploymentType::IMPLICIT};
        EXPECT_STREQ(instance.ToString().data(), "IMPLICIT:229:0");
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier operator <**
///
/// **Test Steps**
///  1. Create InstanceIdentifier's with valid ids and all deployment types to cover all elements of networkBindingEnum.
///  2. Check the operator '<' of two InstanceIdentifiers.
///
/// **Expected Result**
///  InstanceIdentifier is comparable with "less than" operator '<'.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, lessComparisonWorks)
{
    std::vector<InstanceIdentifier> idVector;
    // These come in ascending order so instance[i] < instance[j] for i < j and !(instance[i] < instance[j]) for i > j
    // Order is deployment - service id - instance id
    idVector.emplace_back("1");
    idVector.emplace_back("2");
    idVector.emplace_back("IMPLICIT:3");
    idVector.emplace_back("IMPLICIT:4");
    idVector.emplace_back("IMPLICIT:5");
    idVector.emplace_back("IMPLICIT:any");
    idVector.emplace_back(2, 2, DeploymentType::IPC);
    idVector.emplace_back(1234, 54, DeploymentType::IPC);
    idVector.emplace_back(2, 1337, DeploymentType::IPC);
    idVector.emplace_back(1234, 1337, DeploymentType::IPC);
    idVector.emplace_back(4, 1, DeploymentType::SOME_IP);
    idVector.emplace_back(1, 3, DeploymentType::SOME_IP);
    idVector.emplace_back(2, 3, DeploymentType::SOME_IP);
    idVector.emplace_back(1, 4, DeploymentType::SOME_IP);

    for (auto it = idVector.begin(); it != idVector.end(); ++it)
    {
        for (auto jt = it + 1; jt != idVector.end(); ++jt)
        {
            EXPECT_TRUE(*it < *jt);
        }
    }

    for (auto it = idVector.rbegin(); it != idVector.rend(); ++it)
    {
        for (auto jt = it + 1; jt != idVector.rend(); ++jt)
        {
            EXPECT_FALSE(*it < *jt);
        }
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier operator std::string()**
///
/// **Test Steps**
///  1. Create InstanceIdentifier with valid id and a std::string with the same id.
///  2. Cast the InstanceIdentifier to std::string.
///  3. Check if both strings are equal.
///
/// **Expected Result**
///  Operator std::string() works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, String_cast)
{
    // Both strings are equal
    {
        InstanceIdentifier instance{"implicit:1337"};
        std::string str0(instance);
        std::string str1("implicit:1337");
        ASSERT_EQ(str0, str1);
    }

    // Both strings are not equal
    {
        InstanceIdentifier instance{"implicit:1337"};
        std::string str0(instance);
        std::string str1("implicit:1338");
        ASSERT_NE(str0, str1);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check stringToUint16 and stringToUint32**
///
/// **Test Steps**
///  1. Pass invalid arguments for stringToUint16 and stringToUint32
///
/// **Expected Result**
///  Catch block is invoked and false is returned
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, stringToUint_Invalid_Input)
{
    uint32_t output32;
    uint16_t output16;
    EXPECT_EQ(stringToUint16(output16, "ABCD"), false);
    EXPECT_EQ(stringToUint16(output16, "65536"), false);
    EXPECT_EQ(stringToUint32(output32, "ABCD"), false);
    EXPECT_EQ(stringToUint32(output32, "4294967296"), false);
}

// clang-format off
/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Equivalence classes and boundaries**
///
/// **Test Steps**
///
///  +------------------------------+----------------+----------------------------------------+
///  | Equivalence class            | Input          | Expected result                        |
///  |                              |                | - Invalid                              |
///  |                              |                | - Valid: type, instance id, service id |
///  +------------------------------+----------------+----------------------------------------+
///  | Invalid type no service id   | ABC:12         | Invalid                                |
///  | Invalid type                 | ABC:12:34      | Invalid                                |
///  | Invalid instance id no sid   | someip:ABC     | Invalid                                |
///  | Invalid instance id          | someip:ABC:34  | Invalid                                |
///  | Missing instance id          | someip::34     | Invalid                                |
///  | Invalid service id           | someip:12:ABC  | Invalid                                |
///  | Valid ipc                    | ipc:12:34      | Valid: ipc, 12, 34                     |
///  | Valid someip                 | someip:12:34   | Valid: someip, 12, 34                  |
///  | Valid implicit               | implicit:12    | Valid: implicit, 12                    |
///  | Valid default implicit       | 12             | Valid: implicit, 12                    |
///  | Any instance ipc or someip   | ipc:any:12     | Valid: ipc, ALL_INSTANCE_IDS, 12       |
///  | All instance ipc or someip   | ipc:all:12     | Valid: ipc, ALL_INSTANCE_IDS, 12       |
///  | Any instance implicit        | implicit:any   | Valid: implicit, ALL_INSTANCE_IDS      |
///  | All instance implicit        | implicit:all   | Valid: implicit, ALL_INSTANCE_IDS      |
///  | Invalid missing first colon  | ipc123         | Invalid                                |
///  | Invalid missing second colon | ipc:any123     | Invalid                                |
///  | Invalid missing colons       | ipcany123      | Invalid                                |
///  +------------------------------+----------------+----------------------------------------+
///
///  +------------------------------+----------------+----------------------------------------+
///  | Boundaries for instance id   | InstanceId     |                                        |
///  +------------------------------+----------------+----------------------------------------+
///  | - for ipc, someip            | 0              | valid                                  |
///  |                              | MAX_UINT16     | valid                                  |
///  |                              | MAX_UINT16 + 1 | invalid                                |
///  |                              | MAX_UINT64     | invalid                                |
///  |                              | MAX_UINT64 + 1 | invalid                                |
///  |                              | "any0"         | invalid (trailing character)           |
///  |                              | "any "         | invalid (trailing space)               |
///  |                              | "any\n"        | invalid (trailing new line)            |
///  +------------------------------+----------------+----------------------------------------+
///  | - for implicit               | 0              | valid                                  |
///  |                              | MAX_UINT32     | valid                                  |
///  |                              | MAX_UINT32 + 1 | invalid                                |
///  |                              | MAX_UINT64     | invalid                                |
///  |                              | MAX_UINT64 + 1 | invalid                                |
///  +------------------------------+----------------+----------------------------------------+
///
///  +------------------------------+----------------+----------------------------------------+
///  | Boundaries for service id    | ServiceId      |                                        |
///  +------------------------------+----------------+----------------------------------------+
///  | - for ipc, someip            | 0              | invalid                                |
///  |                              | 1              | valid                                  |
///  |                              | MAX_UINT16     | valid                                  |
///  |                              | MAX_UINT16 + 1 | invalid                                |
///  |                              | MAX_UINT64     | invalid                                |
///  |                              | MAX_UINT64 + 1 | invalid                                |
///  +------------------------------+----------------+----------------------------------------+
///  | - implicit                   | 0              | invalid                                |
///  |                              | 1              | invalid                                |
///  |                              | MAX_UINT16     | invalid                                |
///  |                              | MAX_UINT16 + 1 | invalid                                |
///  +------------------------------+----------------+----------------------------------------+
///
/// **Expected Result**
///
///  See table
///
/// @endverbatim
// clang-format on

struct InstanceIdentifier_Params
{
    std::string inputString;
    bool expectedValid;
    InstanceIdentifier expectedInstanceIdentifier;
};

class InstanceIdentifier_UT_1 : public TestWithParam<InstanceIdentifier_Params>
{
public:
    InstanceIdentifier_UT_1()
    {
        std::Mock_Regex_ptr = std::make_unique<std::Mock_regex>();
        EXPECT_CALL(*std::Mock_Regex_ptr, construct(_, _)).Times(AnyNumber());
    }
};

INSTANTIATE_TEST_CASE_P( // explicit line-break for better formatting
    EquivalenceClasses,
    InstanceIdentifier_UT_1,
    ::testing::Values( // explicit line-break for better formatting

        // *********************************************************************
        // * Equivalence classes                                               *
        // *********************************************************************
        // Invalid type no service id
        InstanceIdentifier_Params{"ABC:12", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Invalid type
        InstanceIdentifier_Params{"ABC:12:34", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Invalid instance id no sid
        InstanceIdentifier_Params{"someip:ABC", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Invalid instance id
        InstanceIdentifier_Params{"someip:ABC:34", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Invalid implicit with service id
        InstanceIdentifier_Params{"implicit:12:34", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Missing instance id
        InstanceIdentifier_Params{"someip::34", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Invalid service id
        InstanceIdentifier_Params{"someip:12:ABC", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Valid ipc
        InstanceIdentifier_Params{"ipc:12:34", true, {12, 34, DeploymentType::IPC}},
        // Valid someip
        InstanceIdentifier_Params{"someip:12:34", true, {12, 34, DeploymentType::SOME_IP}},
        // Valid implicit
        InstanceIdentifier_Params{"implicit:12", true, {12, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Valid default implicit
        InstanceIdentifier_Params{"12", true, {12, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Any instance ipc or someip
        InstanceIdentifier_Params{"ipc:any:12", true, {com::ALL_INSTANCE_IDS, 12, DeploymentType::IPC}},
        // All instance ipc or someip
        InstanceIdentifier_Params{"ipc:all:12", true, {com::ALL_INSTANCE_IDS, 12, DeploymentType::IPC}},
        // Any instance implicit
        InstanceIdentifier_Params{"implicit:any",
                                  true,
                                  {com::ALL_INSTANCE_IDS, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // All instance implicit
        InstanceIdentifier_Params{"implicit:all",
                                  true,
                                  {com::ALL_INSTANCE_IDS, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Invalid missing first colon
        InstanceIdentifier_Params{"ipc123", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Invalid missing second colon
        InstanceIdentifier_Params{"ipc:any123", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Invalid missing colons
        InstanceIdentifier_Params{"ipcany123", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Invalid empty string
        InstanceIdentifier_Params{"", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Invalid single colon only
        InstanceIdentifier_Params{":", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Invalid two colons only
        InstanceIdentifier_Params{"::", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Invalid with 3 ids instead of 2
        InstanceIdentifier_Params{"ipc:345:345:345", false, {0, INVALID_SERVICE_ID, DeploymentType::IPC}},
        // Invalid with 2 ids and "any"
        InstanceIdentifier_Params{"ipc:any:345:345", false, {0, INVALID_SERVICE_ID, DeploymentType::IPC}},
        // Invalid with 2 "any" ids
        InstanceIdentifier_Params{"ipc:any:any:345", false, {0, INVALID_SERVICE_ID, DeploymentType::IPC}},
        // Invalid with 3 "any" ids
        InstanceIdentifier_Params{"ipc:any:any:any", false, {0, INVALID_SERVICE_ID, DeploymentType::IPC}},
        // Invalid with fractional instance id
        InstanceIdentifier_Params{"ipc:1.345:1345", false, {0, INVALID_SERVICE_ID, DeploymentType::IPC}},
        // Invalid with fractional service id
        InstanceIdentifier_Params{"ipc:1345:1.345", false, {0, INVALID_SERVICE_ID, DeploymentType::IPC}},
        // Invalid with comma on instance id
        InstanceIdentifier_Params{"ipc:1,345:1345", false, {0, INVALID_SERVICE_ID, DeploymentType::IPC}},
        // Invalid with comma on service id
        InstanceIdentifier_Params{"ipc:1345:1,345", false, {0, INVALID_SERVICE_ID, DeploymentType::IPC}},
        // Invalid with colons on both start and end
        InstanceIdentifier_Params{":ipc:any:any:", false, {0, INVALID_SERVICE_ID, DeploymentType::IPC}},

        // *********************************************************************
        // * Boundaries for instance id                                        *
        // *********************************************************************
        // - for ipc, someip
        //
        // 0
        InstanceIdentifier_Params{"ipc:0:123", true, {0, 123, DeploymentType::IPC}},
        // MAX_UINT16
        InstanceIdentifier_Params{"ipc:65535:123", false, {0, INVALID_SERVICE_ID, DeploymentType::IPC}},
        // MAX_UINT16 + 1
        InstanceIdentifier_Params{"ipc:65536:123", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // MAX_UINT64
        InstanceIdentifier_Params{"ipc:18446744073709551615:123",
                                  false,
                                  {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // MAX_UINT64 + 1
        InstanceIdentifier_Params{"ipc:18446744073709551616:123",
                                  false,
                                  {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Trailing character
        InstanceIdentifier_Params{"ipc:any0:123", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Trailing space
        InstanceIdentifier_Params{"ipc:any :123", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // Trailing new line
        InstanceIdentifier_Params{"ipc:any\n:123", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        //
        // - for implicit
        //
        // 0
        InstanceIdentifier_Params{"implicit:0", true, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // MAX_UINT32
        InstanceIdentifier_Params{"implicit:4294967295",
                                  true,
                                  {4294967295, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // MAX_UINT32 + 1
        InstanceIdentifier_Params{"implicit:4294967296", false, {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // MAX_UINT64
        InstanceIdentifier_Params{"implicit:18446744073709551615",
                                  false,
                                  {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},
        // MAX_UINT64 + 1
        InstanceIdentifier_Params{"implicit:18446744073709551616",
                                  false,
                                  {0, INVALID_SERVICE_ID, DeploymentType::IMPLICIT}},

        // *********************************************************************
        // * Boundaries for service id                                        *
        // *********************************************************************
        // - for ipc, someip
        //
        // 0
        InstanceIdentifier_Params{"someip:0:0", false, {0, INVALID_SERVICE_ID, DeploymentType::SOME_IP}},
        // 1
        InstanceIdentifier_Params{"someip:0:1", true, {0, 1, DeploymentType::SOME_IP}},
        // MAX_UINT16
        InstanceIdentifier_Params{"someip:0:65535", true, {0, 65535, DeploymentType::SOME_IP}},
        // MAX_UINT16 + 1
        InstanceIdentifier_Params{"someip:0:65536", false, {0, INVALID_SERVICE_ID, DeploymentType::SOME_IP}},
        // MAX_UINT64
        InstanceIdentifier_Params{"someip:0:18446744073709551615",
                                  false,
                                  {0, INVALID_SERVICE_ID, DeploymentType::SOME_IP}},
        // MAX_UINT64 + 1
        InstanceIdentifier_Params{"someip:0:18446744073709551616",
                                  false,
                                  {0, INVALID_SERVICE_ID, DeploymentType::SOME_IP}}));

TEST_P(InstanceIdentifier_UT_1, EquivalenceClasses)
{
    const auto& params = GetParam();

    if (params.expectedValid)
    {
        // valid case
        InstanceIdentifier instanceIdentifier{params.inputString};

        // check members individually
        ASSERT_EQ(instanceIdentifier.instanceId_, params.expectedInstanceIdentifier.instanceId_);
        ASSERT_EQ(instanceIdentifier.serviceId_, params.expectedInstanceIdentifier.serviceId_);
        ASSERT_EQ(instanceIdentifier.deploymentType_, params.expectedInstanceIdentifier.deploymentType_);

        // double-check members with operator==
        ASSERT_EQ(instanceIdentifier, params.expectedInstanceIdentifier);
    }
    else
    {
        // invalid case
        EXPECT_THROW(InstanceIdentifier instanceIdentifier(params.inputString), ara::com::ComException);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check InstanceIdentifier with regex error**
///
/// **Test Steps**
///  1. Mock std::regex construct to throw std::regex_error.
///  2. Create InstanceIdentifier with valid id.
///
/// **Expected Result**
///  ara::com::ComException is thrown when std::regex_error is thrown.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Regex_error)
{
    EXPECT_NO_THROW(InstanceIdentifier instance("10"));
    EXPECT_CALL(*std::Mock_Regex_ptr, construct(_, _))
        .WillOnce(Throw(std::regex_error(std::regex_constants::error_stack)));
    EXPECT_THROW(InstanceIdentifier instance("10"), ara::com::ComException);
}

} // namespace ara_com_ut
} // namespace test
