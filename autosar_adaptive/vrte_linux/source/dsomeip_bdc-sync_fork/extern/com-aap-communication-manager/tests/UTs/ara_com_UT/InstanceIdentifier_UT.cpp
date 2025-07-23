/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Common stubs
#include "ara/log/logger.h"

// Unit Under Test
#define private public
#define protected public
#include "InstanceIdentifier.cpp"
#undef private
#undef protected

// Other includes
#include "gtest/gtest.h"
#include <set>
#include <string>

using namespace ::testing;
using namespace ara::com;
using ::com::utils::HashFnv1a32;

namespace test
{
namespace ara_com_ut
{
class InstanceIdentifier_UT : public Test
{
public:
    InstanceIdentifier_UT()
    {
    }
};

///
/// @defgroup InstanceIdentifier_tests ara_com UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: InstanceIdentifier_UT
///     :id: TS_UT_InstanceIdentifier
///     :status: accepted
///     :tests: SWS_CM_00302
///
///         **Test Design**
///
///            Testing of ara com InstanceIdentifier.
///
///         .. doxygengroup:: InstanceIdentifier_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
/// **Test Steps**
///
///  1. Check that CopyAssignability is working.
///
/// **Expected Result:**
///
///  InstanceIdentifier is copy assignable.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, CopyAssignable)
{
    // numeric
    {
        InstanceIdentifier instance0{55, DeploymentType::SOME_IP};
        InstanceIdentifier instance1 = instance0;
        ASSERT_EQ(instance0.id_, instance1.id_);
        ASSERT_EQ(instance0.deploymentType_, instance1.deploymentType_);
        ASSERT_NE(&instance0, &instance1);
    }
    // string
    {
        InstanceIdentifier instance0{"55"};
        InstanceIdentifier instance1 = instance0;
        ASSERT_EQ(instance0.idString_, instance1.idString_);
        ASSERT_EQ(instance0.deploymentType_, instance1.deploymentType_);
        ASSERT_NE(&instance0, &instance1);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
/// **Test Steps**
///
///  1. Check the comparison of two instanceIdentifiers with unknown deployment.
///
/// **Expected Result:**
///
///  Operator == works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Comparison_Unknown_Unknown)
{
    // Both ids are equal
    {
        InstanceIdentifier instance0{"abc"};
        InstanceIdentifier instance1{"abc"};
        ASSERT_EQ(instance0, instance1);
    }

    // Both ids are not equal
    {
        InstanceIdentifier instance0{"abc"};
        InstanceIdentifier instance1{"def"};
        ASSERT_NE(instance0, instance1);
    }
}
/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
/// **Test Steps**
///
///  1. Check Comparison of unknown vs. Ipc deployment.
///
/// **Expected Result:**
///
///  Operator == and != works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Comparison_Unknown_Ipc)
{
    // Both ids are equal
    {
        InstanceIdentifier instance0{"abc"};
        InstanceIdentifier instance1{HashFnv1a32("abc"), DeploymentType::IPC};
        ASSERT_EQ(instance0, instance1);
        ASSERT_EQ(instance1, instance0);
    }

    // Both ids are not equal
    {
        InstanceIdentifier instance0{"abc"};
        InstanceIdentifier instance1{HashFnv1a32("def"), DeploymentType::IPC};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
/// **Test Steps**
///
///  1. Check Comparison of unknown vs. someip deployment.
///
/// **Expected Result:**
///
///  Operator == and != works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Comparison_Unknown_SomeIp)
{
    // Both ids are equal
    {
        InstanceIdentifier instance0{"42"};
        InstanceIdentifier instance1{42, DeploymentType::SOME_IP};
        ASSERT_EQ(instance0, instance1);
        ASSERT_EQ(instance1, instance0);
    }

    // Both ids are not equal
    {
        InstanceIdentifier instance0{"43"};
        InstanceIdentifier instance1{42, DeploymentType::SOME_IP};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
/// **Test Steps**
///
///  1. Check Comparison of Ipc vs. Ipc deployment.
///
/// **Expected Result:**
///
///  Operator == and != works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Comparison_Ipc_Ipc)
{
    // Both ids are equal
    {
        InstanceIdentifier instance0{42, DeploymentType::IPC};
        InstanceIdentifier instance1{42, DeploymentType::IPC};
        ASSERT_EQ(instance0, instance1);
        ASSERT_EQ(instance1, instance0);
    }

    // Both ids are not equal
    {
        InstanceIdentifier instance0{42, DeploymentType::IPC};
        InstanceIdentifier instance1{43, DeploymentType::IPC};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
/// **Test Steps**
///
///  1. Check Comparison of SomeIp vs. Ipc deployment.
///
/// **Expected Result:**
///
///  Operator != works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Comparison_SomeIp_Ipc)
{
    // Both ids are equal
    {
        InstanceIdentifier instance0{42, DeploymentType::SOME_IP};
        InstanceIdentifier instance1{42, DeploymentType::IPC};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }

    // Both ids are not equal
    {
        InstanceIdentifier instance0{42, DeploymentType::SOME_IP};
        InstanceIdentifier instance1{43, DeploymentType::IPC};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
/// **Test Steps**
///
///  1. Check Comparison of SomeIp vs. SomeIp deployment.
///
/// **Expected Result:**
///
///  Operator == and != works as expected.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, Comparison_SomeIp_SomeIp)
{
    // Both ids are equal
    {
        InstanceIdentifier instance0{42, DeploymentType::SOME_IP};
        InstanceIdentifier instance1{42, DeploymentType::SOME_IP};
        ASSERT_EQ(instance0, instance1);
        ASSERT_EQ(instance1, instance0);
    }

    // Both ids are not equal
    {
        InstanceIdentifier instance0{42, DeploymentType::SOME_IP};
        InstanceIdentifier instance1{43, DeploymentType::SOME_IP};
        ASSERT_NE(instance0, instance1);
        ASSERT_NE(instance1, instance0);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
/// **Test Steps**
///
///  1. Check SomeIp edge and boundary.
///
/// **Expected Result:**
///
///  Correct id and deployment type of the instance identifier.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, SomeIPNumberBoundaries)
{
    {
        auto result = InstanceIdentifier::Create("0");

        ASSERT_TRUE(result.HasValue());
        auto instance = result.Value();
        ::com::SetDeploymentType(instance, DeploymentType::SOME_IP);
        ASSERT_EQ(instance.id_, 0);
        ASSERT_EQ(instance.deploymentType_, DeploymentType::SOME_IP);
    }
    {
        // Special case for ANY representation.
        auto result                 = InstanceIdentifier::Create("65535");
        InstanceIdentifier instance = result.Value();
        ::com::SetDeploymentType(instance, DeploymentType::SOME_IP);
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(instance.id_, 0xFFFFFFFFUL);
        ASSERT_EQ(instance.deploymentType_, DeploymentType::SOME_IP);
    }

    // Edge cases currently not handled.
    // {
    //     auto result = InstanceIdentifier::Create("[SOMEIP]65536");
    //     ASSERT_FALSE(result.HasValue());
    //     ASSERT_EQ(result.Error(), ara::com::ComErrc::kInvalidInstanceIdentifierString);
    // }
    // {
    //     auto result = InstanceIdentifier::Create("[SOMEIP]-1");
    //     ASSERT_FALSE(result.HasValue());
    //     ASSERT_EQ(result.Error(), ara::com::ComErrc::kInvalidInstanceIdentifierString);
    // }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
/// **Test Steps**
///
///  1. create InstanceIdentifier with InvalidInstanceIdentifierString.
///
/// **Expected Result:**
///
///  Exceptions are thrown with the correct information.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, IdStringIsNotSetAsExpected)
{
    EXPECT_THROW(InstanceIdentifier instance(""), ara::com::ComException);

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

    {
        auto result = InstanceIdentifier::Create("");
        EXPECT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kInvalidInstanceIdentifierString);
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
/// **Test Steps**
///
///  1. Check InctanceIdentifier's String after creation.
///
/// **Expected Result:**
///
///  Correct instance ID string is constructed.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, IdStringIsSetAsExpected)
{
    {
        InstanceIdentifier instance("TestString");
        com::SetDeploymentType(instance, DeploymentType::IPC);
        EXPECT_STREQ(instance.ToString().data(), "[IPC]TestString");
    }
    {
        InstanceIdentifier instance("123Abc");
        com::SetDeploymentType(instance, DeploymentType::IPC);
        EXPECT_STREQ(instance.ToString().data(), "[IPC]123Abc");
    }
    {
        InstanceIdentifier instance("12345");
        com::SetDeploymentType(instance, DeploymentType::SOME_IP);
        EXPECT_STREQ(instance.ToString().data(), "[SOMEIP]12345");
    }
    {
        InstanceIdentifier instance("12345XYz");
        com::SetDeploymentType(instance, DeploymentType::SOME_IP);
        EXPECT_STREQ(instance.ToString().data(), "[SOMEIP]ERR_InvalidInputString: 12345XYz");
    }
    {
        InstanceIdentifier instance("ThisWillFail");
        com::SetDeploymentType(instance, DeploymentType::SOME_IP);
        EXPECT_STREQ(instance.ToString().data(), "[SOMEIP]ERR_InvalidInputString: ThisWillFail");
    }
    {
        InstanceIdentifier instance("ThisWillFail1");
        com::SetDeploymentType(instance, DeploymentType::SOME_IP);
        EXPECT_STREQ(instance.ToString().data(), "[SOMEIP]ERR_InvalidInputString: ThisWillFail1");
    }
    {
        InstanceIdentifier instance("abc");
        EXPECT_STREQ(instance.ToString().data(), "abc");
    }
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
/// **Test Steps**
///
///  1. Check that instance identifer "less than" operator '<' is working.
///
/// **Expected Result:**
///
///  InstanceIdentifier is comparable with "less than" operator '<'.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, lessComparisonWorks)
{
    // the deploymentType resolves to networkBindingEnum where UNKNOWN <  IPC < SOMEIP

    std::vector<InstanceIdentifier> idVector;
    idVector.emplace_back("2");                        // 0 public ctors
    idVector.emplace_back("3");                        // 1
    idVector.emplace_back("myInst");                   // 2
    idVector.emplace_back("yourInst");                 // 3
    idVector.emplace_back(789, DeploymentType::IPC);   // 4 protected ctros for the runtime
    idVector.emplace_back(1234, DeploymentType::IPC);  // 5
    idVector.emplace_back(1, DeploymentType::SOME_IP); // 6
    idVector.emplace_back(4, DeploymentType::SOME_IP); // 7

    EXPECT_LT(idVector[0], idVector[1]); // (2, UNKNOWN) < (3, UNKNOWN)?
    EXPECT_LT(idVector[0], idVector[2]); // (2, UNKNOWN) < (myInst, UNKNOWN)?
    EXPECT_LT(idVector[2], idVector[3]); // (myInst, UNKNOWN) < (yourInst, UNKNOWN)?
    EXPECT_LT(idVector[3], idVector[4]); // (yourInst, UNKNOWN) < (789, IPC)?
    EXPECT_LT(idVector[3], idVector[6]); // (yourInst, UNKNOWN) < (1, SOME_IP)?
    EXPECT_LT(idVector[4], idVector[5]); // (789, IPC) < (1234, IPC)?
    EXPECT_LT(idVector[5], idVector[6]); // (1234, IPC) < (1, SOME_IP)?
    EXPECT_LT(idVector[6], idVector[7]); // (1, SOME_IP) < (4, SOME_IP)?
}

/// @addtogroup InstanceIdentifier_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
/// **Test Steps**
///
///  1. Check InctanceIdentifier with Unknown instance ID (65535).
///
/// **Expected Result:**
///
///  1. Instance ID is 0
///  2. DeploymentType::UNKNOWN.
///
/// @endverbatim
TEST_F(InstanceIdentifier_UT, UNKNOWNDeploymentType)
{
    auto result = InstanceIdentifier::Create("65535");

    ASSERT_TRUE(result.HasValue());
    auto instance = result.Value();
    ::com::SetDeploymentType(instance, DeploymentType::UNKNOWN);
    ASSERT_EQ(instance.id_, 0);
    ASSERT_EQ(instance.deploymentType_, DeploymentType::UNKNOWN);
}
} // namespace ara_com_ut
} // namespace test
