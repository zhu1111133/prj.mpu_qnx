//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      ThreadAttrParserUtility_UT.cpp
/// @brief     Unit tests for the ThreadAttrParserUtility class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#define private public
#include "bosch/vrte/exm/ThreadAttrParserUtility.hpp"
#undef private

namespace exm
{
namespace testing
{

/// @brief   Fixture for unit testing of ThreadAttrParserUtility
/// @page ThreadAttrParserUtility_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  ThreadAttrParserUtility_UT
///      :id: TS_UT_ThreadAttrParserUtility
///      :status: accepted
///      :tests: SC_EXM_THCLT
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of ThreadAttrParserUtility_UT utility.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ThreadAttrParserUtility_UT class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ThreadAttrParserUtility_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ThreadAttrParserUtility_UT
class ThreadAttrParserUtility_UT : public ::testing::Test
{
    virtual void SetUp() override {}

    virtual void TearDown() override {}
};

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: unused Json storer interface**
/// ========= ============================================================================================ ==============================
/// Test Step Description                                                                                  Expected Result
/// ========= ============================================================================================ ==============================
///     1     ThreadAttrParserUtility: Unused Json storer interface - CreateAndEnterSubnodeArrayToObject           false
///     2     ThreadAttrParserUtility: Unused Json storer interface - CreateAndEnterSubnodeArrayToArray            false
///     3     ThreadAttrParserUtility: Unused Json storer interface - CreateAndEnterSubnodeObjectToObject          false
///     4     ThreadAttrParserUtility: Unused Json storer interface - CreateAndEnterSubnodeObjectToArray           false
///     5     ThreadAttrParserUtility: Unused Json storer interface - AddStringToArray                             false
///     6     ThreadAttrParserUtility: Unused Json storer interface - AddBoolToArray                               false
///     7     ThreadAttrParserUtility: Unused Json storer interface - AddDoubleToArray                             false
///     8     ThreadAttrParserUtility: Unused Json storer interface - AddInt32ToArray                              false
///     9     ThreadAttrParserUtility: Unused Json storer interface - AddNullToArray                               false
///     10    ThreadAttrParserUtility: Unused Json storer interface - AddBoolToObject                              false
///     11    ThreadAttrParserUtility: Unused Json storer interface - AddDoubleToObject                            false
///     12    ThreadAttrParserUtility: Unused Json storer interface - AddNullToObject                              false
///     13    ThreadAttrParserUtility: Unused Json storer interface - CloseArrayAndLeaveSubnode                    false
///     14    ThreadAttrParserUtility: AddStringToObject with invalid parameter                                    false
///     15    ThreadAttrParserUtility: AddInt32ToObject with invalid parameter                                     false
/// ========= ============================================================================================ ==============================
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityCreateAndEnterSubnodeArrayToObject)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.CreateAndEnterSubnodeArrayToObject(""));
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: unused Json storer interface - CreateAndEnterSubnodeArrayToArray**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityCreateAndEnterSubnodeArrayToArray)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.CreateAndEnterSubnodeArrayToArray());
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: unused Json storer interface - CreateAndEnterSubnodeObjectToObject**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityCreateAndEnterSubnodeObjectToObject)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.CreateAndEnterSubnodeObjectToObject(""));
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: unused Json storer interface - CreateAndEnterSubnodeObjectToArray**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityCreateAndEnterSubnodeObjectToArray)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.CreateAndEnterSubnodeObjectToArray());
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: unused Json storer interface - AddStringToArray**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityAddStringToArray)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.AddStringToArray(""));
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: unused Json storer interface - AddBoolToArray**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityAddBoolToArray)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.AddBoolToArray(true));
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: unused Json storer interface - AddDoubleToArray**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityAddDoubleToArray)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.AddDoubleToArray(1.0));
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: unused Json storer interface - AddInt32ToArray**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityAddInt32ToArray)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.AddInt32ToArray(1));
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: unused Json storer interface - AddNullToArray**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityAddNullToArray)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.AddNullToArray());
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: AddStringToObject with invalid parameter**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityAddStringToObjectInvalidParam)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.AddStringToObject(nullptr, nullptr));
    ASSERT_FALSE(parserUtility.AddStringToObject("name", nullptr));
    ASSERT_FALSE(parserUtility.AddStringToObject(nullptr, "key"));
    ASSERT_FALSE(parserUtility.AddStringToObject("WayToooooooooooLongName", "key"));
    ASSERT_FALSE(parserUtility.AddStringToObject("UnknowName", "key"));
    ASSERT_FALSE(parserUtility.AddStringToObject(
            "namePrefix", "overMaxLengthNamePrefix4567890123456789012345678901234567890123456789012345678901234567890123456789012345"));
    ASSERT_FALSE(parserUtility.AddStringToObject("policy", "overMaxLengthPolicy01234567890123"));
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: unused Json storer interface - AddBoolToObject**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityAddBoolToObject)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.AddBoolToObject("", true));
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: unused Json storer interface - AddDoubleToObject**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityAddDoubleToObject)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.AddDoubleToObject("", 1.0));
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: AddInt32ToObject with invalid parameter**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityAddInt32ToObjectInvalidParam)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.AddInt32ToObject(nullptr, false));
    ASSERT_FALSE(parserUtility.AddInt32ToObject("WayToooooooooooLongName", false));
    ASSERT_FALSE(parserUtility.AddInt32ToObject("UnknowName", false));
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: unused Json storer interface - AddNullToObject**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityAddNullToObject)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.AddNullToObject(""));
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: unused Json storer interface - CloseArrayAndLeaveSubnode**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilityCloseArrayAndLeaveSubnode)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    ASSERT_FALSE(parserUtility.CloseArrayAndLeaveSubnode());
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: getc_implementation with no setting**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilitygetc_implementationInvalid)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    char data;
    ASSERT_FALSE(parserUtility.getc_implementation(data));
}

/// @page ThreadAttrParserUtility_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParserUtility: setInputString with invalid value**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParserUtility_UT, ThreadAttrParserUtilitysetInputStringInvalid)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;

    ASSERT_NE(parserUtility.setInputString(nullptr), StdReturnType::OK);
    char overData[502] = {};
    memset(overData, '1', sizeof(overData) - 1);
    ASSERT_NE(parserUtility.setInputString(overData), StdReturnType::OK);
}

} // namespace testing
} // namespace exm
