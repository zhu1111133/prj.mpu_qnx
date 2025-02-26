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
/// @file      ThreadAttrParser_UT.cpp
/// @brief     Unit tests for the ThreadAttrParser class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "mocks/Mock_IThreadAttrParserUtility.hpp"

#include "bosch/vrte/exm/ThreadAttrParserUtility.hpp"

#define private public
#include "bosch/vrte/exm/ThreadAttrParser.hpp"
#undef private

namespace exm
{
namespace testing
{

/// @brief   Fixture for unit testing of ThreadAttrParser

/// @page ThreadAttrParser_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  ThreadAttrParser_UT
///      :id: TS_UT_ThreadAttrParser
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
///         This unit test case is to verify the functionalities of ThreadAttrParser_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ThreadAttrParser_UT class.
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
///      .. doxygenpage:: ThreadAttrParser_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ThreadAttrParser_UT
class ThreadAttrParser_UT : public ::testing::Test
{
    virtual void SetUp() override {}

    virtual void TearDown() override {}
};

/// @page ThreadAttrParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParser: parsing with invalid parameters**
/// ========= ==================================================================================== ===================================
/// Test Step Description                                                                          Expected Result
/// ========= ==================================================================================== ===================================
///     1     ThreadAttrParser: Parsing with invalid parameters                                        nullptr
///     2     ThreadAttrParser: Parsing with invalid json string                                       nullptr
///     3     ThreadAttrParser: Parsing with too deep json string                                      nullptr
///     4     ThreadAttrParser: verifyJsonParserError when Error code is JSON_NO_ERROR                 nullptr
///     5     ThreadAttrParser: verifyJsonParserError when Error code is JSON_OUT_OF_MEMORY         StdReturnType::GENERAL_ERROR
///     6     ThreadAttrParser: verifyJsonParserError when Error code is JSON_PARSE_ERROR           StdReturnType::GENERAL_ERROR
///     7     ThreadAttrParser: verifyJsonParserError when Error code is JSON_CALL_ERROR            StdReturnType::GENERAL_ERROR
///     8     ThreadAttrParser: verifyJsonParserError when Error code is JSON_STORER_ERROR          StdReturnType::GENERAL_ERROR
///     9     ThreadAttrParser: verifyJsonParserError when Error code is JSON_MEMORY_ERROR          StdReturnType::GENERAL_ERROR
///     10    ThreadAttrParser: verifyJsonParserError when Error code is not from enum JsonError    StdReturnType::GENERAL_ERROR
/// ========= ==================================================================================== ===================================
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParser_UT, ThreadAttrParserInvalidParam)
{
    Mock_IThreadAttrParserUtility parserUtilityMock;
    bosch::vrte::exm::ThreadAttrParser attrParser(parserUtilityMock);
    pthread_attr_t pAttr;

    ASSERT_ERR(attrParser.parseAttr("SomeAttrRef", nullptr));
    ASSERT_EQ(attrParser.getThreadNamePrefix(), nullptr);
    ASSERT_EQ(attrParser.getThreadRunmask(), nullptr);

    attrParser.parseAttr(nullptr, &pAttr);
    ASSERT_EQ(attrParser.getThreadNamePrefix(), nullptr);
    ASSERT_EQ(attrParser.getThreadRunmask(), nullptr);

    ASSERT_ERR(attrParser.parseAttr(
            "ThisAttrRefIsWayToooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooLong", &pAttr));
    ASSERT_EQ(attrParser.getThreadNamePrefix(), nullptr);
    ASSERT_EQ(attrParser.getThreadRunmask(), nullptr);
}

/// @page ThreadAttrParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParser: parsing with invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParser_UT, ThreadAttrParserInvalidJsonFormat)
{
    Mock_IThreadAttrParserUtility parserUtilityMock;
    bosch::vrte::exm::ThreadAttrParser attrParser(parserUtilityMock);
    pthread_attr_t pAttr;
    const char str[] = "SomeInvalidJsonString";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_ERR(attrParser.parseAttr("TestAttr0", &pAttr));
    ASSERT_EQ(attrParser.getThreadNamePrefix(), nullptr);
    ASSERT_EQ(attrParser.getThreadRunmask(), nullptr);
}

/// @page ThreadAttrParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParser: parsing with too deep json string**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParser_UT, ThreadAttrParserDeepnessError)
{
    bosch::vrte::exm::ThreadAttrParserUtility parserUtility;
    bosch::vrte::exm::ThreadAttrParser attrParser(parserUtility);
    pthread_attr_t pAttr;
    const char str[] = "{\"firstlevel\" : {\"secondlevel\" :true}}";
    int pRetval = setenv("EXM_PROC_THREAD_ATTRIBUTE_TestAttr0", str, 1);
    ASSERT_ERR(attrParser.parseAttr("TestAttr0", &pAttr));
    ASSERT_EQ(attrParser.getThreadNamePrefix(), nullptr);
    ASSERT_EQ(attrParser.getThreadRunmask(), nullptr);
}

/// @page ThreadAttrParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParser: verifyJsonParserError when Error code is JSON_NO_ERROR**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParser_UT, ThreadAttrParserWithErrorCodeNoError)
{
    Mock_IThreadAttrParserUtility parserUtilityMock;
    bosch::vrte::exm::ThreadAttrParser attrParser(parserUtilityMock);
    bosch::vrte::json::JsonError errorCode = bosch::vrte::json::JsonError::JSON_NO_ERROR;

    ASSERT_EQ(attrParser.verifyJsonParserError(errorCode), StdReturnType::OK);
}

/// @page ThreadAttrParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParser: verifyJsonParserError when Error code is JSON_OUT_OF_MEMORY**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParser_UT, ThreadAttrParserWithErrorCodeOutOfMemory)
{
    Mock_IThreadAttrParserUtility parserUtilityMock;
    bosch::vrte::exm::ThreadAttrParser attrParser(parserUtilityMock);
    bosch::vrte::json::JsonError errorCode = bosch::vrte::json::JsonError::JSON_OUT_OF_MEMORY;

    ASSERT_EQ(attrParser.verifyJsonParserError(errorCode), StdReturnType::GENERAL_ERROR);
}

/// @page ThreadAttrParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParser: verifyJsonParserError when Error code is JSON_PARSE_ERROR**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParser_UT, ThreadAttrParserWithErrorCodeParseError)
{
    Mock_IThreadAttrParserUtility parserUtilityMock;
    bosch::vrte::exm::ThreadAttrParser attrParser(parserUtilityMock);
    bosch::vrte::json::JsonError errorCode = bosch::vrte::json::JsonError::JSON_PARSE_ERROR;

    ASSERT_EQ(attrParser.verifyJsonParserError(errorCode), StdReturnType::GENERAL_ERROR);
}

/// @page ThreadAttrParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParser: verifyJsonParserError when Error code is JSON_CALL_ERROR**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParser_UT, ThreadAttrParserWithErrorCodeCallError)
{
    Mock_IThreadAttrParserUtility parserUtilityMock;
    bosch::vrte::exm::ThreadAttrParser attrParser(parserUtilityMock);
    bosch::vrte::json::JsonError errorCode = bosch::vrte::json::JsonError::JSON_CALL_ERROR;

    ASSERT_EQ(attrParser.verifyJsonParserError(errorCode), StdReturnType::GENERAL_ERROR);
}

/// @page ThreadAttrParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParser: verifyJsonParserError when Error code is JSON_STORER_ERROR**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParser_UT, ThreadAttrParserWithErrorCodeStorerError)
{
    Mock_IThreadAttrParserUtility parserUtilityMock;
    bosch::vrte::exm::ThreadAttrParser attrParser(parserUtilityMock);
    bosch::vrte::json::JsonError errorCode = bosch::vrte::json::JsonError::JSON_STORER_ERROR;

    ASSERT_EQ(attrParser.verifyJsonParserError(errorCode), StdReturnType::GENERAL_ERROR);
}

/// @page ThreadAttrParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParser: verifyJsonParserError when Error code is JSON_MEMORY_ERROR**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParser_UT, ThreadAttrParserWithErrorCodeMomoryError)
{
    Mock_IThreadAttrParserUtility parserUtilityMock;
    bosch::vrte::exm::ThreadAttrParser attrParser(parserUtilityMock);
    bosch::vrte::json::JsonError errorCode = bosch::vrte::json::JsonError::JSON_MEMORY_ERROR;

    ASSERT_EQ(attrParser.verifyJsonParserError(errorCode), StdReturnType::GENERAL_ERROR);
}

/// @page ThreadAttrParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParser: verifyJsonParserError when Error code is not from enum JsonError**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParser_UT, ThreadAttrParserWithErrorCodeRandom)
{
    Mock_IThreadAttrParserUtility parserUtilityMock;
    bosch::vrte::exm::ThreadAttrParser attrParser(parserUtilityMock);
    bosch::vrte::json::JsonError errorCode = static_cast<bosch::vrte::json::JsonError>(10);

    ASSERT_EQ(attrParser.verifyJsonParserError(errorCode), StdReturnType::GENERAL_ERROR);
}

/// @page ThreadAttrParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ThreadAttrParser: verifyJsonParserError when Error code is not from enum JsonError**
///
/// @endverbatim
/// @}
TEST_F(ThreadAttrParser_UT, storeAttrSchedPolOther)
{
    Mock_IThreadAttrParserUtility parserUtilityMock;
    parserUtilityMock.threadSchedPol.reset();
    parserUtilityMock.threadSchedPol->TrySetNonEmptyStr("SCHED_OTHER");
    bosch::vrte::exm::ThreadAttrParser attrParser(parserUtilityMock);
    pthread_attr_t pAttr;

    ASSERT_EQ(attrParser.storeAttrSchedPol(&pAttr), StdReturnType::OK);
}

} // namespace testing
} // namespace exm
