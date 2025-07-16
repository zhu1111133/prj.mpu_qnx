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

#define protected public
#define private public
#include "prd/ProcessDriver.hpp"
#undef private
#undef protected


namespace exm
{
namespace testing
{
/// @brief   Fixture for unit testing of RobustCallQNX_UT

/// @page RobustCallQNX_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  RobustCallQNX_UT
///      :id: TS_UT_RobustCallQNX
///      :status: accepted
///      :tests: SC_EXM_PRD_QNX
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of RobustCallQNX_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for RobustCallQNX_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: RobustCallQNX_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for zero trial returning success**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, ZeroTrialReturningOK)
{
    int count = 0;
    ASSERT_ERR(prd::ProcessDriver::RobustCall(0, [&]{
        count++;
        return StdReturnType::OK;
    }));
    ASSERT_EQ(count, 0);
}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for three trial returning success**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, ThreeTrialReturningOK)
{
    int count = 0;
    ASSERT_OK(prd::ProcessDriver::RobustCall(3, [&]{
        count++;
        return StdReturnType::OK;
    }));
    ASSERT_EQ(count, 1);
}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for three trial returning error**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, ThreeTrialReturningError)
{
    int count = 0;
    ASSERT_ERR(prd::ProcessDriver::RobustCall(3, [&]{
        count++;
        return StdReturnType::GENERAL_ERROR;
    }));
    ASSERT_EQ(count, 1);
}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for three trial returning invalid once**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, ThreeTrialReturningInvalidOnce)
{
    int count = 0;
    ASSERT_OK(prd::ProcessDriver::RobustCall(3, [&]{
        StdReturnType rv = StdReturnType::OK;
        if(count < 1)
        {
            rv = StdReturnType::INVALID_STATE;
        }
        count++;
        return rv;
    }));
    ASSERT_EQ(count, 2);
}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for three trial returning twice**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, ThreeTrialReturningInvalidTwice)
{
    int count = 0;
    ASSERT_OK(prd::ProcessDriver::RobustCall(3, [&]{
        StdReturnType rv = StdReturnType::OK;
        if(count < 2)
        {
            rv = StdReturnType::INVALID_STATE;
        }
        count++;
        return rv;
    }));
    ASSERT_EQ(count, 3);
}

/// @page RobustCallQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for three trial returning three time**
///
/// @endverbatim
/// @}
TEST(RobustCallQNX_UT, ThreeTrialReturningInvalidThreeTime)
{
    int count = 0;
    ASSERT_ERR(prd::ProcessDriver::RobustCall(3, [&]{
        StdReturnType rv = StdReturnType::OK;
        if(count < 3)
        {
            rv = StdReturnType::INVALID_STATE;
        }
        count++;
        return rv;
    }));
    ASSERT_EQ(count, 3);
}

}
}
