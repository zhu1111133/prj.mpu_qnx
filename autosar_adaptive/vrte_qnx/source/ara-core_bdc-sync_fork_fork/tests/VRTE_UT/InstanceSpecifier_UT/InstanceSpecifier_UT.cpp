//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include "ara/core/error_code.h"
#include "ara/core/exception.h"
#include "ara/core/optional.h"
#include "ara/core/variant.h"
#include "ara/core/vector.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
EXCLUDE_COVERAGE_END

#define private public  // Redefinition works, when private function is explicitly private defined
#include "ara/core/instance_specifier.h"
#undef private

#ifndef SAFE_INSTANCESPECIFIER
using InstanceSpecifierType = ara::core::InstanceSpecifier;
#else
using InstanceSpecifierType = ara::core::autosar::InstanceSpecifier;
#endif

/// @brief Unit/Component/Binary Tests of InstanceSpecifier Header types
///
/// @page InstanceSpecifierUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: InstanceSpecifierTestFixture
///     :id: TS_UT_TS_CT_TS_BT_INSTANCESPECIFIER
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_INSTANCESPECIFIER, UT_CT_BT_TESTFILE_INSTANCESPECIFIER_DEPRECATED
///     :tests: SWS_CORE_08032, SWS_CORE_10200, SWS_CORE_10201, SWS_CORE_10202, SWS_CORE_08021, SWS_CORE_08022, SWS_CORE_08023,
///             SWS_CORE_08024, SWS_CORE_08025, SWS_CORE_08029, SWS_CORE_08042, SWS_CORE_08044, SWS_CORE_08043, SWS_CORE_08045,
///             SWS_CORE_08046, SWS_CORE_08081, SWS_CORE_08082, SWS_CORE_08041, SWS_CORE_08001, SC_ARA_CORE_ARATYPES,
///             SB_CORETYPES, PUB_CORE_INSTANCESPECIFIER_INTERFACE
///     :tags: test_req_based, test_interface, test_boundary, test_fault_inj
///
///      **Test Goal:**
///
///          Verify the behaviour of the InstanceSpecifier data-type implementation. All members and methods of the class are tested.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: InstanceSpecifierUnitComponentBinaryTestsCases
///            :project: ara-core
///
/// @endverbatim
/// @}

// Test suites
class InstanceSpecifierTestFixture : public testing::Test,
                                     public ::testing::WithParamInterface<std::pair<char, char>> {};

// Test sets
const ara::core::Vector<ara::core::StringView> successTestSet = {"noslash",
                                                             "a/B/c/D",
                                                             "E1/f2/G3/h4",
                                                             "Ii0/J_j1/Kk_2/Ll3_/M_m_4/N_n_5_",
                                                             "o0o1/P1P2/q3Q4/R5r6/s7s8/Tt9tT",
                                                             "z_Z_9_/y_Y_8/xX7_/wW_6/v_V5/uU4",
                                                             "Executables/ASWC1/Persistency_Process/DB1_R_PORT"};

const ara::core::Vector<ara::core::StringView> failureTestSet = {
    "/start/with/slash", "end/with/slash/",         "multiple//slashes",     "1/start/with/num",     "mid/2/with/num",
    "end/with/num/3",    "_/start/with/underscore", "mid/with/_/underscore", "end/with/underscore/_"};

const ara::core::StringView invalidStrTemp = "contain/invalid/char/";

using namespace ara::core;
using ::testing::Eq;
using ::testing::Lt;
using ::testing::Ne;
using ::testing::Not;

