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
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ThreadAttrParserUtility_UT utility.
///
///      **Test Design**
///
///          Google test with mocked interfaces for ThreadAttrParserUtility_UT class.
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
    virtual void SetUp() override
    {

    }

    virtual void TearDown() override
    {

    }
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
    ASSERT_FALSE(parserUtility.AddDoubleToObject("",1.0));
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

} // testing
} // exm
