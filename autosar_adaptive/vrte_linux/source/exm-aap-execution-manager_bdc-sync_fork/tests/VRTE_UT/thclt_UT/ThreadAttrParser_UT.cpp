//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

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
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ThreadAttrParser_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for ThreadAttrParser_UT class.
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
    virtual void SetUp() override
    {

    }

    virtual void TearDown() override
    {

    }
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

    ASSERT_ERR(attrParser.parseAttr("SomeAttrRef",nullptr));
    ASSERT_EQ(attrParser.getThreadNamePrefix(), nullptr);
    ASSERT_EQ(attrParser.getThreadRunmask(), nullptr);

    attrParser.parseAttr(nullptr,&pAttr);
    ASSERT_EQ(attrParser.getThreadNamePrefix(), nullptr);
    ASSERT_EQ(attrParser.getThreadRunmask(), nullptr);

    ASSERT_ERR(attrParser.parseAttr("ThisAttrRefIsWayToooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooLong",&pAttr));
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
    ASSERT_ERR(attrParser.parseAttr("TestAttr0",&pAttr));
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
    ASSERT_ERR(attrParser.parseAttr("TestAttr0",&pAttr));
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

} // testing
} // exm