namespace core_instancespecifier_ut {
/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that an InstanceSpecifier instance is created successfully when a valid MetaModel identifier is used.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_ValidMetaModelIdentifier_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08032` and :need:`SWS_CORE_10200`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Vector with ara::core::StringView| A Vector is created (successTestSet) & some|
/// |          | variable and fill in some valid string data in it.  | valid values are set.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Extract the successTestSet and with each element    | Each element is extracted and instances are|
/// |          | create the instance of class InstanceSpecifier using| created with the extracted data using the  |
/// |          | Create() from the InstanceSpecifier class. Check if | ara::core::InstanceSpecifier::Create() API.|
/// |          | the instance created is a valid instance or not.    | The instances are valid.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_ValidMetaModelIdentifier_Success) {
    for (auto& testStr : successTestSet) {
        auto instSpec = InstanceSpecifierType::Create(testStr);
        EXPECT_TRUE(instSpec.HasValue()) << "Test input:\"" << testStr << "\" failed";
    }
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that an InstanceSpecifier instance is not created when invalid MetaModel identifier is passed.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_InvalidMetaModelIdentifier_Failure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Fault Injection test for :need:`SWS_CORE_08032` and :need:`SWS_CORE_10201`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Vector with ara::core::StringView| A Vector is created (failureTestSet) & some|
/// |          | variable and fill in some invalid string data in it.| invalid values are set.                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Extract the failureTestSet & with each element. Try | Each element is extracted and instances    |
/// |          | to create the instance of class InstanceSpecifier   | cannot be created with the extracted data. |
/// |          | using Create() from InstanceSpecifier class.Check if| The instances are not valid.               |
/// |          | the instance created is a valid instance or not.    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_InvalidMetaModelIdentifier_Failure) {
    for (auto& testStr : failureTestSet) {
        auto instSpecRes = InstanceSpecifierType::Create(testStr);
        EXPECT_FALSE(instSpecRes) << "Test input:\"" << testStr << "\" failed";
    }
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that no exception is thrown when a valid MetaModel identifier is passed.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::InstanceSpecifier(StringView metaModelIdentifier, bool)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::InstanceSpecifier(StringView metaModelIdentifier, bool)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_ConstructorDoesNotThrowExceptionOnValidData_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08021` & :need:`SWS_CORE_10202`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Vector with ara::core::StringView| A Vector is created (successTestSet) & some|
/// |          | variable and fill in some valid string data in it.  | valid values are set.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Extract the successTestSet and with each element    | Each element is extracted and instances    |
/// |          | & create the instance of class InstanceSpecifier    | are created with the extracted data & does |
/// |          | using constructor.                                  | not throw any exception.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_ConstructorDoesNotThrowExceptionOnValidData_Success) {
    for (auto& testStr : successTestSet) {
        EXPECT_NO_THROW(InstanceSpecifierType instSpecRes(testStr)) << "Test input:\"" << testStr << "\" failed";
    }
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a ``CoreException`` is thrown when an invalid MetaModel string is passed.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::InstanceSpecifier(StringView metaModelIdentifier, bool)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::InstanceSpecifier(StringView metaModelIdentifier, bool)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_ConstructorThrowsExceptionOnRuleViolation_FailedCheckTestCase)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Fault Injection based test for :need:`SWS_CORE_08021` & :need:`SWS_CORE_10202`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an ara core Vector with ara::core::StringView| A Vector is created (failureTestSet) & some|
/// |          | variable and fill in some invalid string data in it.| invalid values are set.                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Extract the failureTestSet & with each element. Try | Each element is extracted but instances    |
/// |          | to create the instance of class InstanceSpecifier   | cannot be created with the extracted data  |
/// |          | using constructor.                                  | as it is invalid & throws any exception.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_ConstructorThrowsExceptionOnRuleViolation_FailedCheckTestCase) {
    for (auto& testStr : failureTestSet) {
        EXPECT_THROW(InstanceSpecifierType instSpecRes(testStr), ara::core::Exception)
            << "Test input:\"" << testStr << "\" failed";
    }
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that an ErrorCode with value ``kInvalidMetaModelShortname`` is returned when an invalid MetaModel shortname is passed.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_CreateInvalidMetaModelelement_FailureTest)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Fault Injection based test for :need:`SWS_CORE_08032` & :need:`SWS_CORE_10202`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of class InstanceSpecifier using | An Instance of InstanceSpecifier wasn't    |
/// |          | Create api with an Invalid Meta Model element and   | created and the output is storred in a     |
/// |          | store it in a variable.                             | variable (is).                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check for the Error Value in variable (is).         | The Error Value is equal to                |
/// |          |                                                     | ``kInvalidMetaModelShortname``.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_CreateInvalidMetaModelelement_FailureTest) {
    // pass invalid shortname string as meta-model element
    auto is = InstanceSpecifierType::Create("Executables/ASWC1/$_,#*/DB1_R_PORT");
    ASSERT_FALSE(is) << "Create_InvalidMetaModelelement Test failed";
    ASSERT_EQ(static_cast<CoreErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidMetaModelShortname),
              is.Error().Value());
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that an ErrorCode with value ``kInvalidMetaModelPath`` is returned when an invalid MetaModel path is passed.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_CreateInvalidMetaModelPath_FailureTest)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirement, Interface & Fault Injection based test for :need:`SWS_CORE_08032` & :need:`SWS_CORE_10202`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of class InstanceSpecifier using | An Instance of InstanceSpecifier wasn't    |
/// |          | Create api with an Invalid Meta Model path and store| created and the output is storred in a     |
/// |          | it in a variable.                                   | variable (is).                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check for the Error Value in variable (is).         | The Error Value is equal to                |
/// |          |                                                     | ``kInvalidMetaModelPath``.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_CreateInvalidMetaModelPath_FailureTest) {
    // pass invalid path string as the meta-model element
    auto is = InstanceSpecifierType::Create("Executables/ASWC1//DB1_R_PORT");
    ASSERT_FALSE(is) << "Create_InvalidMetaModelPath Test failed";
    ASSERT_EQ(static_cast<ara::core::CoreErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidMetaModelPath),
              is.Error().Value());
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that an ErrorCode with value ``kInvalidMetaModelShortname`` is returned when whitespaces are passed as input.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_CreateWhiteSpace_FailureTest)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirement, Interface & Fault Injection based test for :need:`SWS_CORE_08032` & :need:`SWS_CORE_10202`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of class InstanceSpecifier using | An Instance of InstanceSpecifier wasn't    |
/// |          | Create api with a white space and store it in a     | created and the output is storred in a     |
/// |          | variable.                                           | variable (is).                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check for the Error Value in variable (is).         | The Error Value is equal to                |
/// |          |                                                     | ``kInvalidMetaModelShortname``.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_CreateWhiteSpace_FailureTest) {
    // pass whitespaces as the meta-model element
    auto is = InstanceSpecifierType::Create("  ");
    ASSERT_FALSE(is) << "Create_WhiteSpace Test failed";
    ASSERT_EQ(static_cast<ara::core::CoreErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidMetaModelShortname),
              is.Error().Value());
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that an ErrorCode with value ``kInvalidMetaModelPath`` is returned when an empty string is passed as input.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_CreateEmptyPath_FailureTest)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirement, Interface & Boundary value based test for :need:`SWS_CORE_08032` & :need:`SWS_CORE_10202`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of class InstanceSpecifier using | An Instance of InstanceSpecifier wasn't    |
/// |          | Create api with an empty path and store it in a     | created and the output is storred in a     |
/// |          | variable.                                           | variable (is).                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check for the Error Value in variable (is).         | The Error Value is equal to                |
/// |          |                                                     | ``kInvalidMetaModelPath``.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_CreateEmptyPath_FailureTest) {
    // pass empty string as the meta-model element
    auto is = InstanceSpecifierType::Create("");
    ASSERT_FALSE(is) << "Create_EmptyPath Test failed";
    ASSERT_EQ(static_cast<ara::core::CoreErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidMetaModelPath),
              is.Error().Value());
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that no exception is thrown when using the ``Create()`` API and passing invalid characters as input.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::Create(StringView metaModelIdentifier)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_P(InstanceSpecifierTestFixture, InstanceSpecifier_CreateInvalidChar_Failure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirement, Interface & Fault Injection based test for :need:`SWS_CORE_08032` & :need:`SWS_CORE_10202`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a parameter and store it in a variable.      | A parameter is created and stored in a     |
/// |          |                                                     | variable (testRange).                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Traverse through the element of testRange using for | testRange data is stored in a variable     |
/// |          | loop. Store the invalidStrTemp data in a core string| (invalidChar). invalidStrTemp's data is    |
/// |          | variable. Append the string variable with           | stored in testStr. Then testStr is updated |
/// |          | invalidChar. Try to create an instance of class     | with the value of invalidChar. An Instance |
/// |          | InstanceSpecifier using Create API, and store it in | of InstanceSpecifier is not created and the|
/// |          | another variable.                                   | returned result is stored in a variable    |
/// |          |                                                     | (instSpecRes) indicating the failure.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_P(InstanceSpecifierTestFixture, InstanceSpecifier_CreateInvalidChar_Failure) {
    auto testRange = GetParam();

    for (char invalidChar = testRange.first; invalidChar <= testRange.second; invalidChar++) {
        ara::core::String testStr = invalidStrTemp.data();
        testStr += invalidChar;
        auto instSpecRes = InstanceSpecifierType::Create(static_cast <ara::core::StringView>(testStr));
        EXPECT_FALSE(instSpecRes) << "Test input:\"" << testStr << "\" failed";
    }
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a ``CoreException`` is thrown when using the ``InstanceSpecifier`` constructor & passing invalid characters.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::InstanceSpecifier(StringView metaModelIdentifier, bool)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::InstanceSpecifier(StringView metaModelIdentifier, bool)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_P(InstanceSpecifierTestFixture, InstanceSpecifier_CtorInvalidChar_Failure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirement & Fault Injection based test for :need:`SWS_CORE_08032` & :need:`SWS_CORE_10202`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a string variable and initialize it with     | A string variable is created & initialized |
/// |          | invalid string data.                                | with an invalid string data.               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a parameter and store it in a variable.      | A parameter is created and stored in a     |
/// |          |                                                     | variable (testRange).                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Traverse through the element of testRange using a   | testRange data is stored in a variable     |
/// |          | for loop. Store the invalidStrTemp data in a core   | (invalidChar). invalidStrTemp's data is    |
/// |          | string variable. Append the string variable with    | stored in testStr. Then testStr is updated |
/// |          | invalidChar. Try to create an instance of class     | with the value of invalidChar. An Instance |
/// |          | InstanceSpecifier.                                  | of InstanceSpecifier is not created and an |
/// |          |                                                     | ara core exception is thrown.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_P(InstanceSpecifierTestFixture, InstanceSpecifier_CtorInvalidChar_Failure) {
    ara::core::String invalidStrTemp = "contain/invalid/char/";
    auto testRange = GetParam();

    for (char invalidChar = testRange.first; invalidChar <= testRange.second; invalidChar++) {
        ara::core::String testStr = invalidStrTemp;
        testStr += invalidChar;
        EXPECT_THROW(InstanceSpecifierType instSpecRes(static_cast <ara::core::StringView>(testStr)), ara::core::Exception)
            << "Test input:\"" << testStr << "\" failed";
    }
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify copy constructor and move constructor are called.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::InstanceSpecifier(const InstanceSpecifier& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::InstanceSpecifier(InstanceSpecifier&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::InstanceSpecifier(const InstanceSpecifier& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::InstanceSpecifier(InstanceSpecifier&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_CopyCtor_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08022` & :need:`SWS_CORE_08023`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Traverse through the element of successTestSet &    | successTestSet is traversed & all the data |
/// |          | store it in a variable.                             | is stored in a variable (strTemp).         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an intance of class InstanceSpecifier &      | An instance of class InstanceSpecifier is  |
/// |          | initialize it using the variable strTemp. Again     | created & initialized using strTemp        |
/// |          | create an instance using copy constructor and       | (ins_spe_example). Another instance of     |
/// |          | ins_spe_example.                                    | class InstanceSpecifier is created using   |
/// |          |                                                     | copy constructor(inc_spec_cpy).            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Compare both the instances created with the string  | Both the instances when compared to strTemp|
/// |          | strTemp.                                            | are equal.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create an instance of class InstanceSpecifier &     | An instance of class InstanceSpecifier is  |
/// |          | initialize it using the instance ins_spe_example &  | created & initialized using std::move &    |
/// |          | std::move.                                          | instance (ins_spe_example).                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Compare the newly created inc_spec_mv instance with | inc_spec_mv must be equal to strTemp.      |
/// |          | the contents of ins_spe_example i.e strTemp.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_CopyCtor_Success) {
    for (auto strTemp : successTestSet) {
        InstanceSpecifierType ins_spe_example(strTemp);
        InstanceSpecifierType inc_spec_cpy(ins_spe_example);
        EXPECT_TRUE(ins_spe_example.ToString().compare(strTemp) == 0);
        EXPECT_TRUE(inc_spec_cpy.ToString().compare(strTemp) == 0);

        InstanceSpecifierType inc_spec_mv(std::move(ins_spe_example));
        EXPECT_TRUE(inc_spec_mv.ToString().compare(strTemp) == 0);
    }
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify copy constructor and move assignment are called.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::InstanceSpecifier(const InstanceSpecifier& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::InstanceSpecifier(const InstanceSpecifier& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::operator=(InstanceSpecifier&& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::operator=(InstanceSpecifier&& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_AssignEmptyInstance_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08022` & :need:`SWS_CORE_08024`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a StringView variable and initialize it with | An StringView varible is created(dummy_str)|
/// |          | a string.                                           | & initialize it with "dummy_str".          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Traverse through the element of successTestSet &    | successTestSet is traversed & all the data |
/// |          | store it in a variable.                             | is stored in a variable (strTemp).         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create an instance of class InstanceSpecifier &     | An instance of class InstanceSpecifier is  |
/// |          | initialize it using the variable strTemp. Again     | created & initialized using strTemp        |
/// |          | create an instance using copy constructor &         | (ins_spe_example). Another instance of     |
/// |          | dummy_str.                                          | class InstanceSpecifier is created using   |
/// |          |                                                     | copy constructor(inc_spec_cpy).            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Assign the value of ins_spe_example to inc_spec_cpy.| The value of ins_spe_example is assigned to|
/// |          |                                                     | inc_spec_cpy.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Compare both the instances created with the string  | Both the instances when compared to strTemp|
/// |          | strTemp.                                            | are equal.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Create an instance of class InstanceSpecifier &     | An instance of class InstanceSpecifier is  |
/// |          | initialize it using the instance dummy_str &        | created & initialized using std::move &    |
/// |          | std::move.                                          | instance (dummy_str).                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Compare the newly created inc_spec_mv instance with | inc_spec_mv must be equal to strTemp.      |
/// |          | the contents of ins_spe_example i.e strTemp.        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_AssignEmptyInstance_Success) {
    ara::core::StringView dummy_str = "dummy_str";
    for (auto strTemp : successTestSet) {
        InstanceSpecifierType ins_spe_example(strTemp);
        InstanceSpecifierType inc_spec_cpy(dummy_str);
        inc_spec_cpy = ins_spe_example;
        EXPECT_TRUE(ins_spe_example.ToString().compare(strTemp) == 0);
        EXPECT_TRUE(inc_spec_cpy.ToString().compare(strTemp) == 0);

        InstanceSpecifierType inc_spec_mv(dummy_str);
        inc_spec_mv = std::move(ins_spe_example);
        EXPECT_TRUE(inc_spec_mv.ToString().compare(strTemp) == 0);
    }
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the InstanceSpecifier member value remains unchanged upon move assignment to the same instance.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::InstanceSpecifier(const InstanceSpecifier& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::InstanceSpecifier(const InstanceSpecifier& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::operator=(const InstanceSpecifier& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::operator=(const InstanceSpecifier& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_AssignSameInstance_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08022` & :need:`SWS_CORE_08024`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of StringView & initialize it    | An instance of StringView is created &     |
/// |          | using the string "RandomValue". Create an instance  | initialized using the string "RandomValue".|
/// |          | of class InstanceSpecifier & initialize it with     | An instance of class InstanceSpecifier is  |
/// |          | strTemp.                                            | created(ins_spe_example) & initialized with|
/// |          |                                                     | strTemp.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Assign the value of ins_spe_example to itself. Now  | The value of ins_spe_example is equal to   |
/// |          | compare the value of ins_spe_example with strTemp.  | strTemp.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign the value of ins_spe_example to itself using | The value of ins_spe_example is equal to   |
/// |          | the std::move operation. Compare the value of       | strTemp i.e. the InstanceSpecifier member  |
/// |          | ins_spe_example with strTemp.                       | remains unchanged.                         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_AssignSameInstance_Success) {
    ara::core::StringView strTemp = "RandomValue";
    InstanceSpecifierType ins_spe_example(strTemp);
    ins_spe_example = ins_spe_example;
    EXPECT_TRUE(ins_spe_example.ToString().compare(strTemp) == 0);

    ins_spe_example = std::move(ins_spe_example);
    EXPECT_TRUE(ins_spe_example.ToString().compare(strTemp) == 0);
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the InstanceSpecifier member value remains unchanged upon copy assignment to the same instance.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::InstanceSpecifier(const InstanceSpecifier& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::InstanceSpecifier(const InstanceSpecifier& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::operator=(const InstanceSpecifier& other)
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::operator=(const InstanceSpecifier& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_CpyAssignSameIdentifier_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08022` & :need:`SWS_CORE_08024`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of StringView & initialize it    | An instance of StringView is created       |
/// |          | using the string "RandomValue". Create an instance  | (strTemp) & initialized using the string   |
/// |          | of class InstanceSpecifier & initialize it with     | "RandomValue". An instance of class        |
/// |          | strTemp.                                            | InstanceSpecifier is created & initialized.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create another instance of class InstanceSpecifier &| An instance of class InstanceSpecifier is  |
/// |          | initialize it using strTemp.                        | created & initialized (inc_spec_cpy) with  |
/// |          |                                                     | strTemp.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Assign the value of ins_spe_example to inc_spec_cpy | The value of ins_spe_example & inc_spec_cpy|
/// |          | using the assignment operator (=). Compare the value| is equal to strTemp i.e. the               |
/// |          | of ins_spe_example & inc_spec_cpy with strTemp.     | InstanceSpecifier member remains unchanged.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_CpyAssignSameIdentifier_Success) {
    ara::core::StringView strTemp = "RandomValue";
    InstanceSpecifierType ins_spe_example(strTemp);
    InstanceSpecifierType inc_spec_cpy(strTemp);
    inc_spec_cpy = ins_spe_example;
    EXPECT_TRUE(ins_spe_example.ToString().compare(strTemp) == 0);
    EXPECT_TRUE(inc_spec_cpy.ToString().compare(strTemp) == 0);
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the destructor is called successfully.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::~InstanceSpecifier() noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::~InstanceSpecifier() noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_Destructor_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08029`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of StringView & initialize it    | An instance of StringView is created       |
/// |          | using the string "RandomValue". Create an instance  | (strTemp) & initialized using the string   |
/// |          | of class InstanceSpecifier using new operator &     | "RandomValue". A dynamic instance of class |
/// |          | initialize it with strTemp.                         | InstanceSpecifier is created & initialized |
/// |          |                                                     | (ins_spe_example_ptr).                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Compare ins_spe_example_ptr's mMetaModelIdentifier, | On Comparision, ins_spe_example_ptr's      |
/// |          | with strTemp. Then delete the dynamically created   | mMetaModelIdentifier is equal to strTemp.  |
/// |          | instance(ins_spe_example_ptr) using delete operator.| ins_spe_example_ptr is then deleted.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_Destructor_Success) {
    ara::core::StringView strTemp = "RandomValue";
    InstanceSpecifierType* ins_spe_example_ptr = new InstanceSpecifierType(strTemp);
    EXPECT_TRUE((ins_spe_example_ptr->mMetaModelIdentifier).compare(strTemp) == 0);
    delete ins_spe_example_ptr;
    SUCCEED();
}

INSTANTIATE_TEST_CASE_P(
    InvalidChar, InstanceSpecifierTestFixture,
    ::testing::Values(std::make_pair(static_cast<char>(0x20), static_cast<char>(0x2E)),    // from ( ) to (.)
                      std::make_pair(static_cast<char>(0x3A), static_cast<char>(0x40)),    // from (:) to (@)
                      std::make_pair(static_cast<char>(0x5B), static_cast<char>(0x60)),    // from ([) to (`)
                      std::make_pair(static_cast<char>(0x7B), static_cast<char>(0x7E))));  // from ({) to (~)

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the equality comparison operator for two InstanceSpecifier instances.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::operator==(InstanceSpecifier const& other) const noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::operator==(InstanceSpecifier const& other) const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_EqualityTestBetweenTwoInstanceSpecifierInstances_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08042`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Traverse through the successTestSet and store the   | The successTestSet is traversed & the data |
/// |          | extracted data in a variable.                       | is stored in testStr.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of class InstanceSpecifier using | An Instance of class InstanceSpecifier is  |
/// |          | Create method and store it in a variable.           | Created and stored in instSpecResIp.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Traverse through successTestSet again and store the | The successTestSet is traversed & the data |
/// |          | data in another variable.                           | is stored in cmpStr.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create another instance of class InstanceSpecifier  | An Instance of class InstanceSpecifier is  |
/// |          | using Create method and store it in a variable.     | Created and stored in instSpecResCmp.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Compare the value of instSpecResIp & instSpecResCmp | The value of instSpecResIp is compared with|
/// |          | using == operator & store the result in a variable. | instSpecResCmp & the data is stored in     |
/// |          | Check with the Expect call depending on the result  | resInstSpec. The Expect call confirms the  |
/// |          | of comparision testStr & cmpStr.                    | comparison between testStr & cmpStr.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_EqualityTestBetweenTwoInstanceSpecifierInstances_Success) {
    for (auto& testStr : successTestSet) {
        auto instSpecResIp = InstanceSpecifierType::Create(testStr);
        EXPECT_TRUE(instSpecResIp) << "Test input:\"" << testStr << "\" creation failed";
        if (!instSpecResIp) {
            // error in creation
            continue;
        }
        for (auto& cmpStr : successTestSet) {
            auto instSpecResCmp = InstanceSpecifierType::Create(cmpStr);
            EXPECT_TRUE(instSpecResCmp) << "Compare input:\"" << cmpStr << "\" creation failed for Test input:\""
                                        << testStr << "\"";
            if (!instSpecResCmp) {
                // error in creation
                continue;
            }

            auto resInstSpec = (instSpecResIp.Value() == instSpecResCmp.Value());
            if (testStr == cmpStr) {
                EXPECT_TRUE(resInstSpec) << "Test input:\"" << testStr << "\" == Compare input:\"" << cmpStr
                                         << "\" failed";
            } else {
                EXPECT_FALSE(resInstSpec)
                    << "Test input:\"" << testStr << "\" == Compare input:\"" << cmpStr << "\" failed";
            }
        }
    }
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the inequality comparison operator for two InstanceSpecifier instances.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::operator!=(InstanceSpecifier const& other) const noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::operator!=(InstanceSpecifier const& other) const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_InEqualityTestBetweenTwoInstanceSpecifierInstance_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08044`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Traverse through the successTestSet and store the   | The successTestSet is traversed & the data |
/// |          | extracted data in a variable.                       | is stored in testStr.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of class InstanceSpecifier using | An Instance of class InstanceSpecifier is  |
/// |          | Create method and store it in a variable.           | created and stored in instSpecResIp.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Traverse through successTestSet again and store the | The successTestSet is traversed & the data |
/// |          | data in another variable.                           | is stored in cmpStr.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Create another instance of class InstanceSpecifier  | An Instance of class InstanceSpecifier is  |
/// |          | using Create method and store it in a variable.     | created and stored in instSpecResCmp.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Compare the value of instSpecResIp & instSpecResCmp | The value of instSpecResIp is compared with|
/// |          | using != operator & store the result in a variable. | instSpecResCmp & the data is stored in     |
/// |          | Check with the Expect call depending on the result  | resInstSpec. The Expect call confirms the  |
/// |          | of comparision testStr & cmpStr.                    | comparison between testStr & cmpStr.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_InEqualityTestBetweenTwoInstanceSpecifierInstance_Success) {
    for (auto& testStr : successTestSet) {
        auto instSpecResIp = InstanceSpecifierType::Create(testStr);
        EXPECT_TRUE(instSpecResIp) << "Test input:\"" << testStr << "\" creation failed";
        if (!instSpecResIp) {
            // error in creation
            continue;
        }
        for (auto& cmpStr : successTestSet) {
            auto instSpecResCmp = InstanceSpecifierType::Create(cmpStr);
            EXPECT_TRUE(instSpecResCmp) << "Compare input:\"" << cmpStr << "\" creation failed for Test input:\""
                                        << testStr << "\"";
            if (!instSpecResCmp) {
                // error in creation
                continue;
            }

            auto resInstSpec = (instSpecResIp.Value() != instSpecResCmp.Value());
            if (testStr != cmpStr) {
                EXPECT_TRUE(resInstSpec) << "Test input:\"" << testStr << "\" != Compare input:\"" << cmpStr
                                         << "\" failed";
            } else {
                EXPECT_FALSE(resInstSpec)
                    << "Test input:\"" << testStr << "\" != Compare input:\"" << cmpStr << "\" failed";
            }
        }
    }
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that InstanceSpecifier class is destructible using a type-trait check.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::~InstanceSpecifier() noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::~InstanceSpecifier() noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_DeafultDtorIsCallable_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08029`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check that the class ara::core::InstanceSpecifier is| The test succeeds which means that the     |
/// |          | destructible using the is_destructible type trait.  | class InstanceSpecifier is destructible.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_DeafultDtorIsCallable_Success) {
    // std::is_trivially_destructible<ara::core::InstanceSpecifier>::value
    // should evaluate to true this needs to be investigated.
    EXPECT_TRUE(std::is_destructible<InstanceSpecifierType>::value);
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the equality comparison operator between a string representation and InstanceSpecifier instance.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::operator==(StringView other) const noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::operator==(StringView other) const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_StrViewEqualityTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08043`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Traverse through the successTestSet and store the   | The successTestSet is traversed & the data |
/// |          | extracted data in a variable.                       | is stored in testStr.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of class InstanceSpecifier using | An Instance of class InstanceSpecifier is  |
/// |          | Create method and store it in a variable.           | Created and stored in instSpecResIp.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Traverse through successTestSet again and store the | The successTestSet is traversed & the data |
/// |          | data in another variable.                           | is stored in cmpStr.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare the value of instSpecResIp with cmpStr using| The value of instSpecResIp is compared with|
/// |          | == operator & store the result in a variable.       | cmpStr & the data is stored in resStrView. |
/// |          |                                                     | assert call (Expect_true) is used when     |
/// |          |                                                     | testStr & cmpStr are equal (testStr ==     |
/// |          |                                                     | cmpStr), to assert that result (resStrView)|
/// |          |                                                     | is true. Again assert call(Expect_false) is|
/// |          |                                                     | used when testStr & cmpStr are not equal   |
/// |          |                                                     | (testStr != cmpStr),to assert that         |
/// |          |                                                     | resStrView is false.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_StrViewEqualityTest_Success) {
    for (auto& testStr : successTestSet) {
        auto instSpecResIp = InstanceSpecifierType::Create(testStr);
        EXPECT_TRUE(instSpecResIp) << "Test input:\"" << testStr << "\" creation failed";
        if (!instSpecResIp) {
            // error in creation
            continue;
        }
        for (auto& cmpStr : successTestSet) {
            auto resStrView = (instSpecResIp.Value() == cmpStr);
            if (testStr == cmpStr) {
                EXPECT_TRUE(resStrView) << "Test input:\"" << testStr << "\" == Compare input:\"" << cmpStr
                                        << "\" failed";
            } else {
                EXPECT_FALSE(resStrView) << "Test input:\"" << testStr << "\" == Compare input:\"" << cmpStr
                                         << "\" failed";
            }
        }
    }
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the inequality comparison operator between a string representation and InstanceSpecifier instance.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::operator!=(StringView other) const noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::operator!=(StringView other) const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_StrViewInEqualityTest_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08045`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Traverse through the successTestSet and store the   | The successTestSet is traversed & the data |
/// |          | extracted data in a variable.                       | is stored in testStr.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of class InstanceSpecifier using | An Instance of class InstanceSpecifier is  |
/// |          | Create method and store it in a variable.           | Created and stored in instSpecResIp.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Traverse through successTestSet again and store the | The successTestSet is traversed & the data |
/// |          | data in another variable.                           | is stored in cmpStr.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare the value of instSpecResIp with cmpStr using| The value of instSpecResIp is compared with|
/// |          | != operator & store the result in a variable.       | cmpStr & the data is stored in resStrView. |
/// |          |                                                     | assert call (Expect_true) is used when     |
/// |          |                                                     | testStr & cmpStr are different (testStr != |
/// |          |                                                     | cmpStr), to assert that result (resStrView)|
/// |          |                                                     | is true. Also, assert call(Expect_false) is|
/// |          |                                                     | used when testStr & cmpStr are equal       |
/// |          |                                                     | ( testStr == cmpStr),to assert that        |
/// |          |                                                     | resStrView is false.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_StrViewInEqualityTest_Success) {
    for (auto& testStr : successTestSet) {
        auto instSpecResIp = InstanceSpecifierType::Create(testStr);
        EXPECT_TRUE(instSpecResIp) << "Test input:\"" << testStr << "\" creation failed";
        if (!instSpecResIp) {
            // error in creation
            continue;
        }
        for (auto& cmpStr : successTestSet) {
            auto resStrView = (instSpecResIp.Value() != cmpStr);
            if (testStr != cmpStr) {
                EXPECT_TRUE(resStrView) << "Test input:\"" << testStr << "\" != Compare input:\"" << cmpStr
                                        << "\" failed";
            } else {
                EXPECT_FALSE(resStrView) << "Test input:\"" << testStr << "\" != Compare input:\"" << cmpStr
                                         << "\" failed";
            }
        }
    }
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that one instance of InstanceSpecifier is less than another, upon lexicographical comparison.
///
/// *Members under Test:*
///
/// .. doxygenclass:: ara::core::noncompliant::InstanceSpecifier
///   :project: ara-core
///   :members: mMetaModelIdentifier
///   :outline:
///
/// .. doxygenclass:: ara::core::noncompliant::InstanceSpecifier
///   :project: ara-core
///   :members: mMetaModelIdentifier
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_LessThan_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08046`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two instances of class InstanceSpecifier with| Two Instances of class InstanceSpecifier   |
/// |          | two different strings.                              | (is2 & is1) are created with two different |
/// |          |                                                     | strings.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if is1 is less than is2.                      | is1 is less than is2.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_LessThan_Success) {
    InstanceSpecifierType const is1("Executables/ASWC1/Persistency_Process/ABC_PORT");
    InstanceSpecifierType const is2("Executables/ASWC1/Persistency_Process/BCD_PORT");
    ASSERT_THAT(is1, Lt(is2));
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that one instance of InstanceSpecifier is not less than another, upon lexicographical comparison.
///
/// *Members under Test:*
///
/// .. doxygenclass:: ara::core::noncompliant::InstanceSpecifier
///   :project: ara-core
///   :members: mMetaModelIdentifier
///   :outline:
///
/// .. doxygenclass:: ara::core::noncompliant::InstanceSpecifier
///   :project: ara-core
///   :members: mMetaModelIdentifier
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_LessThan_Failure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08046`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create two instances of class InstanceSpecifier with| Two Instances of class InstanceSpecifier   |
/// |          | two different strings.                              | (is2 & is1) are created with two different |
/// |          |                                                     | strings.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if is1 is not less than is2.                  | is1 is not less than is2.                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_LessThan_Failure) {
    InstanceSpecifierType const is1("Executables/ASWC1/Persistency_Process/BCD_PORT");
    InstanceSpecifierType const is2("Executables/ASWC1/Persistency_Process/ABC_PORT");
    ASSERT_THAT(is1, Not(Lt(is2)));
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify inequality between a StringView and InstanceSpecifier instances using the global overloaded comparison operator.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(StringView lhs, InstanceSpecifier const& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::operator==(StringView lhs, InstanceSpecifier const& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_EqualTo_Failure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Boundary based test for :need:`SWS_CORE_08082`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of class InstanceSpecifier with  | An Instance of class InstanceSpecifier(is2)|
/// |          | string. Create an instance of ara core StringView   | & StringView (testStr) are created with the|
/// |          | with a different string.                            | two different strings.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check that both the variables are equal using ara   | Both the variables are not equal & the     |
/// |          | core::operator==.                                   | equal to operator returns false.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_EqualTo_Failure) {
    InstanceSpecifierType const is1("Executables/ASWC1/BCD_PORT");

    ara::core::StringView testStr{"Executables/ASWC1/ABC_PORT"};
    EXPECT_FALSE(testStr == is1);
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify equality between a StringView and InstanceSpecifier instances using the global overloaded comparison operator.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(StringView lhs, InstanceSpecifier const& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::operator==(StringView lhs, InstanceSpecifier const& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_EqualTo_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08081`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of class InstanceSpecifier with  | An Instance of class InstanceSpecifier(is2)|
/// |          | string. Create an instance of ara core StringView   | & StringView (testStr) are created with the|
/// |          | with the same string.                               | same string.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check that both the variables are equal using ara   | Both the variables are equal and the equal |
/// |          | core::operator==.                                   | to operator returns true.                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_EqualTo_Success) {
    InstanceSpecifierType const is2("Executables/ASWC1/ABC_PORT");

    ara::core::StringView testStr{"Executables/ASWC1/ABC_PORT"};
    EXPECT_TRUE(testStr == is2);
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify inequality between similar StringView and InstanceSpecifier instances using the global overloaded inequality comparison operator.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(StringView lhs, InstanceSpecifier const& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::operator!=(StringView lhs, InstanceSpecifier const& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_NotEqualTo_Failure)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08082`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of class InstanceSpecifier with  | An Instance of class InstanceSpecifier(is1)|
/// |          | string. Create an instance of ara core StringView   | & StringView (testStr) are created with the|
/// |          | with the same string.                               | same string.                               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check that both the variables are equal using       | Both the variables are equal and the not   |
/// |          | ara::core::operator!=.                              | equal to operator returns false.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_NotEqualTo_Failure) {
    InstanceSpecifierType const is1("Executables/BCD_PORT");

    ara::core::StringView testStr{"Executables/BCD_PORT"};
    EXPECT_FALSE(testStr != is1);
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify inequality between a different StringView and InstanceSpecifier instances using the global overloaded inequality comparison operator.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(StringView lhs, InstanceSpecifier const& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::operator!=(StringView lhs, InstanceSpecifier const& rhs) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_NotEqualTo_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Boundary based test for :need:`SWS_CORE_08082`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of class InstanceSpecifier with  | An Instance of class InstanceSpecifier(is2)|
/// |          | string. Create an instance of ara core StringView   | & StringView (testStr) are created with the|
/// |          | with a different string.                            | two different strings.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check if both the variables are not equal using ara | Both the variables are not equal and the   |
/// |          | core::operator!=.                                   | not equal to operator returns true.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_NotEqualTo_Success) {
    InstanceSpecifierType const is2("Executables/ABC_PORT");

    ara::core::StringView testStr{"Executables/BCD_PORT"};
    EXPECT_TRUE(testStr != is2);
}

/// @page InstanceSpecifierUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a stringified form of InstanceSpecifier is returned.
///
/// *Members under Test:*
///
/// .. doxygenfunction:: ara::core::noncompliant::InstanceSpecifier::ToString() const
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::autosar::InstanceSpecifier::ToString() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_instancespecifier_ut::TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_ToString_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_CORE_08041`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Traverse through the successTestSet and store the   | The successTestSet is traversed & the data |
/// |          | extracted data in a variable.                       | is stored in testStr.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create an instance of class InstanceSpecifier using | An Instance of class InstanceSpecifier is  |
/// |          | Create method and store it in a variable. Check if  | Created & stored in instSpec. The hasValue |
/// |          | the created instance has some value in it.          | method is used to check if the instance has|
/// |          |                                                     | some value in it.                          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Convert the value of instSpec to string using method| The successTestSet is traversed & the data |
/// |          | ToString() from the InstanceSpecifier class.        | is stored in cmpStr.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Compare the value of instSpecStrView with testStr   | The value of instSpecResIp is compared with|
/// |          | using compare API & check the result.               | cmpStr & result is 0 i.e. both are same.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(InstanceSpecifierTestFixture, InstanceSpecifier_ToString_Success) {
    for (auto& testStr : successTestSet) {
        auto instSpec = InstanceSpecifierType::Create(testStr);
        EXPECT_TRUE(instSpec.HasValue()) << "Test input:\"" << testStr << "\" creation failed";
        if (!instSpec) {
            // error in creation
            continue;
        }

        auto instSpecStrView = instSpec.Value().ToString();
        EXPECT_EQ(testStr.compare(instSpecStrView), 0)
            << "Test input:\"" << testStr << "\" not matching";  // compilation error
    }
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

} // core_instancespecifier_ut
